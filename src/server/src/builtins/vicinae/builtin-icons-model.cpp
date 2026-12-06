#include "builtins/vicinae/builtin-icons-model.hpp"
#include "actions/clipboard-actions.hpp"
#include "keyboard/keybind.hpp"

QString BuiltinIconsSection::displayTitle(const IconEntry &e) const { return QString::fromStdString(e.name); }

std::optional<ImageURL> BuiltinIconsSection::displayIcon(const IconEntry &e) const {
  return ImageURL::builtinByName(QString::fromStdString(e.name));
}

std::unique_ptr<ActionPanelState> BuiltinIconsSection::buildActionPanel(const IconEntry &e) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *section = panel->createSection();

  auto *copyName = new CopyToClipboardAction(Clipboard::Text(e.name.c_str()), tr("Copy Icon Name"));
  copyName->setShortcut(Keybind::CopyNameAction);
  section->addAction(copyName);

  return panel;
}

void BuiltinIconsSection::initialize() {
  const auto &mapping = BuiltinIconService::mapping();
  std::vector<IconEntry> icons;
  icons.reserve(mapping.size());
  for (const auto &[icon, name] : mapping) {
    icons.emplace_back(icon, name);
  }
  setItems(std::move(icons));
}
