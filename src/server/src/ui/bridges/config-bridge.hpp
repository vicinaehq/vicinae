#pragma once
#include "ui/qml-engine-scope.hpp"
#include "capabilities.hpp"
#include "config/config.hpp"
#include "service-registry.hpp"
#include "services/keybinding/keybinding-service.hpp"
#include <QColor>
#include <QObject>

#ifdef Q_OS_WIN
#include "ui/quick/windows-chrome-attached.hpp"
#endif

class ConfigBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Config)
  QML_SINGLETON

public:
  static ConfigBridge *create(QQmlEngine *engine, QJSEngine *) {
    return QmlEngineScope::get<ConfigBridge>(engine);
  }

private:
  Q_PROPERTY(qreal windowOpacity READ windowOpacity NOTIFY changed)
  Q_PROPERTY(qreal popupOpacity READ popupOpacity NOTIFY changed)
  Q_PROPERTY(qreal surfaceOpacity READ surfaceOpacity NOTIFY changed)
  Q_PROPERTY(qreal popupSurfaceOpacity READ popupSurfaceOpacity NOTIFY changed)
  Q_PROPERTY(int borderWidth READ borderWidth NOTIFY changed)
  Q_PROPERTY(int borderRounding READ borderRounding NOTIFY changed)
  Q_PROPERTY(int shadowSize READ shadowSize NOTIFY changed)
  Q_PROPERTY(int windowWidth READ windowWidth NOTIFY changed)
  Q_PROPERTY(int windowHeight READ windowHeight NOTIFY changed)
  Q_PROPERTY(bool emacsMode READ emacsMode NOTIFY changed)
  Q_PROPERTY(bool wrapNavigation READ wrapNavigation NOTIFY changed)
  Q_PROPERTY(bool clockEnabled READ clockEnabled NOTIFY changed)
  Q_PROPERTY(int clockInterval READ clockInterval NOTIFY changed)
  Q_PROPERTY(QString clockFormat READ clockFormat NOTIFY changed)
  Q_PROPERTY(bool considerPreedit READ considerPreedit NOTIFY changed)
  Q_PROPERTY(bool activateOnSingleClick READ activateOnSingleClick NOTIFY changed)
  Q_PROPERTY(bool blurEnabled READ blurEnabled NOTIFY changed)
  Q_PROPERTY(bool floatingStatusBar READ floatingStatusBar NOTIFY changed)
  Q_PROPERTY(QString windowMaterial READ windowMaterial NOTIFY changed)
  Q_PROPERTY(QString popupMaterial READ popupMaterial NOTIFY changed)

signals:
  void changed();

public:
  // Windows whose surfaces sit on an opaque background (settings) ignore the
  // configured translucency.
  enum SurfaceMode { TranslucentSurfaces, OpaqueSurfaces };

  explicit ConfigBridge(QObject *parent) : ConfigBridge(TranslucentSurfaces, parent) {}

  explicit ConfigBridge(SurfaceMode mode, QObject *parent = nullptr)
      : QObject(parent), m_opaqueSurfaces(mode == OpaqueSurfaces) {
    connect(ServiceRegistry::instance()->config(), &config::Manager::configChanged, this,
            [this] { emit changed(); });
  }

  qreal windowOpacity() const {
    if (m_opaqueSurfaces) return 1.0;
    return cfg().launcherWindow.resolvedOpacity(platform::supports(platform::Capability::LiquidGlass),
                                                platform::supports(platform::Capability::WindowMaterial));
  }

  qreal popupOpacity() const {
    if (m_opaqueSurfaces) return 1.0;
    return cfg().launcherWindow.resolvedPopupOpacity(
        platform::supports(platform::Capability::LiquidGlass),
        platform::supports(platform::Capability::WindowMaterial));
  }

  qreal surfaceOpacity() const {
    if (m_opaqueSurfaces) return 1.0;
    return cfg().launcherWindow.resolvedSurfaceOpacity(
        platform::supports(platform::Capability::LiquidGlass),
        platform::supports(platform::Capability::WindowMaterial));
  }

  qreal popupSurfaceOpacity() const {
    if (m_opaqueSurfaces) return 1.0;
    return cfg().launcherWindow.resolvedPopupSurfaceOpacity(
        platform::supports(platform::Capability::LiquidGlass),
        platform::supports(platform::Capability::WindowMaterial));
  }

  int borderWidth() const {
    auto &csd = cfg().launcherWindow.clientSideDecorations;
    return csd.enabled ? csd.borderWidth : 0;
  }

  int borderRounding() const {
#ifdef Q_OS_WIN
    if (!platform::supports(platform::Capability::CustomWindowRounding)) {
      return WindowsWindowAttached::nativeCornerRadius();
    }
#endif
    const auto &window = cfg().launcherWindow;
    if (platform::supports(platform::Capability::ClientSideDecorations)) {
      return window.clientSideDecorations.enabled ? window.effectiveRounding() : 0;
    }
    return window.effectiveRounding();
  }

  int shadowSize() const {
    auto &csd = cfg().launcherWindow.clientSideDecorations;
    return csd.enabled ? csd.shadowSize : 0;
  }

  int windowWidth() const { return cfg().launcherWindow.size.width; }
  int windowHeight() const { return cfg().launcherWindow.size.height; }
  bool emacsMode() const { return KeyBindingService::getMode(cfg().keybinding) == KeyBindingMode::Emacs; }
  bool considerPreedit() const { return cfg().considerPreedit; }
  bool wrapNavigation() const { return cfg().wrapNavigation; }
  bool clockEnabled() const { return cfg().launcherWindow.clock.enabled; }
  int clockInterval() const { return static_cast<int>(cfg().launcherWindow.clock.interval); }
  // empty when the short time format of the locale applies
  QString clockFormat() const {
    return QString::fromStdString(cfg().launcherWindow.clock.format.value_or(""));
  }
  bool activateOnSingleClick() const { return cfg().activateOnSingleClick; }
  QString windowMaterial() const {
    return QString::fromStdString(
        cfg().launcherWindow.resolvedMaterial(platform::supports(platform::Capability::LiquidGlass),
                                              platform::supports(platform::Capability::WindowMaterial)));
  }
  bool blurEnabled() const { return windowMaterial() != QStringLiteral("none"); }
  QString popupMaterial() const {
    return QString::fromStdString(
        cfg().launcherWindow.resolvedPopupMaterial(platform::supports(platform::Capability::LiquidGlass),
                                                   platform::supports(platform::Capability::WindowMaterial)));
  }
  bool floatingStatusBar() const { return cfg().launcherWindow.floatingStatusBar; }

  Q_INVOKABLE static QColor withAlpha(const QColor &c, qreal alpha) {
    return QColor::fromRgbF(c.redF(), c.greenF(), c.blueF(), alpha);
  }

private:
  static const config::ConfigValue &cfg() { return ServiceRegistry::instance()->config()->value(); }

  const bool m_opaqueSurfaces;
};
