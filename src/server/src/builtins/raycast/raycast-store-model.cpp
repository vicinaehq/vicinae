#include "builtins/raycast/raycast-store-model.hpp"
#include "actions/extension-actions.hpp"
#include "builtins/raycast/raycast-store-detail.hpp"
#include "internal/keyboard/keybind.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/extension-registry/extension-registry.hpp"
#include "utils/utils.hpp"
#include "ui/views/view-utils.hpp"
#include <QCoreApplication>
#include "services/toast/toast-service.hpp"
#include <chrono>

void RaycastStoreSection::setEntries(const std::vector<Raycast::Extension> &extensions,
                                     ExtensionRegistry *registry, const Raycast::CompatMap &compat,
                                     const QString &sectionName) {
  m_entries.clear();
  m_entries.reserve(extensions.size());
  for (const auto &ext : extensions) {
    std::optional<Raycast::CompatTier> tier;
    if constexpr (Raycast::hasCompatSheet()) {
      tier = Raycast::CompatTier::Unknown;
      if (auto it = compat.find(ext.name.toStdString()); it != compat.end()) {
        tier = Raycast::compatTierFromInfo(it->second);
      }
    }
    m_entries.push_back({.extension = ext, .installed = registry->isInstalled(ext.id), .compatTier = tier});
  }
  m_sectionName = sectionName;
  notifyChanged();
}

QString RaycastStoreSection::itemTitle(int i) const { return m_entries[i].extension.title; }

QString RaycastStoreSection::itemSubtitle(int i) const { return m_entries[i].extension.description; }

std::optional<ImageURL> RaycastStoreSection::itemIcon(int i) const {
  return m_entries[i].extension.themedIcon();
}

std::unique_ptr<ActionPanelState> RaycastStoreSection::actionPanel(int i) const {
  const auto &entry = m_entries[i];
  auto panel = std::make_unique<ActionPanelState>();
  auto section = panel->createSection();
  auto danger = panel->createSection();

  auto showDetails = new StaticAction(QCoreApplication::translate("RaycastStoreSection", "Show details"),
                                      ImageURL::builtin(BuiltinIcon::ComputerChip),
                                      [ext = entry.extension, scope = this->scope()]() {
                                        scope.pushView(StoreDetail::createView<RaycastStoreDetail>(ext));
                                      });

  showDetails->setShortcut(Keyboard::Shortcut::enter());

  panel->setTitle(entry.extension.name);
  section->addAction(showDetails);

  if (entry.installed) {
    auto uninstall = new UninstallExtensionAction(entry.extension.id);
    uninstall->setShortcut(Keybind::RemoveAction);
    danger->addAction(uninstall);
  } else {
    section->addAction(new InstallExtensionAction(
        QString("store.raycast.%1").arg(entry.extension.name), entry.extension.themedIcon(),
        [url = entry.extension.download_url](const ApplicationContext *ctx) {
          return ctx->services->raycastStore()->downloadExtension(url);
        }));
  }

  showDetails->setPrimary(true);

  return panel;
}

QVariant RaycastStoreSection::customData(int i, int role) const {
  const auto &entry = m_entries[i];
  switch (role) {
  case DownloadCount:
    return formatCount(entry.extension.download_count);
  case AuthorAvatar:
    return imageSourceFor(entry.extension.author.validUserIcon());
  case IsInstalled:
    return entry.installed;
  case CompatTierRole:
    return entry.compatTier ? static_cast<int>(*entry.compatTier) : -1;
  default:
    return {};
  }
}

RaycastStoreModel::RaycastStoreModel() {
  m_debounce.setSingleShot(true);
  m_debounce.setInterval(std::chrono::milliseconds(200));

  connect(&m_debounce, &QTimer::timeout, this, &RaycastStoreModel::handleDebounce);
  connect(&m_listResultWatcher, &QFutureWatcher<Raycast::ListResult>::finished, this,
          &RaycastStoreModel::handleFinishedPage);
  connect(&m_queryResultWatcher, &QFutureWatcher<Raycast::ListResult>::finished, this,
          &RaycastStoreModel::handleFinishedQuery);
  connect(&m_compatResultWatcher, &QFutureWatcher<Raycast::CompatResult>::finished, this,
          &RaycastStoreModel::handleFinishedCompat);
}

void RaycastStoreModel::onAttached() {

  addSource(&m_section);

  m_store = scope().services()->raycastStore();

  connect(scope().services()->extensionRegistry(), &ExtensionRegistry::extensionsChanged, this,
          &RaycastStoreModel::refresh);

  fetchExtensions();
  if (!m_compatReady) { m_compatResultWatcher.setFuture(m_store->fetchCompat()); }
}

void RaycastStoreModel::setFilter(const QString &text) {
  if (text.isEmpty()) {
    fetchExtensions();
    return;
  }
  m_debounce.start();
}

void RaycastStoreModel::fetchExtensions() {
  scope().setLoading(true);
  m_listResultWatcher.setFuture(m_store->fetchExtensions());
}

void RaycastStoreModel::handleFinishedPage() {
  if (!searchText().isEmpty()) return;

  auto result = m_listResultWatcher.result();
  if (!result) {
    qWarning() << "[RaycastStore] fetch error:" << result.error();
    scope().services()->toastService()->setToast(tr("Failed to fetch extensions"), ToastStyle::Danger);
    return;
  }

  m_pendingPage = std::move(*result);
  tryPopulateModel();
}

void RaycastStoreModel::handleFinishedCompat() {
  m_compatReady = true;
  tryPopulateModel();
}

void RaycastStoreModel::tryPopulateModel() {
  if (!m_compatReady || !m_pendingPage) return;

  scope().setLoading(false);
  m_section.setEntries(m_pendingPage->extensions, scope().services()->extensionRegistry(),
                       m_store->compatMap(), tr("Extensions"));
  m_pendingPage.reset();
}

void RaycastStoreModel::handleFinishedQuery() {
  if (searchText() != m_lastQueryText) return;

  auto result = m_queryResultWatcher.result();
  if (!result) {
    scope().services()->toastService()->setToast(tr("Failed to search extensions"), ToastStyle::Danger);
    return;
  }

  scope().setLoading(false);
  m_section.setEntries(result->extensions, scope().services()->extensionRegistry(), m_store->compatMap(),
                       tr("Results"));
}

void RaycastStoreModel::handleDebounce() {
  if (searchText().isEmpty()) return;

  scope().setLoading(true);
  m_lastQueryText = searchText();
  m_queryResultWatcher.setFuture(m_store->search(m_lastQueryText));
}

void RaycastStoreModel::refresh() { setFilter(searchText()); }
