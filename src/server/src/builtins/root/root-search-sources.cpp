#include "builtins/root/root-search-sources.hpp"
#include "actions/app-actions.hpp"
#include "actions/calculator-actions.hpp"
#include "actions/color-actions.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "actions/clipboard-actions.hpp"
#include "theme/colors.hpp"
#include "keyboard/keybind.hpp"
#include "keyboard/keyboard.hpp"
#include "utils/file-list-item.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/global-shortcuts/global-shortcut-service.hpp"
#include "services/news/news-service.hpp"
#include "theme/theme.hpp"
#include "theme/theme-file.hpp"
#include "utils/utils.hpp"
#include <format>

namespace root_search {

const QHash<int, QByteArray> &customRoleNames() {
  static const QHash<int, QByteArray> roles = {
      {Alias, "alias"},
      {AccessoryText, "accessoryText"},
      {AccessoryColor, "accessoryColor"},
      {IsCalculator, "isCalculator"},
      {CalcQuestion, "calcQuestion"},
      {CalcQuestionUnit, "calcQuestionUnit"},
      {CalcAnswer, "calcAnswer"},
      {CalcAnswerUnit, "calcAnswerUnit"},
      {IsFile, "isFile"},
      {IsColor, "isColor"},
      {ColorValue, "colorValue"},
      {ColorNotation, "colorNotation"},
  };
  return roles;
}

const QHash<int, QVariant> &customRoleDefaults() {
  static const QHash<int, QVariant> defaults = {
      {Alias, QString()},      {AccessoryText, QString()},  {AccessoryColor, QString()},
      {IsCalculator, false},   {CalcQuestion, QString()},   {CalcQuestionUnit, QString()},
      {CalcAnswer, QString()}, {CalcAnswerUnit, QString()}, {IsFile, false},
      {IsColor, false},        {ColorValue, QString()},     {ColorNotation, QString()},
  };
  return defaults;
}

QString resolveAccessoryColor(const std::optional<ColorLike> &color) {
  if (!color) return {};
  const auto &theme = ThemeService::instance().theme();
  return std::visit(
      [&](auto &&c) -> QString {
        using T = std::decay_t<decltype(c)>;
        if constexpr (std::is_same_v<T, QColor>) {
          return c.name(QColor::HexArgb);
        } else if constexpr (std::is_same_v<T, QString>) {
          return c;
        } else if constexpr (std::is_same_v<T, SemanticColor>) {
          return theme.resolve(c).name(QColor::HexArgb);
        } else if constexpr (std::is_same_v<T, DynamicColor>) {
          return theme.isLight() ? c.light : c.dark;
        } else {
          return {};
        }
      },
      *color);
}

} // namespace root_search

namespace {

QVariant rootItemAccessoryData(const RootItem *item, int role) {
  if (!item) return {};
  auto acc = item->accessories();
  if (acc.empty()) return {};
  if (role == AccessoryText) return acc.front().text;
  if (role == AccessoryColor) return root_search::resolveAccessoryColor(acc.front().color);
  return {};
}

Keyboard::Shortcut shortcutFor(const RootItemMetadata &meta) {
  if (!meta.shortcut || meta.shortcut->empty()) return {};
  auto *service = ServiceRegistry::instance()->globalShortcuts();
  if (!service || !service->isSupported()) return {};
  return Keyboard::Shortcut::fromString(QString::fromStdString(*meta.shortcut));
}

} // namespace

QString RootLinkSection::itemId(int) const { return m_link ? m_link->url : QString(); }

QString RootLinkSection::itemTitle(int) const { return m_link ? m_link->url : QString(); }

std::optional<ImageURL> RootLinkSection::itemIcon(int) const {
  return m_link ? std::optional(m_link->app->iconUrl()) : std::nullopt;
}

QVariant RootLinkSection::customData(int, int role) const { return {}; }

QHash<int, QByteArray> RootLinkSection::customRoleNames() const { return root_search::customRoleNames(); }
QHash<int, QVariant> RootLinkSection::customRoleDefaults() const { return root_search::customRoleDefaults(); }

std::unique_ptr<QMimeData> RootLinkSection::dragMimeData(int) const {
  if (!m_link) return {};

  auto data = std::make_unique<QMimeData>();
  data->setUrls({QUrl(m_link->url)});
  data->setText(m_link->url);
  return data;
}

std::unique_ptr<ActionPanelState> RootLinkSection::actionPanel(int) const {
  if (!m_link) return nullptr;
  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();
  auto *open =
      new OpenAppAction(m_link->app, tr("Open in %1").arg(m_link->app->displayName()), {m_link->url});
  open->setClearSearch(true);
  section->addAction(open);
  return panel;
}

QString RootCalculatorSection::itemId(int) const {
  return m_result ? QStringLiteral("calc:") + m_result->question.text : QString();
}

QString RootCalculatorSection::itemTitle(int) const {
  return m_result ? m_result->question.text + QStringLiteral(" = ") + m_result->answer.text : QString();
}

std::optional<ImageURL> RootCalculatorSection::itemIcon(int) const {
  return ImageURL::builtin(BuiltinIcon::Calculator);
}

QVariant RootCalculatorSection::customData(int, int role) const {
  if (role == IsCalculator) return true;
  if (!m_result) return {};
  switch (role) {
  case CalcQuestion:
    return m_result->question.text;
  case CalcQuestionUnit:
    return m_result->question.unit ? m_result->question.unit->displayName : QString();
  case CalcAnswer:
    return m_result->answer.text;
  case CalcAnswerUnit:
    return m_result->answer.unit ? m_result->answer.unit->displayName : QString();
  default:
    return {};
  }
}

QHash<int, QByteArray> RootCalculatorSection::customRoleNames() const {
  return root_search::customRoleNames();
}
QHash<int, QVariant> RootCalculatorSection::customRoleDefaults() const {
  return root_search::customRoleDefaults();
}

std::unique_ptr<ActionPanelState> RootCalculatorSection::actionPanel(int) const {
  if (!m_result) return nullptr;
  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();
  auto *copyAnswer = new CopyCalculatorAnswerAction(*m_result);
  copyAnswer->setPrimary(true);
  section->addAction(copyAnswer);
  section->addAction(new CopyCalculatorQuestionAndAnswerAction(*m_result));

  if (auto s = m_result->answer.unformatted) {
    auto copy = new CopyToClipboardAction(Clipboard::Text{*s}, tr("Copy unformatted answer"));
    copy->setShortcut(Keybind::CopyAction);
    section->addAction(copy);
  }

  section->addAction(new PutCalculatorAnswerInSearchBar(*m_result));
  section->addAction(new OpenCalculatorHistoryAction());

  return panel;
}

void RootColorSection::setResult(std::optional<ColorResult> result) { m_result = std::move(result); }

QString RootColorSection::itemId(int) const {
  return m_result ? QStringLiteral("color:") + m_result->input : QString();
}

QString RootColorSection::itemTitle(int) const { return m_result ? m_result->input : QString(); }

std::optional<ImageURL> RootColorSection::itemIcon(int) const {
  return ImageURL::builtin(BuiltinIcon::Swatch);
}

QVariant RootColorSection::customData(int, int role) const {
  if (role == IsColor) return true;
  if (!m_result) return {};
  switch (role) {
  case ColorValue: {
    const auto &c = m_result->parsed.color;
    return QColor::fromRgbF(std::clamp(c.r, 0.0, 1.0), std::clamp(c.g, 0.0, 1.0), std::clamp(c.b, 0.0, 1.0),
                            std::clamp(c.alpha, 0.0, 1.0))
        .name(QColor::HexArgb);
  }
  case ColorNotation:
    return QString::fromUtf8(color::notationName(m_result->parsed.notation));
  default:
    return {};
  }
}

QHash<int, QByteArray> RootColorSection::customRoleNames() const { return root_search::customRoleNames(); }
QHash<int, QVariant> RootColorSection::customRoleDefaults() const {
  return root_search::customRoleDefaults();
}

std::unique_ptr<ActionPanelState> RootColorSection::actionPanel(int) const {
  if (!m_result) return nullptr;
  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();
  auto *copy = new CopyColorAsAction(m_result->parsed.color);
  copy->setPrimary(true);
  section->addAction(copy);
  return panel;
}

QString RootUpdateSection::itemId(int) const {
  return m_update ? QStringLiteral("update:") + m_update->tag : QString();
}

QString RootUpdateSection::itemTitle(int) const {
  return m_update ? tr("Vicinae %1 is available").arg(m_update->tag) : QString();
}

QString RootUpdateSection::itemSubtitle(int) const {
  if (!m_update) return {};
  return tr("You are running %1").arg(m_updates->currentVersionTag());
}

std::optional<ImageURL> RootUpdateSection::itemIcon(int) const {
  return ImageURL{BuiltinIcon::Download}.setBackgroundTint(SemanticColor::Blue);
}

QVariant RootUpdateSection::customData(int, int role) const {
  if (role == AccessoryText) return tr("Update");
  return {};
}

QHash<int, QByteArray> RootUpdateSection::customRoleNames() const { return root_search::customRoleNames(); }
QHash<int, QVariant> RootUpdateSection::customRoleDefaults() const {
  return root_search::customRoleDefaults();
}

std::unique_ptr<ActionPanelState> RootUpdateSection::actionPanel(int) const {
  if (!m_update) return nullptr;

  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();

  auto *install = new InstallUpdateAction();
  install->setPrimary(true);
  section->addAction(install);
  section->addAction(new OpenInBrowserAction(QUrl(m_update->releaseUrl), tr("View Release Notes")));

  auto *skip = new SkipUpdateVersionAction();
  skip->setShortcut(Keybind::RemoveAction);
  section->addAction(skip);

  return panel;
}

QString RootNewsSection::itemId(int i) const {
  if (std::cmp_greater_equal(i, m_items.size())) return {};
  return QStringLiteral("news:") + QString::fromStdString(m_items[i]->id);
}

QString RootNewsSection::itemTitle(int i) const {
  if (std::cmp_greater_equal(i, m_items.size())) return {};
  return m_items[i]->title;
}

QString RootNewsSection::itemSubtitle(int i) const {
  if (std::cmp_greater_equal(i, m_items.size())) return {};
  return m_items[i]->subtitle;
}

std::optional<ImageURL> RootNewsSection::itemIcon(int i) const {
  if (std::cmp_greater_equal(i, m_items.size())) return {};
  return m_items[i]->icon;
}

QVariant RootNewsSection::customData(int, int role) const { return {}; }

QHash<int, QByteArray> RootNewsSection::customRoleNames() const { return root_search::customRoleNames(); }
QHash<int, QVariant> RootNewsSection::customRoleDefaults() const { return root_search::customRoleDefaults(); }

std::unique_ptr<ActionPanelState> RootNewsSection::actionPanel(int i) const {
  if (std::cmp_greater_equal(i, m_items.size())) return nullptr;
  const auto *news = m_items[i];
  if (!news->actionFactory) return nullptr;
  auto panel = news->actionFactory(scope().appContext());
  auto *dismissAction = new DismissNewsAction(news->id);
  dismissAction->setShortcut(Keybind::RemoveAction);
  panel->createSection()->addAction(dismissAction);
  return panel;
}

namespace {

class OpenCalendarEventAction : public AbstractAction {
  Q_DECLARE_TR_FUNCTIONS(OpenCalendarEventAction)

public:
  explicit OpenCalendarEventAction(CalendarEvent event) : m_event(std::move(event)) { setAutoClose(); }

  QString title() const override { return tr("Open in Calendar"); }
  std::optional<ImageURL> icon() const override { return BuiltinIcon::Calendar; }

  void execute(ApplicationContext *ctx) override {
    if (auto *calendar = ctx->services->calendarService()) { calendar->openInCalendarApp(m_event); }
  }

private:
  CalendarEvent m_event;
};

class RefreshCalendarAction : public AbstractAction {
  Q_DECLARE_TR_FUNCTIONS(RefreshCalendarAction)

public:
  RefreshCalendarAction() = default;

  QString title() const override { return tr("Refresh Calendar"); }
  std::optional<ImageURL> icon() const override { return BuiltinIcon::ArrowClockwise; }

  void execute(ApplicationContext *ctx) override {
    if (auto *calendar = ctx->services->calendarService()) { calendar->refresh(); }
  }
};

} // namespace

QString RootCalendarSection::itemId(int i) const {
  if (std::cmp_greater_equal(i, m_events.size())) return {};
  return QStringLiteral("calendar:") + m_events[i].id + QStringLiteral(":") +
         QString::number(m_events[i].startTime.toSecsSinceEpoch());
}

QString RootCalendarSection::itemTitle(int i) const {
  if (std::cmp_greater_equal(i, m_events.size())) return {};
  return m_events[i].title;
}

QString RootCalendarSection::itemSubtitle(int i) const {
  if (std::cmp_greater_equal(i, m_events.size())) return {};
  const auto &ev = m_events[i];
  const auto timeRange = CalendarService::formatTimeRange(ev);
  if (ev.calendarName.isEmpty()) return timeRange;
  return QStringLiteral("%1 · %2").arg(timeRange, ev.calendarName);
}

std::optional<ImageURL> RootCalendarSection::itemIcon(int i) const {
  if (std::cmp_greater_equal(i, m_events.size())) return {};
  auto icon = ImageURL{BuiltinIcon::Calendar};
  if (!m_events[i].calendarColor.isEmpty()) {
    icon.setFill(QColor(m_events[i].calendarColor));
  } else {
    icon.setFill(SemanticColor::Blue);
  }
  return icon;
}

QVariant RootCalendarSection::customData(int i, int role) const {
  if (std::cmp_greater_equal(i, m_events.size())) return {};
  const auto &ev = m_events[i];
  if (role == AccessoryText) { return CalendarService::formatRelativeTime(ev); }
  if (role == AccessoryColor) {
    const auto now = QDateTime::currentDateTime();
    if (!ev.isAllDay) {
      const qint64 secs = now.secsTo(ev.startTime);
      if (secs <= 0 && now < ev.endTime) return root_search::resolveAccessoryColor(SemanticColor::Green);
      if (secs > 0 && secs <= 15 * 60) return root_search::resolveAccessoryColor(SemanticColor::Orange);
    }
    return {};
  }
  return {};
}

QHash<int, QByteArray> RootCalendarSection::customRoleNames() const { return root_search::customRoleNames(); }

QHash<int, QVariant> RootCalendarSection::customRoleDefaults() const {
  return root_search::customRoleDefaults();
}

std::unique_ptr<ActionPanelState> RootCalendarSection::actionPanel(int i) const {
  if (std::cmp_greater_equal(i, m_events.size())) return nullptr;
  const auto &ev = m_events[i];

  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();

  if (!ev.meetingUrl.isEmpty()) {
    auto *join = new OpenInBrowserAction(QUrl(ev.meetingUrl), tr("Join Meeting"));
    join->setPrimary(true);
    section->addAction(join);
    section->addAction(new OpenCalendarEventAction(ev));
    auto *copyLink = new CopyToClipboardAction(Clipboard::Text{ev.meetingUrl}, tr("Copy Meeting Link"));
    copyLink->setShortcut(Keybind::CopyAction);
    section->addAction(copyLink);
  } else {
    auto *openCal = new OpenCalendarEventAction(ev);
    openCal->setPrimary(true);
    section->addAction(openCal);
  }

  auto *refresh = new RefreshCalendarAction();
  refresh->setShortcut(Keybind::RefreshAction);
  section->addAction(refresh);

  return panel;
}

QString RootFavoritesSection::itemId(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return QString::fromStdString(m_items[i]->uniqueId());
}

QString RootFavoritesSection::itemTitle(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return m_items[i]->title();
}

QString RootFavoritesSection::itemSubtitle(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return m_items[i]->subtitle();
}

std::optional<ImageURL> RootFavoritesSection::itemIcon(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return m_items[i]->iconUrl();
}

QVariant RootFavoritesSection::customData(int i, int role) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  switch (role) {
  case Alias: {
    auto meta = m_manager->itemMetadata(m_items[i]->uniqueId());
    return QString::fromStdString(meta.alias.value_or(""));
  }
  case AccessoryText:
  case AccessoryColor:
    return rootItemAccessoryData(m_items[i].get(), role);
  default:
    return {};
  }
}

Keyboard::Shortcut RootFavoritesSection::itemShortcut(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return shortcutFor(m_manager->itemMetadata(m_items[i]->uniqueId()));
}

QHash<int, QByteArray> RootFavoritesSection::customRoleNames() const {
  return root_search::customRoleNames();
}
QHash<int, QVariant> RootFavoritesSection::customRoleDefaults() const {
  return root_search::customRoleDefaults();
}

std::unique_ptr<ActionPanelState> RootFavoritesSection::actionPanel(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return nullptr;
  return m_items[i]->newActionPanel(scope().appContext(), m_manager->itemMetadata(m_items[i]->uniqueId()));
}

const RootItem *RootFavoritesSection::rootItem(int i) const {
  if (std::cmp_greater_equal(i, m_items.size())) return nullptr;
  return m_items[i].get();
}

QString RootResultsSection::sectionName() const {
  if (m_queryEmpty) return tr("Suggestions");
  return tr("Results (%1)").arg(m_items.size());
}

QString RootResultsSection::itemId(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i].item) return {};
  return QString::fromStdString(m_items[i].item->uniqueId());
}

QString RootResultsSection::itemTitle(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i].item) return {};
  return m_items[i].item->title();
}

QString RootResultsSection::itemSubtitle(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i].item) return {};
  return m_items[i].item->subtitle();
}

std::optional<ImageURL> RootResultsSection::itemIcon(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i].item) return {};
  return m_items[i].item->iconUrl();
}

QVariant RootResultsSection::customData(int i, int role) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i].item) return {};
  switch (role) {
  case Alias:
    return QString::fromStdString(m_items[i].meta.alias.value_or(""));
  case AccessoryText:
  case AccessoryColor:
    return rootItemAccessoryData(m_items[i].item.get(), role);
  default:
    return {};
  }
}

Keyboard::Shortcut RootResultsSection::itemShortcut(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i].item) return {};
  return shortcutFor(m_items[i].meta);
}

QHash<int, QByteArray> RootResultsSection::customRoleNames() const { return root_search::customRoleNames(); }
QHash<int, QVariant> RootResultsSection::customRoleDefaults() const {
  return root_search::customRoleDefaults();
}

std::unique_ptr<ActionPanelState> RootResultsSection::actionPanel(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i].item) return nullptr;
  return m_items[i].item->newActionPanel(scope().appContext(), m_items[i].meta);
}

const RootItem *RootResultsSection::rootItem(int i) const {
  if (std::cmp_greater_equal(i, m_items.size())) return nullptr;
  return m_items[i].item.get();
}

QString RootFilesSection::itemId(int i) const {
  if (std::cmp_greater_equal(i, m_files.size())) return {};
  return QString::fromStdString(m_files[i].path.string());
}

QString RootFilesSection::itemTitle(int i) const {
  if (std::cmp_greater_equal(i, m_files.size())) return {};
  return QString::fromStdString(m_files[i].path.filename().string());
}

QString RootFilesSection::itemSubtitle(int i) const {
  if (std::cmp_greater_equal(i, m_files.size())) return {};
  return QString::fromStdString(compressPath(m_files[i].path.parent_path()).string());
}

std::optional<ImageURL> RootFilesSection::itemIcon(int i) const {
  if (std::cmp_greater_equal(i, m_files.size())) return {};
  return ImageURL::fileIcon(m_files[i].path);
}

QVariant RootFilesSection::customData(int, int role) const {
  if (role == IsFile) return true;
  return {};
}

QHash<int, QByteArray> RootFilesSection::customRoleNames() const { return root_search::customRoleNames(); }
QHash<int, QVariant> RootFilesSection::customRoleDefaults() const {
  return root_search::customRoleDefaults();
}

std::unique_ptr<QMimeData> RootFilesSection::dragMimeData(int i) const {
  if (!isDraggable(i)) return {};

  auto data = std::make_unique<QMimeData>();
  auto path = QString::fromStdString(m_files[i].path.string());
  data->setUrls({QUrl::fromLocalFile(path)});
  data->setText(path);
  return data;
}

std::unique_ptr<ActionPanelState> RootFilesSection::actionPanel(int i) const {
  if (std::cmp_greater_equal(i, m_files.size())) return nullptr;
  return FileActions::actionPanel(m_files[i].path, scope().appContext());
}

QString RootFallbackSection::sectionName() const {
  constexpr std::size_t MAX_QUERY_LEN = 30;
  auto truncated = m_query.length() > MAX_QUERY_LEN ? m_query.substr(0, MAX_QUERY_LEN) + "..." : m_query;
  return QCoreApplication::translate("RootFallbackSection", "Use \"%1\" with...")
      .arg(QString::fromStdString(truncated));
}

QString RootFallbackSection::itemId(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return QString::fromStdString(m_items[i]->uniqueId());
}

QString RootFallbackSection::itemTitle(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return m_items[i]->title();
}

QString RootFallbackSection::itemSubtitle(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return m_items[i]->subtitle();
}

std::optional<ImageURL> RootFallbackSection::itemIcon(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  return m_items[i]->iconUrl();
}

QVariant RootFallbackSection::customData(int i, int role) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return {};
  switch (role) {
  case AccessoryText:
  case AccessoryColor:
    return rootItemAccessoryData(m_items[i].get(), role);
  default:
    return {};
  }
}

QHash<int, QByteArray> RootFallbackSection::customRoleNames() const { return root_search::customRoleNames(); }
QHash<int, QVariant> RootFallbackSection::customRoleDefaults() const {
  return root_search::customRoleDefaults();
}

std::unique_ptr<ActionPanelState> RootFallbackSection::actionPanel(int i) const {
  if (std::cmp_greater_equal(i, m_items.size()) || !m_items[i]) return nullptr;
  return m_items[i]->fallbackActionPanel(scope().appContext(),
                                         m_manager->itemMetadata(m_items[i]->uniqueId()));
}

const RootItem *RootFallbackSection::rootItem(int i) const {
  if (std::cmp_greater_equal(i, m_items.size())) return nullptr;
  return m_items[i].get();
}
