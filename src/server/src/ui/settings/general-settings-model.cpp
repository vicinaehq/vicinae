#include "ui/settings/general-settings-model.hpp"
#include "capabilities.hpp"
#include "config/config.hpp"
#include "ui/views/view-utils.hpp"
#include "service-registry.hpp"
#include "theme/theme.hpp"
#include "theme/theme-file.hpp"
#include "favicon/favicon-service.hpp"
#include "services/font-service/font-service.hpp"
#include "services/calendar/calendar-service.hpp"
#include "services/input-source/input-source-service.hpp"
#include <algorithm>
#ifdef Q_OS_LINUX
#include "internal/icon-theme-db/icon-theme-db.hpp"
#endif
#include <array>
#include <QDirIterator>
#include <QGuiApplication>
#include <QIcon>
#include <QLocale>

GeneralSettingsModel::GeneralSettingsModel(QObject *parent) : QObject(parent) {
  m_windowMaterialModel.setSections(windowMaterialItems());
  m_fontModel.setSections(fontItems());
  m_faviconServiceModel.setSections(faviconServiceItems());
  m_keybindingSchemeModel.setSections(keybindingSchemeItems());
  m_languageModel.setSections(languageItems());
  m_popToRootModel.setSections(popToRootItems());
  refreshDynamicModels();

  connect(ServiceRegistry::instance()->config(), &config::Manager::configChanged, this, [this]() {
    refreshDynamicModels();
    emit configChanged();
  });

  if (auto *cal = ServiceRegistry::instance()->calendarService()) {
    connect(cal, &CalendarService::eventsChanged, this, &GeneralSettingsModel::configChanged);
  }
}

void GeneralSettingsModel::refreshDynamicModels() {
  if (auto items = themeItems(); items != m_themeItems) {
    m_themeItems = items;
    m_themeModel.setSections(items);
  }
  if (auto items = iconThemeItems(); items != m_iconThemeItems) {
    m_iconThemeItems = items;
    m_iconThemeModel.setSections(items);
  }
  if (platform::supports(platform::Capability::InputSourceSwitching)) {
    if (auto items = inputSourceItems(); items != m_inputSourceItems) {
      m_inputSourceItems = items;
      m_inputSourceModel.setSections(items);
    }
  }
}

const config::ConfigValue &GeneralSettingsModel::cfg() const {
  return ServiceRegistry::instance()->config()->value();
}

config::Manager &GeneralSettingsModel::cfgManager() const { return *ServiceRegistry::instance()->config(); }

bool GeneralSettingsModel::searchFilesInRoot() const { return cfg().searchFilesInRoot; }
void GeneralSettingsModel::setSearchFilesInRoot(bool v) {
  cfgManager().mergeWithUser({.searchFilesInRoot = v});
}

bool GeneralSettingsModel::closeOnFocusLoss() const { return cfg().closeOnFocusLoss; }
void GeneralSettingsModel::setCloseOnFocusLoss(bool v) {
  cfgManager().mergeWithUser({.closeOnFocusLoss = v});
}

bool GeneralSettingsModel::closeOnEscape() const { return cfg().escapeKeyBehavior == "close_window"; }
void GeneralSettingsModel::setCloseOnEscape(bool v) {
  cfgManager().mergeWithUser({.escapeKeyBehavior = v ? std::string{"close_window"} : std::string{}});
}

bool GeneralSettingsModel::considerPreedit() const { return cfg().considerPreedit; }
void GeneralSettingsModel::setConsiderPreedit(bool v) { cfgManager().mergeWithUser({.considerPreedit = v}); }

bool GeneralSettingsModel::popOnBackspace() const { return cfg().popOnBackspace; }
void GeneralSettingsModel::setPopOnBackspace(bool v) { cfgManager().mergeWithUser({.popOnBackspace = v}); }

bool GeneralSettingsModel::activateOnSingleClick() const { return cfg().activateOnSingleClick; }
void GeneralSettingsModel::setActivateOnSingleClick(bool v) {
  cfgManager().mergeWithUser({.activateOnSingleClick = v});
}

bool GeneralSettingsModel::wrapNavigation() const { return cfg().wrapNavigation; }
void GeneralSettingsModel::setWrapNavigation(bool v) { cfgManager().mergeWithUser({.wrapNavigation = v}); }

bool GeneralSettingsModel::encryptSensitiveData() const { return cfg().encryptSensitiveData; }
void GeneralSettingsModel::setEncryptSensitiveData(bool v) {
  cfgManager().mergeWithUser({.encryptSensitiveData = v});
}

bool GeneralSettingsModel::telemetrySystemInfo() const { return cfg().telemetry.systemInfo; }
void GeneralSettingsModel::setTelemetrySystemInfo(bool v) {
  cfgManager().mergeWithUser({.telemetry = config::Partial<config::TelemetryConfig>{.systemInfo = v}});
}

bool GeneralSettingsModel::layerShellEnabled() const { return cfg().launcherWindow.layerShell.enabled; }
void GeneralSettingsModel::setLayerShellEnabled(bool v) {
  cfgManager().mergeWithUser({.launcherWindow = config::Partial<config::WindowConfig>{
                                  .layerShell = config::Partial<config::LayerShellConfig>{.enabled = v}}});
}

bool GeneralSettingsModel::clientSideDecorations() const {
  return cfg().launcherWindow.clientSideDecorations.enabled;
}
void GeneralSettingsModel::setClientSideDecorations(bool v) {
  cfgManager().mergeWithUser(
      {.launcherWindow = config::Partial<config::WindowConfig>{
           .clientSideDecorations = config::Partial<config::WindowCSD>{.enabled = v}}});
}

QString GeneralSettingsModel::rounding() const {
  return QString::number(cfg().launcherWindow.effectiveRounding());
}
void GeneralSettingsModel::setRounding(const QString &v) {
  bool ok = false;
  int val = v.toInt(&ok);
  if (ok)
    cfgManager().mergeWithUser({.launcherWindow = config::Partial<config::WindowConfig>{.rounding = val}});
}

QString GeneralSettingsModel::csdBorderWidth() const {
  return QString::number(cfg().launcherWindow.clientSideDecorations.borderWidth);
}
void GeneralSettingsModel::setCsdBorderWidth(const QString &v) {
  bool ok = false;
  int val = v.toInt(&ok);
  if (ok)
    cfgManager().mergeWithUser(
        {.launcherWindow = config::Partial<config::WindowConfig>{
             .clientSideDecorations = config::Partial<config::WindowCSD>{.borderWidth = val}}});
}

QString GeneralSettingsModel::csdShadowSize() const {
  return QString::number(cfg().launcherWindow.clientSideDecorations.shadowSize);
}
void GeneralSettingsModel::setCsdShadowSize(const QString &v) {
  bool ok = false;
  int val = v.toInt(&ok);
  if (ok)
    cfgManager().mergeWithUser(
        {.launcherWindow = config::Partial<config::WindowConfig>{
             .clientSideDecorations = config::Partial<config::WindowCSD>{.shadowSize = val}}});
}

bool GeneralSettingsModel::compactMode() const { return cfg().launcherWindow.compactMode.enabled; }
void GeneralSettingsModel::setCompactMode(bool v) {
  cfgManager().mergeWithUser({.launcherWindow = config::Partial<config::WindowConfig>{
                                  .compactMode = config::Partial<config::WindowCompactMode>{.enabled = v}}});
}

bool GeneralSettingsModel::floatingStatusBar() const { return cfg().launcherWindow.floatingStatusBar; }
void GeneralSettingsModel::setFloatingStatusBar(bool v) {
  cfgManager().mergeWithUser(
      {.launcherWindow = config::Partial<config::WindowConfig>{.floatingStatusBar = v}});
}

bool GeneralSettingsModel::dimBackground() const { return cfg().launcherWindow.dimBackground; }
void GeneralSettingsModel::setDimBackground(bool v) {
  cfgManager().mergeWithUser({.launcherWindow = config::Partial<config::WindowConfig>{.dimBackground = v}});
}

bool GeneralSettingsModel::inputServerEnabled() const { return cfg().inputServer.enabled; }

void GeneralSettingsModel::setInputServerEnabled(bool v) {
  cfgManager().mergeWithUser({.inputServer = config::Partial<config::InputServer>{.enabled = v}});
}

bool GeneralSettingsModel::trayEnabled() const { return cfg().tray.enabled; }

void GeneralSettingsModel::setTrayEnabled(bool v) {
  cfgManager().mergeWithUser({.tray = config::Partial<config::Tray>{.enabled = v}});
}

bool GeneralSettingsModel::showUpdateNotice() const { return cfg().updates.showNotice; }

void GeneralSettingsModel::setShowUpdateNotice(bool v) {
  cfgManager().mergeWithUser({.updates = config::Partial<config::Updates>{.showNotice = v}});
}

bool GeneralSettingsModel::calendarSupported() const {
  auto *cal = ServiceRegistry::instance()->calendarService();
  return cal && cal->isSupported();
}

bool GeneralSettingsModel::calendarHasPermission() const {
  auto *cal = ServiceRegistry::instance()->calendarService();
  return cal && cal->hasPermission();
}

void GeneralSettingsModel::openCalendarPermissions() {
  if (auto *cal = ServiceRegistry::instance()->calendarService()) { cal->openPermissionSettings(); }
}

bool GeneralSettingsModel::calendarShowInRoot() const { return cfg().calendar.showInRoot; }

void GeneralSettingsModel::setCalendarShowInRoot(bool v) {
  cfgManager().mergeWithUser({.calendar = config::Partial<config::Calendar>{.showInRoot = v}});
}

QString GeneralSettingsModel::calendarMaxEvents() const { return QString::number(cfg().calendar.maxEvents); }

void GeneralSettingsModel::setCalendarMaxEvents(const QString &v) {
  bool ok = false;
  const int n = v.trimmed().toInt(&ok);
  if (!ok) {
    emit configChanged();
    return;
  }
  const int clamped = std::clamp(n, 1, 20);
  cfgManager().mergeWithUser({.calendar = config::Partial<config::Calendar>{.maxEvents = clamped}});
  if (clamped != n) emit configChanged();
}

bool GeneralSettingsModel::calendarHideAllDay() const { return cfg().calendar.hideAllDay; }

void GeneralSettingsModel::setCalendarHideAllDay(bool v) {
  cfgManager().mergeWithUser({.calendar = config::Partial<config::Calendar>{.hideAllDay = v}});
}

QString GeneralSettingsModel::calendarExcludedCalendars() const {
  QStringList list;
  for (const auto &name : cfg().calendar.excludedCalendars) {
    list.push_back(QString::fromStdString(name));
  }
  return list.join(QStringLiteral(", "));
}

void GeneralSettingsModel::setCalendarExcludedCalendars(const QString &v) {
  std::vector<std::string> excluded;
  for (const auto &part : v.split(',', Qt::SkipEmptyParts)) {
    const QString trimmed = part.trimmed();
    if (!trimmed.isEmpty()) excluded.push_back(trimmed.toStdString());
  }
  cfgManager().mergeWithUser(
      {.calendar = config::Partial<config::Calendar>{.excludedCalendars = std::move(excluded)}});
}

QString GeneralSettingsModel::windowOpacity() const {
  return QString::number(
      cfg().launcherWindow.resolvedOpacity(platform::supports(platform::Capability::LiquidGlass),
                                           platform::supports(platform::Capability::WindowMaterial)));
}
void GeneralSettingsModel::setWindowOpacity(const QString &v) {
  bool ok = false;
  float val = v.toFloat(&ok);
  if (ok)
    cfgManager().mergeWithUser({.launcherWindow = config::Partial<config::WindowConfig>{.opacity = val}});
}

bool GeneralSettingsModel::nativeTextRendering() const { return cfg().font.rendering != "qt"; }
void GeneralSettingsModel::setNativeTextRendering(bool v) {
  cfgManager().mergeWithUser({.font = config::Partial<config::FontConfig>{.rendering = v ? "native" : "qt"}});
}

QString GeneralSettingsModel::fontSize() const { return QString::number(cfg().font.normal.size); }
void GeneralSettingsModel::setFontSize(const QString &v) {
  bool ok = false;
  float val = v.toFloat(&ok);
  if (ok) cfgManager().mergeWithUser({.font = config::Partial<config::FontConfig>{.normal{.size = val}}});
}

using qml::makeDropdownItem;

static QVariantList wrapSection(const QString &title, const QVariantList &items) {
  QVariantMap section;
  section[QStringLiteral("title")] = title;
  section[QStringLiteral("items")] = items;
  return {section};
}

QVariantList GeneralSettingsModel::windowMaterialItems() const {
  QVariantList items;
#ifdef Q_OS_MACOS
  items.append(makeDropdownItem(QStringLiteral("auto"), tr("Automatic")));
#endif
  items.append(makeDropdownItem(QStringLiteral("none"), tr("None")));
  items.append(makeDropdownItem(QStringLiteral("blur"), tr("Blurred")));
  if (platform::supports(platform::Capability::LiquidGlass))
    items.append(makeDropdownItem(QStringLiteral("liquid_glass"), tr("Liquid Glass")));
  return wrapSection(tr("Window material"), items);
}

QVariant GeneralSettingsModel::currentWindowMaterial() const {
#ifdef Q_OS_MACOS
  if (cfg().launcherWindow.material == "auto")
    return makeDropdownItem(QStringLiteral("auto"), tr("Automatic"));
#endif
  auto id = QString::fromStdString(
      cfg().launcherWindow.resolvedMaterial(platform::supports(platform::Capability::LiquidGlass),
                                            platform::supports(platform::Capability::WindowMaterial)));
  QString name = id == "liquid_glass" ? tr("Liquid Glass") : id == "none" ? tr("None") : tr("Blurred");
  return makeDropdownItem(id, name);
}

void GeneralSettingsModel::selectWindowMaterial(const QString &id) {
  cfgManager().mergeWithUser(
      {.launcherWindow = config::Partial<config::WindowConfig>{.material = id.toStdString()}});
}

QVariantList GeneralSettingsModel::themeItems() const {
  QVariantList items;
  for (const auto &theme : ThemeService::instance().themes()) {
    auto iconUrl = theme->icon() ? ImageURL::local(QString::fromStdString(theme->icon()->string()))
                                 : ImageURL::builtin(BuiltinIcon::Vicinae);
    items.append(makeDropdownItem(theme->id(), theme->name(), qml::imageSourceFor(iconUrl)));
  }
  return wrapSection(tr("Themes"), items);
}

QVariant GeneralSettingsModel::currentTheme() const {
  auto id = QString::fromStdString(cfg().systemTheme().name);
  auto *theme = ThemeService::instance().findTheme(id);
  if (!theme) return makeDropdownItem(id, id);
  auto iconUrl = theme->icon() ? ImageURL::local(QString::fromStdString(theme->icon()->string()))
                               : ImageURL::builtin(BuiltinIcon::Vicinae);
  return makeDropdownItem(id, theme->name(), qml::imageSourceFor(iconUrl));
}

QVariantList GeneralSettingsModel::fontItems() const {
  QVariantList items;
  for (const auto &family : ServiceRegistry::instance()->fontService()->families()) {
    items.append(makeDropdownItem(family, family));
  }
  return wrapSection(tr("Fonts"), items);
}

QVariant GeneralSettingsModel::currentFont() const {
  auto &family = cfg().font.normal.family;
  auto name = family == "auto" ? QGuiApplication::font().family() : QString::fromStdString(family);
  return makeDropdownItem(name, name);
}

QVariantList GeneralSettingsModel::iconThemeItems() const {
  QVariantList items;
#ifdef Q_OS_LINUX
  IconThemeDatabase const db;
  for (const auto &theme : db.themes()) {
    items.append(makeDropdownItem(theme.name, theme.name));
  }
#endif
  return wrapSection(tr("Icon Themes"), items);
}

QVariant GeneralSettingsModel::currentIconTheme() const {
  auto &ith = cfg().systemTheme().iconTheme;
  auto name = ith == "auto" ? QIcon::themeName() : QString::fromStdString(ith);
  return makeDropdownItem(name, name);
}

QVariantList GeneralSettingsModel::faviconServiceItems() const {
  QVariantList items;
  for (const auto &svc : FaviconService::providers()) {
    auto iconSource = qml::imageSourceFor(svc.icon);
    items.append(makeDropdownItem(svc.id, svc.name, iconSource));
  }
  return wrapSection(tr("Favicon Services"), items);
}

QVariant GeneralSettingsModel::currentFaviconService() const {
  auto id = QString::fromStdString(cfg().faviconService);
  for (const auto &svc : FaviconService::providers()) {
    if (svc.id == id) return makeDropdownItem(id, svc.name);
  }
  return makeDropdownItem(id, id);
}

QVariantList GeneralSettingsModel::keybindingSchemeItems() const {
  QVariantList items;
  items.append(makeDropdownItem(QStringLiteral("default"), tr("Default")));
  items.append(makeDropdownItem(QStringLiteral("vim"), QStringLiteral("Vim")));
  items.append(makeDropdownItem(QStringLiteral("emacs"), QStringLiteral("Emacs")));
  return wrapSection(tr("Keybinding Schemes"), items);
}

QVariant GeneralSettingsModel::currentKeybindingScheme() const {
  auto id = QString::fromStdString(cfg().keybinding);
  if (id == "vim") return makeDropdownItem(id, QStringLiteral("Vim"));
  if (id == "emacs") return makeDropdownItem(id, QStringLiteral("Emacs"));
  return makeDropdownItem(id, tr("Default"));
}

void GeneralSettingsModel::selectTheme(const QString &id) {
  cfgManager().mergeThemeConfig({.name = id.toStdString()});
}

void GeneralSettingsModel::selectFont(const QString &id) {
  cfgManager().mergeWithUser(
      {.font = config::Partial<config::FontConfig>{.normal = {.family = id.toStdString()}}});
}

void GeneralSettingsModel::selectIconTheme(const QString &id) {
  cfgManager().mergeThemeConfig({.iconTheme = id.toStdString()});
}

void GeneralSettingsModel::selectFaviconService(const QString &id) {
  cfgManager().mergeWithUser({.faviconService = id.toStdString()});
}

void GeneralSettingsModel::selectKeybindingScheme(const QString &id) {
  cfgManager().mergeWithUser({.keybinding = id.toStdString()});
}

static QString languageDisplayName(const QString &code) {
  QString name = QLocale(code).nativeLanguageName();
  if (name.isEmpty()) return code;
  name[0] = name.at(0).toUpper();
  return name;
}

QVariantList GeneralSettingsModel::languageItems() const {
  QStringList codes;
  QDirIterator it(QStringLiteral(":/i18n"), {QStringLiteral("vicinae_*.qm")});
  while (it.hasNext()) {
    it.next();
    codes.append(it.fileInfo().baseName().sliced(QStringLiteral("vicinae_").size()));
  }
  codes.sort();

  QVariantList items;
  items.append(makeDropdownItem(QStringLiteral("system"), tr("System default")));
  for (const auto &code : codes) {
    items.append(makeDropdownItem(code, languageDisplayName(code)));
  }
  return wrapSection(tr("Languages"), items);
}

QVariant GeneralSettingsModel::currentLanguage() const {
  const auto &language = cfg().language;
  if (!language || *language == "system") {
    return makeDropdownItem(QStringLiteral("system"), tr("System default"));
  }
  auto code = QString::fromStdString(*language);
  return makeDropdownItem(code, languageDisplayName(code));
}

void GeneralSettingsModel::selectLanguage(const QString &id) {
  cfgManager().updateUser([&](config::Partial<config::ConfigValue> &value) {
    if (id == QStringLiteral("system")) {
      value.language = "system";
    } else {
      value.language = id.toStdString();
    }
  });
}

static constexpr auto POP_TO_ROOT_TIMEOUTS = std::to_array({5, 15, 30, 60, 90});
static constexpr QLatin1StringView POP_TO_ROOT_IMMEDIATE = QLatin1StringView("immediate");
static constexpr QLatin1StringView POP_TO_ROOT_NEVER = QLatin1StringView("never");

static QVariant popToRootTimeoutItem(int secs) {
  return makeDropdownItem(QString::number(secs), GeneralSettingsModel::tr("After %n seconds", nullptr, secs));
}

QVariantList GeneralSettingsModel::popToRootItems() const {
  QVariantList items;
  items.reserve(POP_TO_ROOT_TIMEOUTS.size() + 2);
  items.append(makeDropdownItem(POP_TO_ROOT_IMMEDIATE, tr("Immediately")));
  for (int const secs : POP_TO_ROOT_TIMEOUTS) {
    items.append(popToRootTimeoutItem(secs));
  }
  items.append(makeDropdownItem(POP_TO_ROOT_NEVER, tr("Never")));
  return wrapSection(tr("Pop to root"), items);
}

QVariant GeneralSettingsModel::currentPopToRoot() const {
  if (cfg().popToRootOnClose) return makeDropdownItem(POP_TO_ROOT_IMMEDIATE, tr("Immediately"));
  if (auto timeout = cfg().popToRootTimeout) return popToRootTimeoutItem(*timeout);
  return makeDropdownItem(POP_TO_ROOT_NEVER, tr("Never"));
}

void GeneralSettingsModel::selectPopToRoot(const QString &id) {
  cfgManager().updateUser([&](config::Partial<config::ConfigValue> &value) {
    bool ok = false;
    int const secs = id.toInt(&ok);
    value.popToRootOnClose = id == POP_TO_ROOT_IMMEDIATE;
    value.popToRootTimeout = ok ? std::optional{secs} : std::nullopt;
  });
}

QString GeneralSettingsModel::toggleShortcut() const {
  return QString::fromStdString(cfg().globalShortcuts.toggle.value_or(""));
}

void GeneralSettingsModel::setToggleShortcut(const QString &shortcut) {
  cfgManager().mergeWithUser(
      {.globalShortcuts = config::Partial<config::GlobalShortcuts>{.toggle = shortcut.toStdString()}});
}

bool GeneralSettingsModel::hasInputSourceOnOpen() const {
  const auto &target = cfg().inputSourceOnOpen;
  return !target.empty() && target != InputSourceService::NONE;
}

bool GeneralSettingsModel::restoreInputSourceOnClose() const { return cfg().restoreInputSourceOnClose; }

void GeneralSettingsModel::setRestoreInputSourceOnClose(bool v) {
  cfgManager().mergeWithUser({.restoreInputSourceOnClose = v});
}

QVariantList GeneralSettingsModel::inputSourceItems() const {
  QVariantList items;
  items.append(makeDropdownItem(QString::fromUtf8(InputSourceService::NONE), tr("None")));
  items.append(makeDropdownItem(QString::fromUtf8(InputSourceService::ASCII), tr("System ASCII")));
  for (const auto &src : ServiceRegistry::instance()->inputSource()->sources()) {
    items.append(makeDropdownItem(QString::fromStdString(src.id), QString::fromStdString(src.name)));
  }
  return wrapSection(tr("Input Sources"), items);
}

QVariant GeneralSettingsModel::currentInputSource() const {
  if (!hasInputSourceOnOpen()) {
    return makeDropdownItem(QString::fromUtf8(InputSourceService::NONE), tr("None"));
  }

  const auto &target = cfg().inputSourceOnOpen;
  if (target == InputSourceService::ASCII) {
    return makeDropdownItem(QString::fromUtf8(InputSourceService::ASCII), tr("System ASCII"));
  }
  for (const auto &src : ServiceRegistry::instance()->inputSource()->sources()) {
    if (src.id == target) {
      return makeDropdownItem(QString::fromStdString(src.id), QString::fromStdString(src.name));
    }
  }
  const QString targetId = QString::fromStdString(target);
  return makeDropdownItem(targetId, targetId);
}

void GeneralSettingsModel::selectInputSource(const QString &id) {
  cfgManager().updateUser([&](config::Partial<config::ConfigValue> &value) {
    value.inputSourceOnOpen = id.isEmpty() ? std::string{InputSourceService::NONE} : id.toStdString();
  });
}
