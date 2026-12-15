#include "extension/extension-widget.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "ui/settings/settings-controller.hpp"

ExtensionWidgetCommand::ExtensionWidgetCommand(const ExtensionManifest::Widget &widget)
    : ExtensionCommand(ExtensionManifest::Command{
          .name = widget.name,
          .title = widget.title,
          .description = widget.description,
          .mode = CommandModeWidget,
          .preferences = widget.preferences,
          .icon = widget.icon,
          .interval = widget.interval,
          .entrypoint = widget.entrypoint,
          .defaultDisabled = false,
          .provenance = widget.provenance,
      }),
      m_widget(widget) {}

PreferenceValues ExtensionWidgetCommand::preferenceValues(const RootItemManager &rootItemManager) const {
  const auto id = uniqueId();
  auto values = rootItemManager.getProviderPreferenceValues(QString::fromStdString(id.provider));
  for (auto &[key, value] : rootItemManager.getWidgetPreferenceValues(id, preferences())) {
    values.insert_or_assign(key, std::move(value));
  }
  return values;
}

void ExtensionWidgetCommand::openPreferences(SettingsController &settings) const {
  settings.openWidgetPreferences(uniqueId());
}
