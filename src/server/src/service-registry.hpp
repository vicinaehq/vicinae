#pragma once
#include <memory>
#include <qobject.h>

class AbstractWindowManager;
class AppService;
class OmniDatabase;
class LocalStorageService;
class ExtensionManager;
class HeadlessCommandRunner;
class ClipboardService;
class FontService;
class ScreenshotService;
class RootItemManager;
class ConfigService;
class ShortcutService;
class ToastService;
class GlyphService;
class CalculatorService;
class FileService;
class RaycastStoreService;
class VicinaeStoreService;
class ExtensionRegistry;
class OAuthService;
class WindowManager;
class WallpaperManager;
class PowerManager;
class AbstractTrayHost;
class AbstractTrash;
class ScriptCommandService;
class AbstractSnippetServer;
#ifdef Q_OS_LINUX
class LinuxInputServer;
#endif
class SnippetService;
class BrowserExtensionService;
class WindowMaterialManager;
class ShortcutInhibitManager;
class InputSourceService;
class FileChooserService;
class NewsService;
class PasteService;
class AbstractSelectionService;
class TelemetryService;
class UpdateService;
class AudioControlService;
class MediaControlService;
class AppRuntime;
class GlobalShortcutService;
class LocalModelRegistry;
class DictationService;
class AiCommandStore;

namespace config {
class Manager;
};

namespace AI {
class Service;
class BackgroundQueue;
class ToolRegistry;
class ConversationStore;
}; // namespace AI

namespace Notes {
class Store;
}

namespace search_index {
class SearchIndexService;
}

class ServiceRegistry : public QObject {

public:
  ServiceRegistry();
  ~ServiceRegistry() override;
  static ServiceRegistry *instance();
  RootItemManager *rootItemManager() const;
  config::Manager *config() const;
  OmniDatabase *omniDb() const;
  CalculatorService *calculatorService() const;
  WindowManager *windowManager() const;
  WallpaperManager *wallpaperManager() const;
  GlyphService *glyphService() const;
  FontService *fontService() const;
  ScreenshotService *screenshots() const;
  LocalStorageService *localStorage() const;
  ExtensionManager *extensionManager() const;
  HeadlessCommandRunner *headlessCommandRunner() const;
  ClipboardService *clipman() const;
  AppService *appDb() const;
  ToastService *toastService() const;
  ShortcutService *shortcuts() const;
  FileService *fileService() const;
  RaycastStoreService *raycastStore() const;
  VicinaeStoreService *vicinaeStore() const;
  ExtensionRegistry *extensionRegistry() const;
  OAuthService *oauthService() const;
  PowerManager *powerManager() const;
  AbstractTrayHost *trayHost() const;
  AbstractTrash *trash() const;
  ScriptCommandService *scriptDb() const;
  BrowserExtensionService *browserExtension() const;
#ifdef Q_OS_LINUX
  LinuxInputServer *inputServer() const;
#endif
  SnippetService *snippetService() const;
  PasteService *pasteService() const;
  AbstractSelectionService *selectionService() const;
  FileChooserService *fileChooserService() const;
  NewsService *newsService() const;
  WindowMaterialManager *windowMaterialManager() const;
  ShortcutInhibitManager *shortcutInhibitManager() const;
  InputSourceService *inputSource() const;
  TelemetryService *telemetry() const;
  UpdateService *updateService() const;
  AudioControlService *audioControl() const;
  MediaControlService *mediaControl() const;
  AppRuntime *appRuntime() const;
  GlobalShortcutService *globalShortcuts() const;
  AI::Service *ai() const;
  AI::BackgroundQueue *aiBackgroundQueue() const;
  AI::ToolRegistry *tools() const;
  AI::ConversationStore *conversations() const;
  Notes::Store *notes() const;
  void setNotes(std::unique_ptr<Notes::Store> store);
  LocalModelRegistry *localModels() const;
  DictationService *dictation() const;
  AiCommandStore *aiCommands() const;
  search_index::SearchIndexService *searchIndex() const;

  void setPowerManager(std::unique_ptr<PowerManager> manager);
  void setTrayHost(std::unique_ptr<AbstractTrayHost> service);
  void setTrash(std::unique_ptr<AbstractTrash> service);
  void setWindowManager(std::unique_ptr<WindowManager> manager);
  void setWallpaperManager(std::unique_ptr<WallpaperManager> manager);
  void setRootItemManager(std::unique_ptr<RootItemManager> manager);
  void setRaycastStore(std::unique_ptr<RaycastStoreService> service);
  void setScriptDb(std::unique_ptr<ScriptCommandService> service);
  void setVicinaeStore(std::unique_ptr<VicinaeStoreService> service);
  void setOAuthService(std::unique_ptr<OAuthService> service);
  void setConfig(std::unique_ptr<config::Manager> cfg);
  void setShortcutService(std::unique_ptr<ShortcutService> service);
  void setCalculatorService(std::unique_ptr<CalculatorService> service);
  void setExtensionRegistry(std::unique_ptr<ExtensionRegistry> service);
  void setHeadlessCommandRunner(std::unique_ptr<HeadlessCommandRunner> runner);
  void setFileService(std::unique_ptr<FileService> service);
  void setGlyphService(std::unique_ptr<GlyphService> service);
  void setToastService(std::unique_ptr<ToastService> service);
  void setFontService(std::unique_ptr<FontService> font);
  void setScreenshots(std::unique_ptr<ScreenshotService> service);
  void setOmniDb(std::unique_ptr<OmniDatabase> service);
  void setWindowManager(std::unique_ptr<AbstractWindowManager> service);
  void setLocalStorage(std::unique_ptr<LocalStorageService> service);
  void setExtensionManager(std::unique_ptr<ExtensionManager> service);
  void setClipman(std::unique_ptr<ClipboardService> service);
  void setAppDb(std::unique_ptr<AppService> service);
  void setBrowserExtension(std::unique_ptr<BrowserExtensionService> service);
#ifdef Q_OS_LINUX
  void setInputServer(std::unique_ptr<LinuxInputServer> server);
#endif
  void setSnippetServerBackend(std::unique_ptr<AbstractSnippetServer> backend);
  void setSnippetService(std::unique_ptr<SnippetService> service);
  void setPasteService(std::unique_ptr<PasteService> service);
  void setSelectionService(std::unique_ptr<AbstractSelectionService> service);
  void setFileChooserService(std::unique_ptr<FileChooserService> service);
  void setNewsService(std::unique_ptr<NewsService> service);
  void setWindowMaterialManager(std::unique_ptr<WindowMaterialManager> manager);
  void setShortcutInhibitManager(std::unique_ptr<ShortcutInhibitManager> manager);
  void setInputSource(std::unique_ptr<InputSourceService> service);
  void setTelemetry(std::unique_ptr<TelemetryService> telemetry);
  void setUpdateService(std::unique_ptr<UpdateService> service);
  void setAudioControl(std::unique_ptr<AudioControlService> service);
  void setMediaControl(std::unique_ptr<MediaControlService> service);
  void setAppRuntime(std::unique_ptr<AppRuntime> service);
  void setGlobalShortcuts(std::unique_ptr<GlobalShortcutService> service);
  void setAI(std::unique_ptr<AI::Service>);
  void setAiBackgroundQueue(std::unique_ptr<AI::BackgroundQueue> queue);
  void setConversations(std::unique_ptr<AI::ConversationStore> store);
  void setTools(std::unique_ptr<AI::ToolRegistry> registry);
  void setLocalModels(std::unique_ptr<LocalModelRegistry> registry);
  void setDictation(std::unique_ptr<DictationService> service);
  void setAiCommands(std::unique_ptr<AiCommandStore> store);
  void setSearchIndex(std::unique_ptr<search_index::SearchIndexService> service);

private:
  static inline ServiceRegistry *s_instance = nullptr;
  std::unique_ptr<WindowManager> m_windowManager;
  std::unique_ptr<WallpaperManager> m_wallpaperManager;
  std::unique_ptr<AppService> m_appDb;
  std::unique_ptr<OmniDatabase> m_omniDb;
  std::unique_ptr<LocalStorageService> m_localStorage;
  std::unique_ptr<ExtensionManager> m_extensionManager;
  std::unique_ptr<HeadlessCommandRunner> m_headlessCommandRunner;
  std::unique_ptr<ClipboardService> m_clipman;
  std::unique_ptr<FontService> m_fontService;
  std::unique_ptr<ScreenshotService> m_screenshots;
  std::unique_ptr<RootItemManager> m_rootItemManager;
  std::unique_ptr<config::Manager> m_config;
  std::unique_ptr<ShortcutService> m_shortcutService;
  std::unique_ptr<ToastService> m_toastService;
  std::unique_ptr<GlyphService> m_glyphService;
  std::unique_ptr<CalculatorService> m_calculatorService;
  std::unique_ptr<FileService> m_fileService;
  std::unique_ptr<RaycastStoreService> m_raycastStoreService;
  std::unique_ptr<VicinaeStoreService> m_vicinaeStoreService;
  std::unique_ptr<ExtensionRegistry> m_extensionRegistry;
  std::unique_ptr<OAuthService> m_oauthService;
  std::unique_ptr<PowerManager> m_powerManager;
  std::unique_ptr<AbstractTrayHost> m_trayHost;
  std::unique_ptr<AbstractTrash> m_trash;
  std::unique_ptr<ScriptCommandService> m_scriptCommandService;
  std::unique_ptr<BrowserExtensionService> m_browserExtensionService;
#ifdef Q_OS_LINUX
  std::unique_ptr<LinuxInputServer> m_inputServer;
#endif
  std::unique_ptr<AbstractSnippetServer> m_snippetServerBackend;
  std::unique_ptr<SnippetService> m_snippetService;
  std::unique_ptr<PasteService> m_pasteService;
  std::unique_ptr<AbstractSelectionService> m_selectionService;
  std::unique_ptr<FileChooserService> m_fileChooserService;
  std::unique_ptr<NewsService> m_newsService;
  std::unique_ptr<WindowMaterialManager> m_windowMaterialManager;
  std::unique_ptr<ShortcutInhibitManager> m_shortcutInhibitManager;
  std::unique_ptr<InputSourceService> m_inputSource;
  std::unique_ptr<TelemetryService> m_telemetry;
  std::unique_ptr<UpdateService> m_updateService;
  std::unique_ptr<AudioControlService> m_audioControl;
  std::unique_ptr<MediaControlService> m_mediaControl;
  std::unique_ptr<AppRuntime> m_appRuntime;
  std::unique_ptr<GlobalShortcutService> m_globalShortcuts;
  std::unique_ptr<LocalModelRegistry> m_localModels;
  std::unique_ptr<AI::Service> m_ai;
  std::unique_ptr<AI::BackgroundQueue> m_aiBackgroundQueue;
  std::unique_ptr<DictationService> m_dictation;
  std::unique_ptr<AiCommandStore> m_aiCommands;
  std::unique_ptr<AI::ToolRegistry> m_tools;
  std::unique_ptr<AI::ConversationStore> m_conversations;
  std::unique_ptr<Notes::Store> m_notes;
  std::unique_ptr<search_index::SearchIndexService> m_searchIndex;
};
