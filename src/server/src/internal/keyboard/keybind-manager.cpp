#include "keybind-manager.hpp"
#include <QCoreApplication>

// clang-format off
static const std::unordered_map<Keybind, KeybindInfo> &keybindInfos() {
	static const std::unordered_map<Keybind, KeybindInfo> infos{
	{Keybind::ToggleActionPanel, KeybindInfo{
		.id = "toggle-action-panel",
		.name = QCoreApplication::translate("keybind-manager", "Toggle action panel"),
		.description = QCoreApplication::translate("keybind-manager", "Toggle the action panel to access and filter through the list of available actions for the currently selected item"),
		.icon = BuiltinIcon::Switch,
#ifdef Q_OS_MACOS
		.dflt = Keyboard::Shortcut(Qt::Key_K, Qt::ControlModifier)
#else
		.dflt = Keyboard::Shortcut(Qt::Key_B, Qt::ControlModifier)
#endif
	}},
	{Keybind::OpenSearchAccessorySelector, KeybindInfo{
		.id = "open-search-filter",
		.name = QCoreApplication::translate("keybind-manager", "Open Search Filter"),
		.description = QCoreApplication::translate("keybind-manager", "Open the search filter selector if present"),
		.icon = BuiltinIcon::ArrowUp,
		.dflt = Keyboard::Shortcut(Qt::Key_P, Qt::ControlModifier)
	}},
	{Keybind::OpenSettings, KeybindInfo{
		.id = "open-settings",
		.name = QCoreApplication::translate("keybind-manager", "Open settings window"),
		.description = QCoreApplication::translate("keybind-manager", "Open this settings window from the launcher window"),
		.icon = BuiltinIcon::Cog,
		.dflt = Keyboard::Shortcut(Qt::Key_Comma, Qt::ControlModifier)
	}},
	{Keybind::CaptureFrame, KeybindInfo{
		.id = "capture-frame",
		.name = QCoreApplication::translate("keybind-manager", "Capture launcher frame"),
		.description = QCoreApplication::translate("keybind-manager", "Save the launcher window as a PNG image"),
		.icon = BuiltinIcon::Screenshot,
		.dflt = Keyboard::Shortcut(),
		.hidden = true
	}},
	{Keybind::OpenAction, KeybindInfo{
		.id = "action.open",
		.name = QCoreApplication::translate("keybind-manager", "Generic Open Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can open the selected item"),
		.icon = BuiltinIcon::ArrowUp,
		.dflt = Keyboard::Shortcut(Qt::Key_O, Qt::ControlModifier)
	}},
	{Keybind::CopyAction, KeybindInfo{
		.id = "action.copy",
		.name = QCoreApplication::translate("keybind-manager", "Generic Copy Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can copy the selected item"),
		.icon = BuiltinIcon::CopyClipboard,
		.dflt = Keyboard::Shortcut(Qt::Key_C, Qt::ControlModifier | Qt::ShiftModifier)
	}},
	{Keybind::CopyNameAction, KeybindInfo{
		.id = "action.copy-name",
		.name = QCoreApplication::translate("keybind-manager", "Copy Name Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can copy the name of the selected item"),
		.icon = BuiltinIcon::CopyClipboard,
		.dflt = Keyboard::Shortcut(Qt::Key_Period, Qt::ControlModifier | Qt::ShiftModifier)
	}},
	{Keybind::CopyPathAction, KeybindInfo{
		.id = "action.copy-path",
		.name = QCoreApplication::translate("keybind-manager", "Copy Path Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can copy the path of the selected item"),
		.icon = BuiltinIcon::CopyClipboard,
		.dflt = Keyboard::Shortcut(Qt::Key_Comma, Qt::ControlModifier | Qt::ShiftModifier)
	}},
	{Keybind::SaveAction, KeybindInfo{
		.id = "action.save",
		.name = QCoreApplication::translate("keybind-manager", "Save Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can save the selected item"),
		.icon = BuiltinIcon::SaveDocument,
		.dflt = Keyboard::Shortcut(Qt::Key_S, Qt::ControlModifier)
	}},
	{Keybind::DuplicateAction, KeybindInfo{
		.id = "action.duplicate",
		.name = QCoreApplication::translate("keybind-manager", "Duplicate Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can duplicate the selected item"),
		.icon = BuiltinIcon::Duplicate,
		.dflt = Keyboard::Shortcut(Qt::Key_D, Qt::ControlModifier)
	}},
	{Keybind::NewAction, KeybindInfo{
			.id = "action.new",
			.name = QCoreApplication::translate("keybind-manager", "Generic New Action"),
			.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that create something"),
			 .icon = BuiltinIcon::NewDocument,
			.dflt = Keyboard::Shortcut(Qt::Key_N, Qt::ControlModifier)
	}},
	{Keybind::MoveUpAction, KeybindInfo{
			.id = "action.move-up",
			.name = QCoreApplication::translate("keybind-manager", "Generic Move Up Action"),
			.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can move up the selected item. This does not affect list navigation controls."),
			 .icon = BuiltinIcon::ArrowUp,
			.dflt = Keyboard::Shortcut(Qt::Key_Up, Qt::ControlModifier | Qt::ShiftModifier)
	}},
	{Keybind::MoveDownAction, KeybindInfo{
			.id = "action.move-down",
			.name = QCoreApplication::translate("keybind-manager", "Generic Move Down Action"),
			.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can move down the selected item. This does not affect list navigation controls."),
			 .icon = BuiltinIcon::ArrowDown,
			.dflt = Keyboard::Shortcut(Qt::Key_Down, Qt::ControlModifier | Qt::ShiftModifier)
	}},
	{Keybind::ToggleClipboardSelection, KeybindInfo{
		.id = "clipboard.toggle-selection",
		.name = QCoreApplication::translate("keybind-manager", "Toggle clipboard selection"),
		.description = QCoreApplication::translate("keybind-manager", "Add or remove the focused clipboard item from the selection"),
		.icon = BuiltinIcon::CopyClipboard,
		.dflt = Keyboard::Shortcut(Qt::Key_Space, Qt::ControlModifier),
	},},
	{Keybind::RefreshAction, KeybindInfo{
			.id = "action.refresh",
			.name = QCoreApplication::translate("keybind-manager", "Generic Refresh Action"),
			.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can refresh the selected item"),
			 .icon = BuiltinIcon::ArrowClockwise,
			.dflt = Keyboard::Shortcut(Qt::Key_R, Qt::ControlModifier)
	}},
	{Keybind::PinAction, KeybindInfo{
		.id = "action.pin",
		.name = QCoreApplication::translate("keybind-manager", "Generic Pin Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can pin the selected item"),
		.icon = BuiltinIcon::Pin,
		.dflt = Keyboard::Shortcut(Qt::Key_P, Qt::ControlModifier | Qt::ShiftModifier)
	}},
	{Keybind::RemoveAction, KeybindInfo{
		.id = "action.remove",
		.name = QCoreApplication::translate("keybind-manager", "Remove Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can remove the selected item. This is normally used for small, not too impactful removals."),
		.icon = BuiltinIcon::Trash,
		.dflt = Keyboard::Shortcut(Qt::Key_X, Qt::ControlModifier)
	}},
	{Keybind::DangerousRemoveAction, KeybindInfo{
		.id = "action.dangerous-remove",
		.name = QCoreApplication::translate("keybind-manager", "Dangerous Remove Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that perform an impactful removal, generally accompanied by a confirmation dialog."),
		.icon = BuiltinIcon::Trash,
		.dflt = Keyboard::Shortcut(Qt::Key_X, Qt::ControlModifier | Qt::ShiftModifier)
	}},
	{Keybind::EditAction, KeybindInfo{
		.id = "action.edit",
		.name = QCoreApplication::translate("keybind-manager", "Edit Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can edit the currently selected item"),
		.icon = BuiltinIcon::Pencil,
		.dflt = Keyboard::Shortcut(Qt::Key_E, Qt::ControlModifier)
	}},
	{Keybind::EditSecondaryAction, KeybindInfo{
		.id = "action.edit-secondary",
		.name = QCoreApplication::translate("keybind-manager", "Edit Secondary Action"),
		.description = QCoreApplication::translate("keybind-manager", "Can be used by actions that can edit a secondary characteristic of the currently selected item"),
		.icon = BuiltinIcon::Pencil,
		.dflt = Keyboard::Shortcut(Qt::Key_E, Qt::ControlModifier | Qt::ShiftModifier)
	}},
#ifdef Q_OS_WIN
	{Keybind::RunAsAdministrator, KeybindInfo{
		.id = "action.run-as-administrator",
		.name = QCoreApplication::translate("keybind-manager", "Run as Administrator"),
		.description = QCoreApplication::translate("keybind-manager", "Runs the application with elevated privileges"),
		.icon = BuiltinIcon::Shield01,
		.dflt = Keyboard::Shortcut(Qt::Key_Return, Qt::ControlModifier | Qt::ShiftModifier)
	}}
#endif
	};
	return infos;
}
// clang-format on

KeybindManager *KeybindManager::instance() {
  static KeybindManager manager;
  return &manager;
}

KeybindManager::KeybindManager() {
  for (const auto &[bind, info] : keybindInfos()) {
    m_shortcuts[bind] = info.dflt;
    m_idToBind[info.id] = bind;
  }
}

Keyboard::Shortcut KeybindManager::resolve(Keybind bind) const {
  if (auto it = m_shortcuts.find(bind); it != m_shortcuts.end()) { return it->second; }
  const auto &infos = keybindInfos();
  if (auto it = infos.find(bind); it != infos.end()) { return it->second.dflt; }

  return Keyboard::Shortcut();
}

bool KeybindManager::isBound(Keybind bind) const { return m_shortcuts.contains(bind); }

bool KeybindManager::isBound(const Keyboard::Shortcut &shortcut) const {
  for (const auto &[bind, stcut] : m_shortcuts) {
    if (stcut == shortcut) return true;
  }
  return false;
}

/**
 * Get info about the keybind this shortcut is bound to, if any.
 */
std::optional<KeybindInfo> KeybindManager::findBoundInfo(const Keyboard::Shortcut &shortcut,
                                                         const QString &excludeId) const {
  const auto &infos = keybindInfos();
  for (const auto &[bind, stcut] : m_shortcuts) {
    if (stcut == shortcut) {
      if (auto it = infos.find(bind); it != infos.end() && it->second.id != excludeId) { return it->second; }
    }
  }

  return {};
}

QString KeybindManager::idFor(Keybind bind) const {
  const auto &infos = keybindInfos();
  if (auto it = infos.find(bind); it != infos.end()) { return it->second.id; }
  return {};
}

void KeybindManager::setKeybind(Keybind bind, const Keyboard::Shortcut &shortcut) {
  m_shortcuts[bind] = shortcut;
  emit keybindChanged(bind, shortcut);
}

void KeybindManager::mergeBinds(const SerializedKeybindMap &map) {
  for (const auto &[bind, info] : keybindInfos()) {
    if (auto it = map.find(info.id.toStdString()); it != map.end()) {
      m_shortcuts[bind] = Keyboard::Shortcut{it->second.c_str()};
    } else {
      m_shortcuts[bind] = info.dflt;
    }
  }
}

void KeybindManager::setMap(const KeybindMap &map) { m_shortcuts = map; }

const KeybindManager::KeybindMap &KeybindManager::map() const { return m_shortcuts; }

std::vector<std::pair<Keybind, const KeybindInfo *>> KeybindManager::orderedInfoList() {
  const auto &infos = keybindInfos();
  std::vector<std::pair<Keybind, const KeybindInfo *>> list;
  list.reserve(static_cast<uint8_t>(Keybind::KeybindEnd));

  for (uint8_t i = 0; i != static_cast<uint8_t>(Keybind::KeybindEnd); ++i) {
    auto bind = static_cast<Keybind>(i);
    if (auto it = infos.find(bind); it != infos.end()) { list.emplace_back(bind, &it->second); }
  }

  return list;
}

KeybindManager::SerializedKeybindMap KeybindManager::toSerializedMap() {
  const auto &infos = keybindInfos();
  SerializedKeybindMap mp;

  for (const auto &[bind, shortcut] : m_shortcuts) {
    auto it = infos.find(bind);
    if (it == infos.end()) { continue; }
    auto &info = it->second;
    mp[info.id.toStdString()] = shortcut.toString().toStdString();
  }

  return mp;
}
