#include "command/command-database.hpp"
#include "../../ui/image/url.hpp"
#include "set-theme-command.hpp"
#include "theme/theme.hpp"
#include <QCoreApplication>
#include "ui/image/command-icon.hpp"

class ThemeExtension : public BuiltinCommandRepository {
  QString id() const override { return "theme"; }
  QString displayName() const override { return QCoreApplication::translate("ThemeExtension", "Theme"); }
  ImageURL iconUrl() const override { return CommandIcon::url("theme"); }

public:
  ThemeExtension() { registerCommand<SetThemeCommand>(); }
};
