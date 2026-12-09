#include "builtins/system/uninstall-app-view-host.hpp"
#include "actions/clipboard-actions.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/app-runtime/app-runtime.hpp"
#include "services/app-service/app-data.hpp"
#include "services/app-service/app-service.hpp"
#include "services/toast/toast-service.hpp"
#include "services/trash/abstract-trash.hpp"
#include "ui/action-panel/action.hpp"
#include "utils/utils.hpp"
#include <QDir>
#include <QPromise>
#include <QTimer>
#include <QtConcurrent/QtConcurrent>
#include <algorithm>
#include <chrono>

namespace fs = std::filesystem;

namespace {

QString displayPath(const fs::path &path) {
  auto const home = QDir::homePath();
  auto const str = QString::fromStdString(path.string());
  if (str.startsWith(home + QDir::separator())) return QStringLiteral("~") + str.mid(home.size());
  return str;
}

void finishUninstall(ServiceRegistry *services, NavigationController *navigation,
                     const std::shared_ptr<AbstractApplication> &app, std::vector<fs::path> data) {
  if (!services->appDb()->uninstall(*app)) {
    services->toastService()->failure(
        QCoreApplication::translate("UninstallAppViewHost", "Failed to uninstall %1")
            .arg(app->displayName()));
    return;
  }

  auto *trash = services->trash();
  auto *watcher = new QFutureWatcher<int>(services->appDb());

  QObject::connect(watcher, &QFutureWatcher<int>::finished, watcher, [=]() {
    int const failed = watcher->result();
    watcher->deleteLater();
    navigation->popToRoot();

    if (failed > 0) {
      services->toastService()->failure(
          QCoreApplication::translate("UninstallAppViewHost", "Uninstalled %1").arg(app->displayName()),
          QCoreApplication::translate("UninstallAppViewHost", "%n item(s) could not be moved to the trash",
                                      nullptr, failed));
      return;
    }

    navigation->showHud(
        QCoreApplication::translate("UninstallAppViewHost", "Uninstalled %1").arg(app->displayName()));
  });

  watcher->setFuture(QtConcurrent::run([trash, data = std::move(data)]() {
    return static_cast<int>(
        std::ranges::count_if(data, [&](const fs::path &path) { return !trash->moveToTrash(path); }));
  }));
}

void quitThenUninstall(ServiceRegistry *services, NavigationController *navigation,
                       const std::shared_ptr<AbstractApplication> &app, std::vector<fs::path> data) {
  auto *runtime = services->appRuntime();

  if (!runtime->quit(*app)) {
    services->toastService()->failure(
        QCoreApplication::translate("UninstallAppViewHost", "Failed to quit %1").arg(app->displayName()));
    return;
  }

  auto *guard = new QObject(runtime);

  QObject::connect(runtime, &AppRuntime::runningAppsChanged, guard, [=]() {
    if (runtime->isRunning(*app)) return;
    guard->deleteLater();
    finishUninstall(services, navigation, app, data);
  });

  QTimer::singleShot(std::chrono::seconds(15), guard, [=]() {
    guard->deleteLater();
    services->toastService()->failure(
        QCoreApplication::translate("UninstallAppViewHost", "%1 did not quit, uninstall cancelled")
            .arg(app->displayName()));
  });
}

} // namespace

QString UninstallItemsSection::sectionName() const {
  auto const selected = std::ranges::count_if(m_items, &UninstallItem::selected);
  std::uint64_t total = 0;

  for (const auto &item : m_items) {
    if (item.selected && item.size) total += *item.size;
  }

  return tr("%1 of %2 selected · %3")
      .arg(selected)
      .arg(m_items.size())
      .arg(formatSize(static_cast<std::size_t>(total)));
}

void UninstallItemsSection::setSize(std::size_t index, std::uint64_t size) {
  if (index >= m_items.size()) return;
  m_items[index].size = size;
  notifyChanged();
}

void UninstallItemsSection::toggle(const fs::path &path) {
  auto it = std::ranges::find(m_items, path, &UninstallItem::path);
  if (it == m_items.end() || it->isApp) return;
  it->selected = !it->selected;
  notifyChanged();
}

std::vector<fs::path> UninstallItemsSection::selectedData() const {
  std::vector<fs::path> paths;
  paths.reserve(m_items.size());

  for (const auto &item : m_items) {
    if (item.selected && !item.isApp) paths.emplace_back(item.path);
  }

  return paths;
}

QString UninstallItemsSection::displayId(const UninstallItem &item) const {
  return QString::fromStdString(item.path.string());
}

QString UninstallItemsSection::displayTitle(const UninstallItem &item) const {
  return QString::fromStdString(item.path.filename().string());
}

QString UninstallItemsSection::displaySubtitle(const UninstallItem &item) const {
  return displayPath(item.path.parent_path());
}

std::optional<ImageURL> UninstallItemsSection::displayIcon(const UninstallItem &item) const {
  return ImageURL::builtin(item.selected ? BuiltinIcon::CheckCircle : BuiltinIcon::Circle);
}

AccessoryList UninstallItemsSection::displayAccessories(const UninstallItem &item) const {
  if (!item.size) return {};
  return {ListAccessory{.text = formatSize(static_cast<std::size_t>(*item.size))}};
}

std::unique_ptr<ActionPanelState> UninstallItemsSection::buildActionPanel(const UninstallItem &item) const {
  auto *host = &m_host;
  auto const path = item.path;
  auto panel = std::make_unique<ListActionPanelState>();
  auto *main = panel->createSection();

  auto *uninstall = new StaticAction(tr("Uninstall Application"), ImageURL::builtin(BuiltinIcon::Trash),
                                     [host]() { host->uninstall(); });
  uninstall->setStyle(AbstractAction::Style::Danger);
  main->addAction(uninstall);

  if (!item.isApp) {
    main->addAction(
        new StaticAction(item.selected ? tr("Unselect") : tr("Select"),
                         ImageURL::builtin(item.selected ? BuiltinIcon::Circle : BuiltinIcon::CheckCircle),
                         [host, path]() { host->toggle(path); }));
  }

  auto *file = panel->createSection();
  auto *copy =
      new CopyToClipboardAction(Clipboard::Text{QString::fromStdString(path.string())}, tr("Copy Path"));
  copy->setShortcut(Keybind::CopyPathAction);
  file->addAction(copy);

#ifdef Q_OS_MACOS
  auto const revealTitle = tr("Show in Finder");
#else
  auto const revealTitle = tr("Show in File Browser");
#endif
  file->addAction(
      new StaticAction(revealTitle, ImageURL::builtin(BuiltinIcon::Folder), [path](ApplicationContext *ctx) {
        if (!ctx->services->appDb()->showInFileBrowser(path, true)) {
          ctx->services->toastService()->failure(tr("Could not show file in file browser"));
        }
      }));

  return panel;
}

UninstallAppViewHost::UninstallAppViewHost(std::shared_ptr<AbstractApplication> app)
    : m_app(std::move(app)) {}

UninstallAppViewHost::~UninstallAppViewHost() {
  m_discovery.cancel();
  m_sizes.cancel();
}

void UninstallAppViewHost::initialize() {
  BaseView::initialize();
  initModel();

  model()->addSource(&m_section);
  setSearchPlaceholderText(tr("Filter files and folders..."));

  connect(&m_discovery, &QFutureWatcherBase::finished, this, [this]() {
    if (m_discovery.isCanceled()) return;
    setData(m_discovery.result());
  });

  connect(&m_sizes, &QFutureWatcherBase::resultReadyAt, this, [this](int index) {
    auto const [item, size] = m_sizes.resultAt(index);
    m_section.setSize(item, size);
  });
}

void UninstallAppViewHost::loadInitialData() {
  setLoading(true);

  auto *appDb = context()->services->appDb();
  m_discovery.setFuture(QtConcurrent::run([appDb, app = m_app]() { return appDb->appData(*app); }));
}

QString UninstallAppViewHost::initialNavigationTitle() const {
  return tr("Uninstall %1").arg(m_app->displayName());
}

ImageURL UninstallAppViewHost::initialNavigationIcon() const { return m_app->iconUrl(); }

void UninstallAppViewHost::setData(std::vector<fs::path> data) {
  std::ranges::sort(data);

  std::vector<UninstallItem> items;
  items.reserve(data.size() + 1);
  items.emplace_back(UninstallItem{.path = m_app->path(), .isApp = true});

  for (auto &path : data) {
    items.emplace_back(UninstallItem{.path = std::move(path)});
  }

  std::vector<fs::path> paths;
  paths.reserve(items.size());
  for (const auto &item : items) {
    paths.emplace_back(item.path);
  }

  m_section.setItems(std::move(items));
  setLoading(false);

  m_sizes.setFuture(
      QtConcurrent::run([paths = std::move(paths)](QPromise<std::pair<std::size_t, std::uint64_t>> &promise) {
        for (std::size_t i = 0; i < paths.size() && !promise.isCanceled(); ++i) {
          promise.addResult(std::pair{i, app_data::diskUsage(paths[i])});
        }
      }));
}

void UninstallAppViewHost::toggle(const fs::path &path) {
  m_section.toggle(path);
  model()->refreshActionPanel();
}

void UninstallAppViewHost::uninstall() {
  auto *ctx = context();
  auto *services = ctx->services;
  auto *navigation = ctx->navigation.get();
  auto app = m_app;
  auto data = m_section.selectedData();
  int const count = static_cast<int>(data.size()) + 1;
  bool const running = services->appRuntime()->isRunning(*app);

  QString const message =
      running
          ? tr("%1 is running. It will be quit, then %n item(s) will be moved to the trash.", nullptr, count)
                .arg(app->displayName())
          : tr("%n item(s) will be moved to the trash.", nullptr, count);

  navigation->confirmAlert(tr("Uninstall %1?").arg(app->displayName()), message,
                           [services, navigation, app, data = std::move(data)]() {
                             if (services->appRuntime()->isRunning(*app)) {
                               quitThenUninstall(services, navigation, app, data);
                             } else {
                               finishUninstall(services, navigation, app, data);
                             }
                           });
}
