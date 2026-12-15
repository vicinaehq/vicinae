#pragma once
#include "extension/extension-command.hpp"
#include "services/extension-registry/extension-manifest.hpp"

// widgets are not root items: they run in cards of the root search's widget row
class ExtensionWidgetCommand : public ExtensionCommand {
public:
  explicit ExtensionWidgetCommand(const ExtensionManifest::Widget &widget);

  PreferenceValues preferenceValues(const RootItemManager &rootItemManager) const override;
  void openPreferences(SettingsController &settings) const override;
  QString description() const override { return m_widget.description; }

  const ExtensionManifest::Widget &widget() const { return m_widget; }

private:
  ExtensionManifest::Widget m_widget;
};
