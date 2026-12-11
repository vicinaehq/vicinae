#pragma once
#include <memory>
#include "common/types.hpp"

class NavigationController;
class CommandController;
class ServiceRegistry;
class OverlayController;
class SettingsController;
class ChatWindowController;
class AiCommandRunner;
class NotesWindowManager;
class WidgetController;

/**
 * Global object that can be used to access global vicinae state (services, navigation utils...)
 */
struct ApplicationContext : NonCopyable {
  std::unique_ptr<NavigationController> navigation;
  std::unique_ptr<OverlayController> overlay;
  ServiceRegistry *services;
  std::unique_ptr<SettingsController> settings;
  std::unique_ptr<ChatWindowController> chat;
  std::unique_ptr<AiCommandRunner> aiCommands;
  std::unique_ptr<NotesWindowManager> notes;
  std::unique_ptr<WidgetController> widgets;
};
