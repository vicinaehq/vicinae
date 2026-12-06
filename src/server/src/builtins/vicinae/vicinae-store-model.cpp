#include "builtins/vicinae/vicinae-store-model.hpp"
#include "actions/extension-actions.hpp"
#include "builtins/vicinae/vicinae-store-detail.hpp"
#include "internal/keyboard/keybind.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/extension-registry/extension-registry.hpp"
#include "utils/utils.hpp"
#include "ui/views/view-utils.hpp"
#include <QCoreApplication>
#include "services/toast/toast-service.hpp"

void VicinaeStoreSection::setEntries(const std::vector<VicinaeStore::Extension> &extensions,
                                     ExtensionRegistry *registry, const QString &sectionName) {
  m_sectionName = sectionName;
  std::vector<VicinaeStoreEntry> entries;
  entries.reserve(extensions.size());
  for (const auto &ext : extensions) {
    entries.push_back({.extension = ext, .installed = registry->isInstalled(ext.id)});
  }
  setItems(std::move(entries));
}

QString VicinaeStoreSection::displayTitle(const VicinaeStoreEntry &entry) const {
  return entry.extension.title;
}

QString VicinaeStoreSection::displaySubtitle(const VicinaeStoreEntry &entry) const {
  return entry.extension.description;
}

std::optional<ImageURL> VicinaeStoreSection::displayIcon(const VicinaeStoreEntry &entry) const {
  return entry.extension.themedIcon();
}

std::unique_ptr<ActionPanelState>
VicinaeStoreSection::buildActionPanel(const VicinaeStoreEntry &entry) const {
  auto panel = std::make_unique<ActionPanelState>();
  auto section = panel->createSection();
  auto danger = panel->createSection();

  auto showDetails = new StaticAction(
      QCoreApplication::translate("VicinaeStoreSection", "Show details"),
      ImageURL::builtin(BuiltinIcon::ComputerChip),
      [author = entry.extension.author.handle, name = entry.extension.name, scope = this->scope()]() {
        scope.pushView(StoreDetail::createView<VicinaeStoreDetail>(author, name));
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
        QString("store.vicinae.%1").arg(entry.extension.name), entry.extension.themedIcon(),
        [url = entry.extension.downloadUrl](const ApplicationContext *ctx) {
          return ctx->services->vicinaeStore()->downloadExtension(url);
        }));
  }

  showDetails->setPrimary(true);

  return panel;
}

QVariant VicinaeStoreSection::customData(int i, int role) const {
  const auto &entry = at(i);
  switch (role) {
  case DownloadCount:
    return formatCount(entry.extension.downloadCount);
  case AuthorAvatar: {
    const auto &avatar = entry.extension.author.avatarUrl;
    if (avatar.isEmpty()) return imageSourceFor(ImageURL::builtin(BuiltinIcon::Person));
    return imageSourceFor(ImageURL::http(QUrl(avatar)).circle());
  }
  case IsInstalled:
    return entry.installed;
  case CompatTierRole:
    return -1;
  default:
    return {};
  }
}

VicinaeStoreModel::VicinaeStoreModel() {
  connect(&m_watcher, &QFutureWatcher<VicinaeStore::ListResult>::finished, this,
          &VicinaeStoreModel::handleFinished);
}

void VicinaeStoreModel::onAttached() {

  addSource(&m_section);

  m_store = scope().services()->vicinaeStore();

  connect(scope().services()->extensionRegistry(), &ExtensionRegistry::extensionsChanged, this,
          &VicinaeStoreModel::refresh);

  fetchExtensions();
}

void VicinaeStoreModel::setFilter(const QString &text) { SectionListModel::setFilter(text); }

void VicinaeStoreModel::fetchExtensions() {
  scope().setLoading(true);
  m_watcher.setFuture(m_store->fetchAll());
}

void VicinaeStoreModel::handleFinished() {
  auto result = m_watcher.result();
  scope().setLoading(false);

  if (!result) {
    qWarning() << "[VicinaeStore] fetch error:" << result.error();
    scope().services()->toastService()->setToast(tr("Failed to fetch extensions"), ToastStyle::Danger);
    return;
  }

  m_section.setEntries(result->extensions, scope().services()->extensionRegistry(), tr("Extensions"));
}

void VicinaeStoreModel::refresh() { fetchExtensions(); }
