#pragma once
#include <cstdint>

enum class Keybind : uint8_t {
  ToggleActionPanel = 0,
  OpenSearchAccessorySelector,
  OpenSettings,
  CaptureFrame,

  // common action keybinds
  OpenAction,
  CopyAction,
  CopyNameAction,
  CopyPathAction,
  SaveAction,
  DuplicateAction,
  PasteAction,
  NewAction,
  PinAction,
  RemoveAction,
  DangerousRemoveAction,
  RunAsAdministrator,
  EditAction,
  EditSecondaryAction,
  MoveUpAction,
  MoveDownAction,
  RefreshAction,

  ToggleClipboardSelection,
  KeybindEnd,
};
