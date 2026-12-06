#include "builtins/vicinae/local-storage-model.hpp"
#include "ui/views/qml-view-host.hpp"
#include "service-registry.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/action-panel/action.hpp"

std::optional<ImageURL> LocalStorageNamespaceSection::displayIcon(const QString &) const {
  return ImageURL::builtin(BuiltinIcon::Coin);
}

std::unique_ptr<ActionPanelState> LocalStorageNamespaceSection::buildActionPanel(const QString &item) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();
  section->addAction(new StaticAction(
      tr("Browse namespace"), ImageURL::builtin(BuiltinIcon::Coin), [ns = item](ApplicationContext *ctx) {
        ctx->navigation->pushView(new QmlViewHost(u"LocalStorageItemView", {{"storageNamespace", ns}}));
      }));
  return panel;
}

std::optional<ImageURL> LocalStorageItemSection::displayIcon(const QString &) const {
  return ImageURL::builtin(BuiltinIcon::Coin);
}

std::unique_ptr<ActionPanelState> LocalStorageItemSection::buildActionPanel(const QString &item) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();
  section->addAction(new StaticAction(tr("Show value"), ImageURL::builtin(BuiltinIcon::Coin),
                                      [ns = m_ns, key = item](ApplicationContext *ctx) {
                                        auto value = ctx->services->localStorage()->getItem(ns, key);
                                        ctx->services->toastService()->setToast(value.toString());
                                      }));
  return panel;
}

void LocalStorageNamespaceSection::initialize() {
  auto namespaces = scope().services()->localStorage()->namespaces();
  // these hold API keys
  std::erase_if(namespaces, [](const QString &ns) { return ns.startsWith(QStringLiteral("ai:")); });
  setItems(std::move(namespaces));
}

void LocalStorageItemSection::initialize() {
  const auto keys = scope().services()->localStorage()->listNamespaceItems(m_ns).keys();
  setItems({keys.begin(), keys.end()});
}
