#include "builtins/root/root-view-host.hpp"
#include "ui/views/view-utils.hpp"
#include "lib/figura/src/utils.hpp"
#include "builtins/root/root-search-model.hpp"
#include "ui/views/section-source.hpp"
#include "service-registry.hpp"
#include "services/keybinding/keybinding-service.hpp"
#include "ui/views/view-scope.hpp"
#include "widgets/widget-controller.hpp"
#include <algorithm>
#include <qevent.h>

void RootViewHost::initialize() {
  using namespace std::chrono_literals;
  auto cfgService = context()->services->config();

  BaseView::initialize();
  m_model = new RootSearchModel(ViewScope(context(), this), this);
  scheduleNextClockTick();

  connect(cfgService, &config::Manager::configChanged, this,
          [this](const auto &next, const auto &prev) { scheduleNextClockTick(); });

  connect(m_clockTimer, &QTimer::timeout, this, &RootViewHost::scheduleNextClockTick);
  connect(m_model, &SectionListModel::itemSelected, this, [this](SectionSource *source, int itemIdx) {
    if (auto panel = source->actionPanel(itemIdx))
      setActions(std::move(panel));
    else
      clearActions();
  });
  connect(m_model, &SectionListModel::selectionCleared, this, [this]() { clearActions(); });

  const auto *widgets = context()->widgets.get();
  connect(widgets, &WidgetController::selectionChanged, this, &RootViewHost::syncWidgetActions);
  connect(widgets, &WidgetController::cardChanged, this, [this](int index) {
    if (index == context()->widgets->selectedIndex()) syncWidgetActions();
  });
  connect(widgets, &WidgetController::rowChanged, this, [this] {
    if (context()->widgets->selectedIndex() >= 0) syncWidgetActions();
  });

  m_model->setFilter({});
}

void RootViewHost::scheduleNextClockTick() {
  auto &config = context()->services->config()->value();
  auto &cc = config.launcherWindow.clock;
  ViewScope scope(context(), this);

  if (!cc.enabled) {
    scope.setNavigationTitle("");
    m_clockTimer->stop();
    return;
  }

  {
    QLocale locale;
    QString timeStr;

    if (cc.format) {
      timeStr = locale.toString(QDateTime::currentDateTime(), QString::fromStdString(*cc.format));
    } else {
      timeStr = locale.toString(QTime::currentTime(), QLocale::ShortFormat);
    }

    scope.setNavigationTitle(timeStr);
  }

  auto delta = cc.interval - (QDateTime::currentSecsSinceEpoch() % cc.interval);

  m_clockTimer->setInterval(std::chrono::seconds(delta));
  m_clockTimer->setSingleShot(true);
  m_clockTimer->start();
}

QUrl RootViewHost::qmlComponentUrl() const { return qml::componentUrl(u"RootSearchList"); }

void RootViewHost::beforeActionExecuted(const AbstractAction *action) {
  auto manager = context()->services->rootItemManager();
  auto text = context()->navigation->searchText(this);

  manager->searchHistory().add(text.toStdString());

  if (auto item = m_model->selectedRootItem()) { manager->registerVisit(item->uniqueId()); }
}

bool RootViewHost::tryAliasFastTrack() {
  const auto manager = context()->services->rootItemManager();
  const auto item = m_model->selectedRootItem();
  auto &nav = context()->navigation;

  if (!item) return false;

  const auto query = context()->navigation->searchText(this).toStdString();
  const auto meta = manager->itemMetadata(item->uniqueId());

  if (!meta.alias || meta.alias != toLower(query)) return false;

  // if the command has a completer, we focus the first input instead of activating
  if (nav->hasCompleter()) {
    // FIXME: we need to make sure we are not eating space if we are in the completer,
    // since completer input is routed through the same path as launcher input.
    // We should probably architecture this in a better way
    const auto isEmpty =
        std::ranges::all_of(nav->completionValues(), [](auto &&pair) { return pair.second.isEmpty(); });
    if (isEmpty) {
      nav->requestCompleterFocus();
      return true;
    }
    return false;
  }

  // no-view command cannot use fast track
  if (item->supportsAliasSpaceShortcut()) {
    m_model->activateSelected();
    return true;
  }

  return false;
}

bool RootViewHost::inputFilter(QKeyEvent *event) {
  if (ViewHostBase::inputFilter(event)) return true;

  auto manager = context()->services->rootItemManager();
  auto &nav = context()->navigation;
  auto &cfg = context()->services->config()->value();

  if (!(event->modifiers() & ~Qt::ShiftModifier) && event->key() == Qt::Key_Space) {
    return tryAliasFastTrack();
  }

  const bool atFirstItem = m_model->selectedIndex() == m_model->nextSelectableIndex(-1, 1);
  const bool isUp = event->key() == Qt::Key_Up || KeyBindingService::isUpKey(event, cfg.keybinding);

  const bool plainUp = (event->key() == Qt::Key_Up && event->modifiers() == Qt::NoModifier) ||
                       KeyBindingService::isUpKey(event, cfg.keybinding);

  // ↑ from the first result selects a widget card, when the row is shown
  if (plainUp && atFirstItem && context()->widgets->isShown() && context()->widgets->selectedIndex() < 0) {
    context()->widgets->selectLastOrFirst();
    return true;
  }

  // wrapped navigation is incompatible with overriding key up, so we disable history in that case
  const bool activatableHistory =
      !cfg.wrapNavigation && m_model->selectedIndex() == m_model->nextSelectableIndex(-1, 1);
  const bool shouldCycleHistory =
      (event->key() == Qt::Key_Up || KeyBindingService::isUpKey(event, cfg.keybinding)) && activatableHistory;

  if (shouldCycleHistory) {
    if (!m_historyOffset) {
      m_historyOffset = 0;
    } else {
      *m_historyOffset += 1;
    }

    auto entry = manager->searchHistory().at(*m_historyOffset);

    // skip entry if it's already our search text, we don't care
    while (entry && QString::fromStdString(entry->q) == nav->searchText()) {
      *m_historyOffset += 1;
      entry = manager->searchHistory().at(*m_historyOffset);
    }

    if (entry) {
      m_textChangedByHistory = true;
      nav->setSearchText(QString::fromStdString(entry->q));
      m_textChangedByHistory = false;
    }

    return true;
  }

  return false;
}

QVariantMap RootViewHost::qmlProperties() {
  return {{QStringLiteral("cmdModel"), QVariant::fromValue(static_cast<QObject *>(m_model))}};
}

// the selected card owns the action panel: refreshes of the results leave it alone
void RootViewHost::setActions(std::unique_ptr<ActionPanelState> actions) {
  if (context()->widgets->selectedIndex() >= 0) return;
  ViewHostBase::setActions(std::move(actions));
}

void RootViewHost::clearActions() {
  if (context()->widgets->selectedIndex() >= 0) return;
  ViewHostBase::clearActions();
}

void RootViewHost::syncWidgetActions() {
  auto &widgets = *context()->widgets;
  if (const auto selected = widgets.selectedIndex(); selected >= 0) {
    ViewHostBase::setActions(widgets.actionPanel(selected));
  } else if (m_model) {
    m_model->refreshActionPanel();
  }
}

void RootViewHost::textChanged(const QString &text) {
  if (!text.isEmpty()) context()->widgets->clearSelection();
  if (!m_textChangedByHistory) { m_historyOffset.reset(); }
  if (m_model) m_model->setFilter(text);
}

void RootViewHost::onReactivated() {
  if (m_model) m_model->refreshActionPanel();
}

void RootViewHost::beforePop() {
  if (m_model) m_model->beforePop();
}

SectionListModel *RootViewHost::listModel() const { return m_model; }
