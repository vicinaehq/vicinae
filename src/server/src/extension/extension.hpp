#pragma once
#include "command/command.hpp"
#include "services/extension-registry/extension-manifest.hpp"
#include "ui/image/url.hpp"
#include "command/preference.hpp"
#include <filesystem>
#include <qjsonobject.h>
#include <qstring.h>
#include <filesystem>
#include <qstringview.h>
#include <qjsonarray.h>

class ExtensionCommand;
class ExtensionWidgetCommand;

class Extension : public AbstractCommandRepository {
private:
  std::vector<std::shared_ptr<AbstractCmd>> m_commands;
  std::vector<std::shared_ptr<ExtensionWidgetCommand>> m_widgets;
  ExtensionManifest m_manifest;

  void configureCommand(ExtensionCommand &command) const;
  std::shared_ptr<ExtensionCommand> makeToolCommand(const ExtensionManifest::Tool &tool) const;

public:
  Extension() {}
  Extension(const ExtensionManifest &manifest);

  QString id() const override;
  QString displayName() const override;
  QString name() const override;
  ImageURL iconUrl() const override;
  QString description() const override;
  std::filesystem::path assetDirectory() const;
  std::filesystem::path installedPath() const;
  PreferenceList preferences() const override;
  std::vector<std::shared_ptr<AbstractCmd>> commands() const override;
  std::vector<AI::ToolContribution> tools() const override;
  const std::vector<std::shared_ptr<ExtensionWidgetCommand>> &widgets() const { return m_widgets; }
  QString toolNamespace() const override;
  QString author() const override;
  const ExtensionManifest &manifest() const;
};
