#include "builtins/vicinae/vicinae-store-detail.hpp"
#include "actions/extension-actions.hpp"
#include "ui/views/standard-views.hpp"
#include "navigation-controller.hpp"
#include "vicinae.hpp"
#include "ui/views/view-utils.hpp"
#include "service-registry.hpp"
#include "services/app-service/app-service.hpp"
#include "services/extension-registry/extension-registry.hpp"
#include "services/toast/toast-service.hpp"
#include "utils/utils.hpp"
#include <QFutureWatcher>

VicinaeStoreDetail::VicinaeStoreDetail(QmlViewHost *view, const QString &authorHandle,
                                       const QString &extensionName)
    : StoreDetail(view), m_authorHandle(authorHandle), m_extensionName(extensionName) {
  setNavigationTitle(tr("Extension Store"));
}

void VicinaeStoreDetail::load() {
  auto store = ServiceRegistry::instance()->vicinaeStore();
  auto *watcher = new QFutureWatcher<VicinaeStore::ListResult>(this);
  watcher->setFuture(store->fetchAll());

  connect(watcher, &QFutureWatcher<VicinaeStore::ListResult>::finished, this, [this, watcher]() {
    watcher->deleteLater();
    auto result = watcher->result();
    if (!result) {
      view()->context()->navigation->replaceView(
          views::empty(tr("Failed to load extension"), tr("Could not fetch extension data from the store."),
                       ImageURL(BuiltinIcon::Exclamationmark).setFill(SemanticColor::Red)));
      return;
    }

    auto it = std::ranges::find_if(result->extensions, [&](const auto &ext) {
      return ext.author.handle == m_authorHandle && ext.name == m_extensionName;
    });
    if (it == result->extensions.end()) {
      auto id = QString("%1/%2").arg(m_authorHandle, m_extensionName);
      view()->context()->navigation->replaceView(views::empty(
          tr("Extension not found"), tr("The extension \"%1\" could not be found in the store.").arg(id),
          ImageURL(BuiltinIcon::MagnifyingGlass).setFill(SemanticColor::Red)));
      return;
    }

    hydrate(*it);
  });
}

void VicinaeStoreDetail::hydrate(const VicinaeStore::Extension &extension) {
  m_ext = extension;
  m_isReady = true;

  auto registry = ServiceRegistry::instance()->extensionRegistry();
  m_isInstalled = registry->isInstalled(m_ext.id);

  auto icon = ImageURL::builtin(BuiltinIcon::Cart);
  icon.setBackgroundTint(Omnicast::ACCENT_COLOR);
  setNavigationIcon(icon);
  setNavigationTitle(tr("Extension Store - %1").arg(m_ext.title));
  createActions();
  emit extensionChanged();

  connect(registry, &ExtensionRegistry::extensionAdded, this, [this](const QString &id) {
    if (id != m_ext.id) return;
    m_isInstalled = true;
    emit extensionChanged();
    createActions();
  });

  connect(registry, &ExtensionRegistry::extensionUninstalled, this, [this](const QString &id) {
    if (id != m_ext.id) return;
    m_isInstalled = false;
    emit extensionChanged();
    createActions();
  });
}

QString VicinaeStoreDetail::title() const { return m_ext.title; }
QString VicinaeStoreDetail::description() const { return m_ext.description; }

QString VicinaeStoreDetail::iconSource() const { return qml::imageSourceFor(m_ext.themedIcon()); }

QString VicinaeStoreDetail::authorName() const { return m_ext.author.name; }

QString VicinaeStoreDetail::authorAvatar() const {
  if (m_ext.author.avatarUrl.isEmpty()) return qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::Person));
  return qml::imageSourceFor(ImageURL::http(QUrl(m_ext.author.avatarUrl)).circle());
}

QString VicinaeStoreDetail::downloadCount() const { return formatCount(m_ext.downloadCount); }

QStringList VicinaeStoreDetail::platforms() const {
  return QStringList(m_ext.platforms.begin(), m_ext.platforms.end());
}

bool VicinaeStoreDetail::isReady() const { return m_isReady; }
bool VicinaeStoreDetail::isInstalled() const { return m_isInstalled; }
bool VicinaeStoreDetail::hasScreenshots() const { return false; }
QStringList VicinaeStoreDetail::screenshots() const { return {}; }

QVariantList VicinaeStoreDetail::commands() const {
  QVariantList list;
  for (const auto &cmd : m_ext.commands) {
    auto iconStr = qml::imageSourceFor(cmd.themedIcon().value_or(m_ext.themedIcon()));
    list.append(QVariantMap{
        {QStringLiteral("title"), cmd.title},
        {QStringLiteral("description"), cmd.description},
        {QStringLiteral("iconSource"), iconStr},
    });
  }
  return list;
}

QString VicinaeStoreDetail::readmeUrl() const { return m_ext.readmeUrl; }
QString VicinaeStoreDetail::sourceUrl() const { return m_ext.sourceUrl; }

QString VicinaeStoreDetail::lastUpdate() const { return getRelativeTimeString(m_ext.updatedAt); }

QVariantList VicinaeStoreDetail::contributors() const { return {}; }

QStringList VicinaeStoreDetail::categories() const {
  QStringList list;
  for (const auto &cat : m_ext.categories)
    list.append(cat.name);
  return list;
}

void VicinaeStoreDetail::openUrl(const QString &url) {
  ServiceRegistry::instance()->appDb()->openTarget(url);
}

void VicinaeStoreDetail::createActions() {
  auto panel = std::make_unique<ListActionPanelState>();
  auto main = panel->createSection();

  if (!m_isInstalled) {
    main->addAction(new InstallExtensionAction(QString("store.vicinae.%1").arg(m_ext.name),
                                               m_ext.themedIcon(),
                                               [url = m_ext.downloadUrl](const ApplicationContext *ctx) {
                                                 return ctx->services->vicinaeStore()->downloadExtension(url);
                                               }));
  } else {
    main->addAction(new UninstallExtensionAction(m_ext.id));
  }

  auto reportIssue = new StaticAction(
      tr("Report issue"), ImageURL::builtin(BuiltinIcon::Bug), [](const ApplicationContext *ctx) {
        ctx->services->appDb()->openTarget(Omnicast::GH_EXTENSIONS_CREATE_ISSUE);
      });
  main->addAction(reportIssue);

  view()->setActions(std::move(panel));
}
