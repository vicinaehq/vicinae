#include "command/command-database.hpp"
#include "../../ui/image/url.hpp"
#include "theme/theme.hpp"
#include "browse-fonts-command.hpp"
#include <QCoreApplication>
#include "ui/image/command-icon.hpp"

class FontExtension : public BuiltinCommandRepository {
  QString id() const override { return "font"; }
  QString displayName() const override { return QCoreApplication::translate("FontExtension", "Font"); }
  ImageURL iconUrl() const override { return CommandIcon::url("fonts"); }

public:
  FontExtension() { registerCommand<BrowseFontsCommand>(); }
};
