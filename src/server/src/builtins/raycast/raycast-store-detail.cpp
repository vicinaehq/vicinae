#include "builtins/raycast/raycast-store-detail.hpp"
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
#include <utility>

RaycastStoreDetail::RaycastStoreDetail(QmlViewHost *view, const Raycast::Extension &extension)
    : StoreDetail(view), m_ext(extension) {
  setNavigationTitle(tr("Extension Store"));
}

RaycastStoreDetail::RaycastStoreDetail(QmlViewHost *view, const QString &authorHandle,
                                       const QString &extensionName)
    : StoreDetail(view), m_authorHandle(authorHandle), m_extensionName(extensionName) {
  setNavigationTitle(tr("Extension Store"));
}

void RaycastStoreDetail::load() {

  if (!m_extensionName.isEmpty()) {
    auto store = ServiceRegistry::instance()->raycastStore();
    auto *watcher = new QFutureWatcher<Raycast::ExtensionResult>(this);
    watcher->setFuture(store->fetchExtension(m_authorHandle, m_extensionName));

    connect(watcher, &QFutureWatcher<Raycast::ExtensionResult>::finished, this, [this, watcher]() {
      watcher->deleteLater();
      auto result = watcher->result();
      if (!result) {
        auto id = QString("%1/%2").arg(m_authorHandle, m_extensionName);
        view()->context()->navigation->replaceView(
            views::empty(tr("Failed to load extension"),
                         tr("The extension \"%1\" could not be loaded. It may not exist or the store may be "
                            "unreachable.")
                             .arg(id),
                         ImageURL(BuiltinIcon::Exclamationmark).setFill(SemanticColor::Red)));
        return;
      }

      hydrate(*result);
    });
    return;
  }

  hydrate(m_ext);
}

void RaycastStoreDetail::hydrate(const Raycast::Extension &extension) {
  m_ext = extension;
  m_isReady = true;

  auto registry = ServiceRegistry::instance()->extensionRegistry();
  m_isInstalled = registry->isInstalled(m_ext.id);

  buildAlert();

  auto icon = m_ext.themedIcon();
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

void RaycastStoreDetail::buildAlert() {
  if constexpr (!Raycast::hasCompatSheet()) return;

  const auto &compat = ServiceRegistry::instance()->raycastStore()->compatMap();
  if (auto it = compat.find(m_ext.name.toStdString()); it != compat.end()) {
    auto tier = Raycast::compatTierFromInfo(it->second);
    QString type;
    QString message;

    switch (tier) {
    case Raycast::CompatTier::Compatible:
      type = QStringLiteral("success");
      message = tr("This extension should be fully compatible.");
      break;
    case Raycast::CompatTier::Partial:
      type = QStringLiteral("warning");
      message = tr("This extension works but has a few quirks.");
      break;
    case Raycast::CompatTier::Incompatible:
      type = QStringLiteral("danger");
      message = tr("This extension is not compatible.");
      break;
    case Raycast::CompatTier::Unknown:
      type = QStringLiteral("muted");
      message = tr("No compatibility data is available for this extension.");
      break;
    }

    QStringList notes;
    if (it->second.notes) {
      notes.reserve(it->second.notes->size());
      for (const auto &note : *it->second.notes) {
        notes.append(QString::fromStdString(note));
      }
    }

    m_alert = {
        {QStringLiteral("type"), type},
        {QStringLiteral("message"), message},
        {QStringLiteral("notes"), notes},
    };
  } else {
    m_alert = {
        {QStringLiteral("type"), QStringLiteral("muted")},
        {QStringLiteral("message"),
         tr("No compatibility data is available — this extension may or may not work.")},
    };
  }
}

QString RaycastStoreDetail::title() const { return m_ext.title; }
QString RaycastStoreDetail::description() const { return m_ext.description; }

QString RaycastStoreDetail::iconSource() const { return qml::imageSourceFor(m_ext.themedIcon()); }

QString RaycastStoreDetail::authorName() const { return m_ext.author.name; }

QString RaycastStoreDetail::authorAvatar() const {
  return qml::imageSourceFor(m_ext.author.validUserIcon().circle());
}

QString RaycastStoreDetail::downloadCount() const { return formatCount(m_ext.download_count); }

QStringList RaycastStoreDetail::platforms() const {
  if (!m_ext.platforms) return {};
  return QStringList(m_ext.platforms->begin(), m_ext.platforms->end());
}

bool RaycastStoreDetail::isReady() const { return m_isReady; }
bool RaycastStoreDetail::isInstalled() const { return m_isInstalled; }
bool RaycastStoreDetail::hasScreenshots() const { return m_ext.metadata_count > 0; }

QStringList RaycastStoreDetail::screenshots() const {
  QStringList urls;
  for (const auto &url : m_ext.screenshots()) {
    urls.append(qml::imageSourceFor(ImageURL::http(url)));
  }
  return urls;
}

QVariantList RaycastStoreDetail::commands() const {
  QVariantList list;
  for (const auto &cmd : m_ext.commands) {
    list.append(QVariantMap{
        {QStringLiteral("title"), cmd.title},
        {QStringLiteral("description"), cmd.description},
        {QStringLiteral("iconSource"), qml::imageSourceFor(cmd.themedIcon())},
    });
  }
  return list;
}

QString RaycastStoreDetail::readmeUrl() const { return m_ext.readme_assets_path; }
QString RaycastStoreDetail::sourceUrl() const { return m_ext.source_url; }

QString RaycastStoreDetail::lastUpdate() const { return getRelativeTimeString(m_ext.updatedAtDateTime()); }

QVariantList RaycastStoreDetail::contributors() const {
  QVariantList list;
  for (const auto &user : m_ext.contributors) {
    QString avatar;
    avatar = qml::imageSourceFor(user.validUserIcon().circle());

    list.append(QVariantMap{
        {QStringLiteral("name"), user.name},
        {QStringLiteral("avatar"), avatar},
    });
  }
  return list;
}

QStringList RaycastStoreDetail::categories() const { return {}; }
QVariantMap RaycastStoreDetail::alert() const { return m_alert; }

void RaycastStoreDetail::openUrl(const QString &url) {
  ServiceRegistry::instance()->appDb()->openTarget(url);
}

void RaycastStoreDetail::createActions() {
  auto panel = std::make_unique<ListActionPanelState>();
  auto main = panel->createSection();

  if (!m_isInstalled) {
    main->addAction(new InstallExtensionAction(QString("store.raycast.%1").arg(m_ext.name),
                                               m_ext.themedIcon(),
                                               [url = m_ext.download_url](const ApplicationContext *ctx) {
                                                 return ctx->services->raycastStore()->downloadExtension(url);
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
