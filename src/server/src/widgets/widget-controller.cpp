#include "widgets/widget-controller.hpp"
#include "common/enumerate.hpp"
#include <QCryptographicHash>
#include <QDateTime>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <algorithm>
#include <filesystem>
#include <ranges>
#include <unordered_map>
#include "common/context.hpp"
#include "config/config.hpp"
#include "extension/extension-action-panel-builder.hpp"
#include "extension/extension-preferences.hpp"
#include "extension/extension-widget.hpp"
#include "extension/extension.hpp"
#include "extension/manager/extension-manager.hpp"
#include "navigation-controller.hpp"
#include "root-search/extensions/extension-root-provider.hpp"
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "services/extension-registry/extension-registry.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "services/toast/toast-service.hpp"
#include "theme/theme.hpp"
#include "ui/action-panel/action-panel-state.hpp"
#include "ui/action-panel/action.hpp"
#include "ui/alert/alert.hpp"
#include "ui/settings/settings-controller.hpp"
#include "vicinae.hpp"
#include "widgets/widget-layout.hpp"
#include "widgets/widget-presenter.hpp"
#include "widgets/widget-session.hpp"

namespace {

constexpr auto MEDIA_TOGGLE = QStringView(u"media:toggle");
constexpr auto MEDIA_NEXT = QStringView(u"media:next");
constexpr auto MEDIA_PREVIOUS = QStringView(u"media:previous");
constexpr int MAX_REFRESH_BACKOFF = 4;

/**
 * Visits the actions of a panel with a path that names each of them across renders: the titles of the
 * submenus that lead to it, its own title and how many actions with that title came before it. Handlers
 * change with every run of the widget, paths don't.
 */
class ActionWalk {
public:
  using Visitor = std::function<bool(const QString &path, const ActionModel &action)>;

  explicit ActionWalk(Visitor visitor) : m_visitor(std::move(visitor)) {}

  bool panel(const ActionPannelModel &model) {
    for (const auto &child : model.children) {
      if (const auto *action = std::get_if<ActionModel>(&child)) {
        if (visit({}, *action)) return true;
      } else if (const auto *section = std::get_if<ActionPannelSectionPtr>(&child)) {
        if (*section && this->section({}, **section)) return true;
      } else if (const auto *submenu = std::get_if<ActionPannelSubmenuPtr>(&child)) {
        if (*submenu && this->submenu({}, **submenu)) return true;
      }
    }
    return false;
  }

private:
  bool visit(const QString &prefix, const ActionModel &action) {
    const auto key = prefix + QString::fromStdString(action.title);
    const auto occurrence = m_occurrences[key]++;
    return m_visitor(key + u'#' + QString::number(occurrence), action);
  }

  bool section(const QString &prefix, const ActionPannelSectionModel &model) {
    for (const auto &item : model.items) {
      if (const auto *action = std::get_if<ActionModel>(&item)) {
        if (visit(prefix, *action)) return true;
      } else if (const auto *submenu = std::get_if<ActionPannelSubmenuPtr>(&item)) {
        if (*submenu && this->submenu(prefix, **submenu)) return true;
      }
    }
    return false;
  }

  bool submenu(const QString &prefix, const ActionPannelSubmenuModel &model) {
    const auto inner = prefix + QString::fromStdString(model.title) + u'/';
    for (const auto &child : model.children) {
      if (const auto *action = std::get_if<ActionModel>(&child)) {
        if (visit(inner, *action)) return true;
      } else if (const auto *section = std::get_if<ActionPannelSectionPtr>(&child)) {
        if (*section && this->section(inner, **section)) return true;
      } else if (const auto *nested = std::get_if<ActionPannelSubmenuPtr>(&child)) {
        if (*nested && submenu(inner, **nested)) return true;
      }
    }
    return false;
  }

  Visitor m_visitor;
  std::unordered_map<QString, int> m_occurrences;
};

std::optional<std::string> findHandler(const ActionPannelModel &model, const QString &path) {
  std::optional<std::string> handler;
  ActionWalk([&](const QString &candidate, const ActionModel &action) {
    if (candidate != path) return false;
    handler = action.onAction;
    return true;
  }).panel(model);
  return handler;
}

std::optional<QString> firstActionPath(const ActionPannelModel &model) {
  std::optional<QString> path;
  ActionWalk([&](const QString &candidate, const ActionModel &) {
    path = candidate;
    return true;
  }).panel(model);
  return path;
}

const WidgetItemModel *findItem(const WidgetModel &model, const QString &id) {
  const auto it = std::ranges::find(model.items, std::optional(id), &WidgetItemModel::id);
  return it != model.items.end() ? &*it : nullptr;
}

std::filesystem::path savedCardPath(const std::string &id) {
  const auto hash = QCryptographicHash::hash(QByteArray::fromStdString(id), QCryptographicHash::Sha1).toHex();
  return Omnicast::stateDir() / "widgets" / (hash.toStdString() + ".json");
}

// a card that leaves the row forgets what it showed
void forget(const std::string &id) {
  std::error_code ec;
  std::filesystem::remove(savedCardPath(id), ec);
}

bool sameRow(std::span<const config::WidgetSlot> a, std::span<const config::WidgetSlot> b) {
  return std::ranges::equal(a, b,
                            [](const auto &x, const auto &y) { return x.id == y.id && x.size == y.size; });
}

} // namespace

QString WidgetController::stateName(CardState state) {
  switch (state) {
  case CardState::Loading:
    return QStringLiteral("loading");
  case CardState::Ready:
    return QStringLiteral("ready");
  case CardState::Failed:
    return QStringLiteral("failed");
  case CardState::Setup:
    return QStringLiteral("setup");
  }
  return {};
}

std::filesystem::file_time_type WidgetController::builtAt(const ExtensionWidgetCommand &widget) {
  std::error_code ec;
  return std::filesystem::last_write_time(widget.manifest().entrypoint, ec);
}

bool WidgetController::usesPreferences(const ExtensionWidgetCommand &widget, const EntrypointId &saved) {
  const auto id = widget.uniqueId();
  return saved.entrypoint.empty() ? id.provider == saved.provider : id == saved;
}

WidgetController::WidgetController(ApplicationContext &ctx) : m_ctx(ctx) {
  const auto *services = ctx.services;
  const auto *manager = services->extensionManager();

  connect(services->rootItemManager(), &RootItemManager::itemsChanged, this, [this] {
    if (rebuildCatalog()) syncRow();
  });
  connect(services->extensionRegistry(), &ExtensionRegistry::extensionUninstalled, this,
          &WidgetController::removeExtension);
  connect(services->rootItemManager(), &RootItemManager::preferenceValuesSaved, this,
          [this](const EntrypointId &id) {
            for (const auto &card : m_cards) {
              if (usesPreferences(*card->widget, id)) restart(*card);
            }
            emit preferencesSaved(id);
          });
  connect(services->config(), &config::Manager::configChanged, this,
          [this](const config::ConfigValue &next, const config::ConfigValue &prev) {
            if (rebuildCatalog() || !sameRow(next.widgets.row, prev.widgets.row)) syncRow();
            if (next.widgets.visible == prev.widgets.visible) return;
            // hidden widgets don't run, not even in the background
            for (const auto &card : m_cards) {
              if (next.widgets.visible) {
                start(*card, m_shown);
              } else {
                stop(*card);
                if (card->refreshTimer) card->refreshTimer->stop();
              }
            }
            emit rowChanged();
          });
  // cards show the colors of the theme
  connect(&ThemeService::instance(), &ThemeService::themeChanged, this, [this] {
    for (const auto &card : m_cards) {
      if (!card->saved.isEmpty()) restore(*card);
      notify(*card);
    }
  });
  connect(manager, &ExtensionManager::started, this, [this] {
    m_started = true;
    // every widget runs once at startup, so that the row is current when it is first shown
    for (const auto &card : m_cards)
      start(*card, m_shown);
  });

  m_started = manager->isRunning();
  rebuildCatalog();
  syncRow();
}

WidgetController::~WidgetController() {
  for (const auto &card : m_cards)
    destroy(*card);
}

std::vector<std::shared_ptr<ExtensionWidgetCommand>> WidgetController::catalog() const { return m_catalog; }

std::shared_ptr<ExtensionWidgetCommand> WidgetController::findWidget(const std::string &id) const {
  const auto it = std::ranges::find_if(
      m_catalog, [&](const auto &widget) { return static_cast<std::string>(widget->uniqueId()) == id; });
  return it != m_catalog.end() ? *it : nullptr;
}

bool WidgetController::rebuildCatalog() {
  std::vector<std::shared_ptr<ExtensionWidgetCommand>> catalog;
  const auto &providers = m_ctx.services->config()->value().providers;

  for (const auto *provider : m_ctx.services->rootItemManager()->extensions()) {
    // a disabled extension stays loaded, its widgets don't show or run
    const auto config = providers.find(provider->uniqueId().toStdString());
    if (config != providers.end() && config->second.enabled == false) continue;
    const auto *extension = dynamic_cast<const Extension *>(provider->repository().get());
    if (!extension) continue;
    catalog.insert(catalog.end(), extension->widgets().begin(), extension->widgets().end());
  }

  std::ranges::sort(catalog, [](const auto &a, const auto &b) {
    return QString::localeAwareCompare(a->name(), b->name()) < 0;
  });

  // the root index rebuilds often, with the same commands
  if (catalog == m_catalog) return false;

  auto builds = catalog | std::views::transform([](const auto &widget) {
                  return std::pair(static_cast<std::string>(widget->uniqueId()), builtAt(*widget));
                }) |
                std::ranges::to<std::vector>();

  m_catalog = std::move(catalog);
  if (builds != m_catalogBuilds) {
    m_catalogBuilds = std::move(builds);
    emit catalogChanged();
  }
  return true;
}

void WidgetController::syncRow() {
  const auto shape = [this] {
    return m_cards | std::views::transform([](const auto &card) {
             return std::tuple(card->id, card->size, card->widget.get());
           }) |
           std::ranges::to<std::vector>();
  };
  const auto before = shape();
  const auto selectedId = m_selected >= 0 && m_selected < std::ssize(m_cards)
                              ? std::optional(m_cards.at(m_selected)->id)
                              : std::nullopt;
  std::vector<std::unique_ptr<Card>> next;
  std::vector<Card *> added;
  std::vector<Card *> rebuilt;
  next.reserve(widget_layout::MAX_CARDS);
  added.reserve(widget_layout::MAX_CARDS);
  rebuilt.reserve(widget_layout::MAX_CARDS);

  for (const auto &slot : configuredRow()) {
    auto widget = findWidget(slot.id);
    if (!widget) continue;

    // cards already taken for the new row leave an empty slot behind
    const auto existing =
        std::ranges::find_if(m_cards, [&](const auto &card) { return card && card->id == slot.id; });
    std::unique_ptr<Card> card;

    if (existing != m_cards.end()) {
      card = std::move(*existing);
    } else {
      card = std::make_unique<Card>();
      card->id = slot.id;
      added.emplace_back(card.get());
    }

    card->size = slot.size;

    if (card->widget != widget) {
      // the registry hands out new commands whenever it reloads: only a new bundle means a new widget
      const auto built = builtAt(*widget);
      const bool changed = card->widget && built != card->builtAt;
      card->widget = std::move(widget);
      card->builtAt = built;
      // the extension was rebuilt or updated: what was saved may not match it anymore
      if (changed) {
        card->saved.clear();
        rebuilt.emplace_back(card.get());
      }
    }

    next.emplace_back(std::move(card));
  }

  for (const auto &card : m_cards) {
    if (card) destroy(*card);
  }

  // a widget of the row may be missing, the others share the row equally then
  const auto sizes = next | std::views::transform([](const auto &card) { return card->size; }) |
                     std::ranges::to<std::vector>();
  for (const auto &[card, size] : std::views::zip(next, widget_layout::fitted(sizes)))
    card->size = size;

  m_cards = std::move(next);

  // a smaller page count after a resize keeps the card on a page that exists
  for (const auto &[index, card] : vicinae::enumerate(m_cards))
    card->page = std::min(card->page, pageCount(static_cast<int>(index)) - 1);

  // only once the row is complete: a run that fails at once looks its card up in it
  for (auto *card : rebuilt)
    restart(*card);

  for (auto *card : added) {
    restore(*card);
    if (!card->saved.isEmpty()) card->state = CardState::Ready;
    start(*card, m_shown);
  }

  if (m_selected >= 0) {
    const auto previous = m_selected;
    const auto it =
        std::ranges::find(m_cards, selectedId, [](const auto &card) { return std::optional(card->id); });
    if (it != m_cards.end()) {
      m_selected = static_cast<int>(std::distance(m_cards.begin(), it));
    } else if (m_cards.empty()) {
      m_selected = -1;
    } else {
      m_selected = std::min(m_selected, static_cast<int>(m_cards.size()) - 1);
    }
    if (m_selected != previous || it == m_cards.end()) emit selectionChanged();
  }

  if (shape() != before) emit rowChanged();
}

widget_layout::Row WidgetController::configuredRow() const {
  return widget_layout::normalized(m_ctx.services->config()->value().widgets.row);
}

void WidgetController::saveRow(widget_layout::Row row) {
  m_ctx.services->config()->mergeWithUser(
      {.widgets = config::Partial<config::WidgetsConfig>{.row = std::move(row)}});
  // the configuration notifies only when the file changed
  syncRow();
}

std::vector<int> WidgetController::sizes() const {
  return m_cards | std::views::transform([](const auto &card) { return card->size; }) |
         std::ranges::to<std::vector>();
}

void WidgetController::saveSizes(std::span<const int> sizes) {
  widget_layout::Row sized;
  sized.reserve(m_cards.size());
  for (const auto &[card, size] : std::views::zip(m_cards, sizes))
    sized.emplace_back(config::WidgetSlot{.id = card->id, .size = size});
  saveRow(widget_layout::withSizes(configuredRow(), sized));
}

void WidgetController::removeExtension(const QString &extensionId) {
  const auto ids =
      m_catalog |
      std::views::filter([&](const auto &widget) { return widget->extensionId() == extensionId; }) |
      std::views::transform([](const auto &widget) { return static_cast<std::string>(widget->uniqueId()); }) |
      std::ranges::to<std::vector>();
  if (ids.empty()) return;

  auto row = configuredRow();
  const auto size = row.size();
  row = widget_layout::remove(std::move(row), ids);
  if (row.size() != size) saveRow(std::move(row));
  for (const auto &id : ids)
    forget(id);
}

bool WidgetController::isVisible() const { return m_ctx.services->config()->value().widgets.visible; }

void WidgetController::setVisible(bool visible) {
  if (visible == isVisible()) return;
  m_ctx.services->config()->mergeWithUser(
      {.widgets = config::Partial<config::WidgetsConfig>{.visible = visible}});
}

bool WidgetController::isFull() const { return m_cards.size() >= widget_layout::MAX_CARDS; }

bool WidgetController::contains(const std::string &id) const {
  return std::ranges::any_of(m_cards, [&](const auto &card) { return card->id == id; });
}

bool WidgetController::add(const std::string &id, int position) {
  if (isFull() || contains(id) || !findWidget(id)) return false;

  const std::string before = position >= 0 && position < std::ssize(m_cards) ? m_cards.at(position)->id : "";

  auto row = configuredRow();
  // widgets that aren't installed make room for one that is
  if (row.size() >= widget_layout::MAX_CARDS)
    std::erase_if(row, [this](const auto &slot) { return !findWidget(slot.id); });
  saveRow(widget_layout::add(std::move(row), id, before));
  return true;
}

bool WidgetController::remove(const std::string &id) {
  auto row = configuredRow();
  if (!std::ranges::contains(row, id, &config::WidgetSlot::id)) return false;

  saveRow(widget_layout::remove(std::move(row), std::span(&id, 1)));
  forget(id);
  return true;
}

bool WidgetController::canMove(int index, int offset) const {
  const auto target = index + offset;
  return index >= 0 && index < std::ssize(m_cards) && target >= 0 && target < std::ssize(m_cards);
}

bool WidgetController::move(int index, int offset) {
  if (!canMove(index, offset)) return false;
  return moveTo(index, index + offset);
}

bool WidgetController::canResize(int index, bool larger) const {
  if (index < 0 || index >= std::ssize(m_cards)) return false;
  const auto current = sizes();
  return (larger ? widget_layout::larger(current, index) : widget_layout::smaller(current, index))
      .has_value();
}

bool WidgetController::resize(int index, bool larger) {
  if (index < 0 || index >= std::ssize(m_cards)) return false;

  const auto current = sizes();
  const auto next = larger ? widget_layout::larger(current, index) : widget_layout::smaller(current, index);
  if (!next) return false;

  saveSizes(*next);
  return true;
}

bool WidgetController::moveTo(int from, int to) {
  const auto count = std::ssize(m_cards);
  if (from == to || from < 0 || to < 0 || from >= count || to >= count) return false;

  saveRow(widget_layout::moveTo(configuredRow(), m_cards.at(from)->id, m_cards.at(to)->id));
  return true;
}

std::optional<std::vector<int>> WidgetController::sizesWith(int index, int size) const {
  if (index < 0 || index >= std::ssize(m_cards)) return std::nullopt;
  return widget_layout::resize(sizes(), index, size);
}

bool WidgetController::setSize(int index, int size) {
  const auto next = sizesWith(index, size);
  if (!next) return false;

  saveSizes(*next);
  return true;
}

void WidgetController::setShown(bool shown) {
  if (m_shown == shown) return;
  m_shown = shown;

  for (const auto &card : m_cards) {
    if (shown) {
      if (card->stopTimer) card->stopTimer->stop();
      if (!card->session || !card->session->isRunning()) start(*card, true);
      continue;
    }

    if (!card->session) continue;
    if (!card->stopTimer) {
      card->stopTimer = makeTimer(card->id, [this](Card &card) {
        if (m_shown) return;
        stop(card);
        scheduleRefresh(card);
      });
    }
    card->stopTimer->start(STOP_GRACE);
  }

  if (!shown) clearSelection();
}

QTimer *WidgetController::makeTimer(const std::string &id, const std::function<void(Card &)> &fn) {
  auto *timer = new QTimer(this);
  timer->setSingleShot(true);
  // looked up by id: the card may be gone by the time the timer fires
  connect(timer, &QTimer::timeout, this, [this, id, fn] {
    if (auto *card = findCard(id)) fn(*card);
  });
  return timer;
}

WidgetController::Card *WidgetController::findCard(const std::string &id) {
  const auto it = std::ranges::find(m_cards, id, [](const auto &card) { return card->id; });
  return it != m_cards.end() ? it->get() : nullptr;
}

int WidgetController::indexOf(const Card *card) const {
  const auto it = std::ranges::find(m_cards, card, [](const auto &c) { return c.get(); });
  return it != m_cards.end() ? static_cast<int>(std::distance(m_cards.begin(), it)) : -1;
}

bool WidgetController::missingRequiredPreference(const ExtensionWidgetCommand &widget) const {
  const auto *services = m_ctx.services;
  const auto definitions = widget.mergedPreferences();
  const auto values = preferences::forLaunch(widget.preferenceValues(*services->rootItemManager()),
                                             definitions, *services->appDb());
  return preferences::missingRequired(definitions, values) != nullptr;
}

void WidgetController::start(Card &card, bool visible) {
  if (!m_started || !isVisible() || (card.session && card.session->isRunning())) return;

  if (card.refreshTimer) card.refreshTimer->stop();

  if (missingRequiredPreference(*card.widget)) {
    card.state = CardState::Setup;
    card.error = tr("Complete setup to see live data.");
    notify(card);
    return;
  }

  if (card.state == CardState::Setup) {
    card.state = CardState::Loading;
    card.error.clear();
  }

  auto *session = new WidgetSession(m_ctx, card.widget, this);
  const auto id = card.id;
  card.session = session;

  connect(session, &WidgetSession::rendered, this, [this, id, session](const WidgetModel &model) {
    auto *card = findCard(id);
    if (card && card->session == session) handleRender(*card, model);
  });
  connect(session, &WidgetSession::failed, this, [this, id, session](const QString &error) {
    auto *card = findCard(id);
    if (card && card->session == session) handleFailure(*card, error);
  });

  session->start(visible ? WidgetSession::VISIBLE_TIMEOUT : WidgetSession::BACKGROUND_TIMEOUT);
}

void WidgetController::stop(Card &card) {
  if (card.stopTimer) card.stopTimer->stop();
  if (card.unsaved) {
    persist(card);
    card.unsaved = false;
  }
  std::erase_if(m_pending, [&](const auto &action) { return action.cardId == card.id; });
  if (!card.session) return;

  card.session->stop();
  card.session->deleteLater();
  card.session = nullptr;
}

void WidgetController::restart(Card &card) {
  stop(card);
  card.failedRefreshes = 0;
  start(card, m_shown);
}

void WidgetController::destroy(Card &card) {
  stop(card);
  if (card.stopTimer) card.stopTimer->deleteLater();
  if (card.refreshTimer) card.refreshTimer->deleteLater();
}

void WidgetController::scheduleRefresh(Card &card) {
  const auto &interval = card.widget->widget().interval;
  if (!interval || !isVisible()) return;

  if (!card.refreshTimer) {
    card.refreshTimer = makeTimer(card.id, [this](Card &card) {
      if (card.session && card.session->isRunning()) return;
      start(card, m_shown);
    });
  }

  const auto backoff = 1U << static_cast<unsigned>(std::min(card.failedRefreshes, MAX_REFRESH_BACKOFF));
  card.refreshTimer->start(*interval * static_cast<int>(backoff));
}

void WidgetController::handleRender(Card &card, const WidgetModel &model) {
  card.live = model;

  if (!model.isLoading) {
    card.shown = model;
    card.state = CardState::Ready;
    card.error.clear();
    card.failedRefreshes = 0;
    card.completedAt = std::chrono::system_clock::now();
    card.saved.clear();
    card.unsaved = true;
    runPendingActions(card);
  } else if (!card.session->isComplete() && card.saved.isEmpty() && !card.shown) {
    card.shown = model;
  }

  card.page = std::min(card.page, std::max(0, pageCount(indexOf(&card)) - 1));
  notify(card);

  // a background run ends with its first complete render; a hidden row's runs end with their grace period
  const bool lingering = card.stopTimer && card.stopTimer->isActive();
  const bool pending =
      std::ranges::any_of(m_pending, [&](const auto &action) { return action.cardId == card.id; });
  if (!model.isLoading && !m_shown && !lingering && !pending) {
    stop(card);
    scheduleRefresh(card);
  }
}

void WidgetController::handleFailure(Card &card, const QString &error) {
  if (card.session) card.session->deleteLater();
  card.session = nullptr;
  card.live.reset();

  const bool hadPending =
      std::erase_if(m_pending, [&](const auto &action) { return action.cardId == card.id; });
  if (hadPending) m_ctx.services->toastService()->failure(tr("Action failed"), error);

  const bool hasContent = card.shown.has_value() || !card.saved.isEmpty();

  // a refresh in the background keeps what the card showed, until the row is shown again
  if (m_shown || !hasContent) {
    card.state = CardState::Failed;
    card.error = error;
    notify(card);
  }

  ++card.failedRefreshes;
  qWarning().noquote() << "Widget" << QString::fromStdString(card.id) << "failed:" << error;
  if (!m_shown) scheduleRefresh(card);
}

void WidgetController::notify(Card &card) {
  if (const auto index = indexOf(&card); index >= 0) emit cardChanged(index);
}

void WidgetController::persist(const Card &card) {
  if (!card.shown) return;

  const auto path = savedCardPath(card.id);
  std::error_code ec;
  std::filesystem::create_directories(path.parent_path(), ec);

  const QJsonObject object{
      {QStringLiteral("id"), QString::fromStdString(card.id)},
      {
          QStringLiteral("completedAt"),
          static_cast<qint64>(
              std::chrono::duration_cast<std::chrono::milliseconds>(card.completedAt.time_since_epoch())
                  .count()),
      },
      {QStringLiteral("card"), QJsonObject::fromVariantMap(widget_presenter::presentForSaving(*card.shown))},
  };

  QFile file(path);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
    qWarning() << "Failed to save widget card" << file.fileName() << file.errorString();
    return;
  }
  file.write(QJsonDocument(object).toJson(QJsonDocument::Compact));
}

void WidgetController::restore(Card &card) const {
  QFile file(savedCardPath(card.id));
  if (!file.open(QIODevice::ReadOnly)) return;

  const auto object = QJsonDocument::fromJson(file.readAll()).object();
  if (object.value(QStringLiteral("id")).toString().toStdString() != card.id) return;

  card.saved = object.value(QStringLiteral("card")).toObject().toVariantMap();
  widget_presenter::resolveColors(card.saved);
  card.completedAt = std::chrono::system_clock::time_point(
      std::chrono::milliseconds(object.value(QStringLiteral("completedAt")).toInteger()));
}

namespace {

std::optional<std::pair<WidgetTemplate, QString>> templateOf(const WidgetController::Card &card) {
  if (card.shown) return std::pair(card.shown->kind, card.shown->variant);
  if (const auto kind =
          widgetTemplateFromName(card.saved.value(QStringLiteral("kind")).toString().toStdString())) {
    return std::pair(*kind, card.saved.value(QStringLiteral("variant")).toString());
  }
  return std::nullopt;
}

std::size_t itemCount(const WidgetController::Card &card) {
  if (card.shown) return card.shown->items.size();
  return static_cast<std::size_t>(card.saved.value(QStringLiteral("items")).toList().size());
}

} // namespace

int WidgetController::itemsPerPage(int index) const {
  if (index < 0 || index >= std::ssize(m_cards)) return 1;
  const auto &card = *m_cards.at(index);
  const auto kind = templateOf(card);
  if (!kind) return 1;
  return widget_layout::itemsPerPage(kind->first, kind->second, card.size);
}

int WidgetController::pageCount(int index) const {
  if (index < 0 || index >= std::ssize(m_cards)) return 1;
  return widget_layout::pageCount(itemCount(*m_cards.at(index)), itemsPerPage(index));
}

void WidgetController::setPage(int index, int page) {
  if (index < 0 || index >= std::ssize(m_cards)) return;
  const auto count = pageCount(index);
  // paging wraps around
  const auto next = ((page % count) + count) % count;
  auto &card = *m_cards.at(index);
  if (card.page == next) return;
  card.page = next;
  notify(card);
}

std::vector<const WidgetItemModel *> WidgetController::visibleItems(int index) const {
  std::vector<const WidgetItemModel *> items;
  if (index < 0 || index >= std::ssize(m_cards)) return items;

  const auto &card = *m_cards.at(index);
  if (!card.shown) return items;
  const auto perPage = itemsPerPage(index);
  const auto &all = card.shown->items;
  const auto begin = std::min(static_cast<std::size_t>(card.page) * perPage, all.size());
  const auto end = std::min<std::size_t>(begin + perPage, all.size());

  items.reserve(end - begin);
  for (auto i = begin; i < end; ++i)
    items.emplace_back(&all.at(i));
  return items;
}

void WidgetController::select(int index) {
  if (index < 0 || index >= std::ssize(m_cards)) return;
  if (m_selected == index) return;
  m_selected = index;
  m_lastSelected = m_cards.at(index)->id;
  emit selectionChanged();
}

void WidgetController::selectLastOrFirst() {
  if (m_cards.empty()) return;
  const auto it = std::ranges::find(m_cards, m_lastSelected, [](const auto &card) { return card->id; });
  select(it != m_cards.end() ? static_cast<int>(std::distance(m_cards.begin(), it)) : 0);
}

void WidgetController::clearSelection() {
  if (m_selected < 0) return;
  m_selected = -1;
  emit selectionChanged();
}

void WidgetController::addWidgetActions(ActionPanelState &panel, Card &card, const ActionPannelModel &model,
                                        const std::optional<QString> &itemId) {
  std::unordered_map<std::string, QString> paths;
  ActionWalk([&](const QString &path, const ActionModel &action) {
    paths.emplace(action.onAction, path);
    return false;
  }).panel(model);

  const auto cardId = card.id;
  const auto notify = [this, cardId, itemId, paths](const QString &handler, const QJsonArray &args) {
    const auto it = paths.find(handler.toStdString());
    if (it != paths.end() && args.isEmpty()) {
      runAction({.cardId = cardId, .itemId = itemId, .path = it->second});
      return;
    }
    // a submenu opening or searching: it belongs to the current run
    const auto *card = findCard(cardId);
    if (card && card->session && card->session->isRunning()) card->session->activate(handler, args);
  };

  const auto built = ExtensionActionPanelBuilder::build(model, notify);
  for (const auto &section : built->sections()) {
    auto *target = panel.createSection(section->name());
    for (const auto &action : section->actions())
      target->addAction(action);
  }
}

std::unique_ptr<ActionPanelState> WidgetController::actionPanel(int index) {
  if (index < 0 || index >= std::ssize(m_cards)) return nullptr;

  auto &card = *m_cards.at(index);
  const auto cardId = card.id;
  const auto widget = card.widget;
  auto panel = std::make_unique<ActionPanelState>();
  panel->setTitle(widget->name());
  // Enter runs the widget's own first action: Raycast's actions never become primary by position
  panel->setAutoSelectPrimary(false);

  const auto action = [](const QString &title, BuiltinIcon icon, const std::function<void()> &fn) {
    return std::make_shared<StaticAction>(title, ImageURL::builtin(icon), fn);
  };

  if (card.state == CardState::Setup) {
    auto *section = panel->createSection();
    const auto setup = action(tr("Set Up Extension"), BuiltinIcon::Cog,
                              [this, widget] { widget->openPreferences(*m_ctx.settings); });
    setup->setPrimary(true);
    section->addAction(setup);
    section->addAction(action(tr("Show Widget Error"), BuiltinIcon::Warning,
                              [this, cardId] { showError(indexOf(findCard(cardId))); }));
  } else if (card.state == CardState::Failed) {
    auto *section = panel->createSection();
    const auto error = action(tr("Show Widget Error"), BuiltinIcon::Warning,
                              [this, cardId] { showError(indexOf(findCard(cardId))); });
    error->setPrimary(true);
    section->addAction(error);
  } else if (const auto *model = card.live ? &*card.live : card.shown ? &*card.shown : nullptr) {
    // an item's actions come first when the page shows that item alone
    const auto items = visibleItems(index);
    if (const auto &only = items.size() == 1 ? items.front()->id : std::nullopt; only) {
      if (const auto *item = findItem(*model, *only); item && item->actions) {
        addWidgetActions(*panel, card, *item->actions, item->id);
      }
    }

    if (model->actions) addWidgetActions(*panel, card, *model->actions, std::nullopt);

    if (model->kind == WidgetTemplate::Media && model->media) {
      auto *section = panel->createSection();
      const auto media = [this, cardId](QStringView path) {
        return [this, cardId, path] {
          runAction({.cardId = cardId, .itemId = std::nullopt, .path = path.toString()});
        };
      };
      if (model->onTogglePlayback) {
        const auto toggle = model->media->isPlaying
                                ? action(tr("Pause"), BuiltinIcon::Pause, media(MEDIA_TOGGLE))
                                : action(tr("Play"), BuiltinIcon::Play, media(MEDIA_TOGGLE));
        toggle->setShortcut(Keyboard::Shortcut(Qt::Key_P, Qt::ControlModifier));
        // without actions of its own, Play/Pause is the card's primary action
        toggle->setPrimary(panel->actionCount() == 0);
        section->addAction(toggle);
      }
      if (model->onNext) {
        const auto next = action(tr("Next Track"), BuiltinIcon::Forward, media(MEDIA_NEXT));
        next->setShortcut(Keyboard::Shortcut(Qt::Key_Right, Qt::AltModifier));
        section->addAction(next);
      }
      if (model->onPrevious) {
        const auto previous = action(tr("Previous Track"), BuiltinIcon::Rewind, media(MEDIA_PREVIOUS));
        previous->setShortcut(Keyboard::Shortcut(Qt::Key_Left, Qt::AltModifier));
        section->addAction(previous);
      }
    }
  }

  if (const auto pages = pageCount(index); pages > 1) {
    auto *section = panel->createSection();
    const bool single = itemsPerPage(index) == 1;
    const auto previous =
        action(single ? tr("Previous Item") : tr("Previous Page"), BuiltinIcon::ChevronUp, [this, cardId] {
          if (const auto i = indexOf(findCard(cardId)); i >= 0) setPage(i, m_cards.at(i)->page - 1);
        });
    previous->setShortcut(Keyboard::Shortcut(Qt::Key_Up, Qt::ControlModifier | Qt::ShiftModifier));
    const auto next =
        action(single ? tr("Next Item") : tr("Next Page"), BuiltinIcon::ChevronDown, [this, cardId] {
          if (const auto i = indexOf(findCard(cardId)); i >= 0) setPage(i, m_cards.at(i)->page + 1);
        });
    next->setShortcut(Keyboard::Shortcut(Qt::Key_Down, Qt::ControlModifier | Qt::ShiftModifier));
    section->addAction(previous);
    section->addAction(next);
  }

  if (m_cards.size() > 1) {
    auto *section = panel->createSection();
    const auto mover = [this, cardId](int offset) {
      return [this, cardId, offset] { move(indexOf(findCard(cardId)), offset); };
    };
    if (canMove(index, -1)) {
      const auto left = action(tr("Move Left"), BuiltinIcon::ArrowLeft, mover(-1));
      left->setShortcut(Keyboard::Shortcut(Qt::Key_Left, Qt::ControlModifier | Qt::AltModifier));
      section->addAction(left);
    }
    if (canMove(index, 1)) {
      const auto right = action(tr("Move Right"), BuiltinIcon::ArrowRight, mover(1));
      right->setShortcut(Keyboard::Shortcut(Qt::Key_Right, Qt::ControlModifier | Qt::AltModifier));
      section->addAction(right);
    }

    const auto resizer = [this, cardId](bool larger) {
      return [this, cardId, larger] { resize(indexOf(findCard(cardId)), larger); };
    };
    if (canResize(index, false)) {
      const auto smaller = action(tr("Make Smaller"), BuiltinIcon::Minimize, resizer(false));
      smaller->setShortcut(Keyboard::Shortcut(Qt::Key_Minus, Qt::ControlModifier));
      section->addAction(smaller);
    }
    if (canResize(index, true)) {
      const auto larger = action(tr("Make Larger"), BuiltinIcon::Maximize, resizer(true));
      larger->setShortcut(Keyboard::Shortcut(Qt::Key_Plus, Qt::ControlModifier));
      larger->addShortcut(Keyboard::Shortcut(Qt::Key_Equal, Qt::ControlModifier));
      section->addAction(larger);
    }
  }

  {
    auto *section = panel->createSection();
    if (!widget->preferences().empty()) {
      const auto configure = action(tr("Configure Widget"), BuiltinIcon::Cog,
                                    [this, widget] { widget->openPreferences(*m_ctx.settings); });
      configure->setShortcut(Keyboard::Shortcut(Qt::Key_Comma, Qt::ControlModifier | Qt::ShiftModifier));
      section->addAction(configure);
    }
    const auto configureExtension = action(tr("Configure Extension"), BuiltinIcon::Cog, [this, widget] {
      m_ctx.settings->openExtensionPreferences({widget->uniqueId().provider, {}});
    });
    configureExtension->setShortcut(Keyboard::Shortcut(Qt::Key_Comma, Qt::ControlModifier | Qt::AltModifier));
    section->addAction(configureExtension);
  }

  {
    auto *section = panel->createSection();
    const auto remove = action(tr("Remove Widget"), BuiltinIcon::Trash, [this, cardId] {
      const auto index = indexOf(findCard(cardId));
      const bool wasSelected = index >= 0 && index == m_selected;
      this->remove(cardId);
      // the selection moves to the neighbour that took the card's place
      if (wasSelected && !m_cards.empty()) select(std::min(index, static_cast<int>(m_cards.size()) - 1));
    });
    remove->setShortcut(Keybind::RemoveAction);
    remove->setStyle(AbstractAction::Style::Danger);
    section->addAction(remove);
  }

  {
    auto *section = panel->createSection();
    section->addAction(action(tr("Manage Widgets"), BuiltinIcon::AppWindowGrid3x3, [this] {
      m_ctx.settings->openSubpage(QStringLiteral("widgets"), QStringLiteral("manage"));
    }));
    const auto hide = action(tr("Hide All Widgets"), BuiltinIcon::EyeDisabled, [this] { setVisible(false); });
    hide->setStyle(AbstractAction::Style::Danger);
    section->addAction(hide);
  }

  // the first primary wins: an item's actions come before the card's
  AbstractAction *primary = nullptr;
  for (const auto &section : panel->sections()) {
    for (const auto &entry : section->actions()) {
      if (!entry->isPrimary()) continue;
      if (primary) {
        entry->setPrimary(false);
        continue;
      }
      primary = entry.get();
      const auto own = primary->shortcut();
      primary->setShortcut(Keyboard::Shortcut::enter());
      if (own) primary->addShortcut(*own);
    }
  }

  return panel;
}

bool WidgetController::activateItem(int index, int position) {
  const auto items = visibleItems(index);
  if (position < 0 || position >= std::ssize(items)) return false;

  const auto *item = items.at(position);
  if (!item->actions || !item->id) return false;

  const auto path = firstActionPath(*item->actions);
  if (!path) return false;

  runAction({.cardId = m_cards.at(index)->id, .itemId = item->id, .path = *path});
  return true;
}

std::vector<WidgetController::RowNumber> WidgetController::rowNumbers() {
  std::vector<RowNumber> numbers;
  numbers.reserve(ROW_NUMBERS);
  for (int card = 0; card < std::ssize(m_cards) && numbers.size() < ROW_NUMBERS; ++card) {
    const auto items = visibleItems(card);
    if (items.empty()) {
      auto panel = actionPanel(card);
      if (!panel) continue;
      panel->finalize();
      if (panel->primaryAction()) numbers.emplace_back(RowNumber{.card = card, .position = -1});
      continue;
    }
    for (int position = 0; position < std::ssize(items) && numbers.size() < ROW_NUMBERS; ++position) {
      const auto *item = items.at(position);
      if (item->id && item->actions && firstActionPath(*item->actions))
        numbers.emplace_back(RowNumber{.card = card, .position = position});
    }
  }
  return numbers;
}

bool WidgetController::activateRowNumber(int number) {
  const auto numbers = rowNumbers();
  if (number < 1 || number > std::ssize(numbers)) return false;

  const auto &target = numbers.at(number - 1);
  if (target.position >= 0) return activateItem(target.card, target.position);
  activatePrimary(target.card);
  return true;
}

void WidgetController::activatePrimary(int index) {
  auto panel = actionPanel(index);
  if (!panel) return;
  panel->finalize();
  if (auto *action = panel->primaryAction()) action->execute(&m_ctx);
}

void WidgetController::togglePlayback(int index) {
  if (index < 0 || index >= std::ssize(m_cards)) return;
  runAction({.cardId = m_cards.at(index)->id, .itemId = std::nullopt, .path = MEDIA_TOGGLE.toString()});
}

void WidgetController::showError(int index) {
  if (index < 0 || index >= std::ssize(m_cards)) return;
  const auto error = m_cards.at(index)->error;

  auto *alert = new CallbackAlertWidget;
  alert->setTitle(tr("Widget Error"));
  alert->setMessage(error);
  alert->setIcon(ImageURL::builtin(BuiltinIcon::Warning).setFill(SemanticColor::Red));
  alert->setConfirmText(tr("Copy Error"), SemanticColor::Foreground);
  alert->setConfirmCallback([this, error] { m_ctx.services->clipman()->copyText(error); });
  m_ctx.navigation->setDialog(alert);
}

void WidgetController::runAction(const PendingAction &action) {
  auto *card = findCard(action.cardId);
  if (!card) return;

  if (card->session && card->session->isRunning() && card->session->isComplete() && card->live) {
    const auto &model = *card->live;
    std::optional<std::string> handler;

    if (action.path == MEDIA_TOGGLE) {
      handler = model.onTogglePlayback.transform(&QString::toStdString);
    } else if (action.path == MEDIA_NEXT) {
      handler = model.onNext.transform(&QString::toStdString);
    } else if (action.path == MEDIA_PREVIOUS) {
      handler = model.onPrevious.transform(&QString::toStdString);
    } else if (action.itemId) {
      if (const auto *item = findItem(model, *action.itemId); item && item->actions) {
        handler = findHandler(*item->actions, action.path);
      }
    } else if (model.actions) {
      handler = findHandler(*model.actions, action.path);
    }

    if (!handler) {
      m_ctx.services->toastService()->failure(
          tr("This widget action has expired. Try again after refreshing."));
      return;
    }

    card->session->activate(QString::fromStdString(*handler));
    return;
  }

  // the widget isn't running: its handlers are gone, the action runs once it has rendered again
  start(*card, true);
  // a card that can't run, such as one waiting for setup, drops the action
  if (card->session) m_pending.emplace_back(action);
}

void WidgetController::runPendingActions(Card &card) {
  std::vector<PendingAction> actions;
  for (auto it = m_pending.begin(); it != m_pending.end();) {
    if (it->cardId == card.id) {
      actions.emplace_back(std::move(*it));
      it = m_pending.erase(it);
    } else {
      ++it;
    }
  }
  for (const auto &action : actions)
    runAction(action);
}

WidgetSession *WidgetController::preview(const std::string &id, QObject *owner) {
  const auto widget = findWidget(id);
  if (!widget || !m_started) return nullptr;
  return new WidgetSession(m_ctx, widget, owner);
}
