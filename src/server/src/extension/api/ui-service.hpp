#pragma once
#include "extension/model/model-deser.hpp"
#include "extension/extension-command.hpp"
#include "extension/render-tree.hpp"
#include "extension/api/tsapi-image.hpp"
#include "generated/tsapi.hpp"
#include "glaze-qt.hpp"
#include "navigation-controller.hpp"
#include "extension/views/extension-view-host.hpp"
#include "services/desktop-notification/desktop-notification-client.hpp"
#include "services/selection/abstract-selection-service.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/alert/alert.hpp"
#include "ui/image/image-renderer.hpp"
#include "vicinae.hpp"
#include <QClipboard>
#include <QGuiApplication>
#include <QBuffer>
#include <QCryptographicHash>
#include <QSaveFile>
#include <filesystem>
#include <system_error>
#include <QtConcurrent/QtConcurrent>
#include <qfuturewatcher.h>
#include <qlogging.h>
#include <queue>

class ExtUIService : public tsapi::AbstractUI {
  Q_OBJECT

  using Void = tsapi::Result<void>;
  using HeadlessRenderCallback = std::function<void(const RenderModel &)>;

  struct ViewEntry {
    BaseView *baseView;
    std::function<void(const RenderModel &)> renderFn;
  };

public:
  ExtUIService(tsapi::RpcTransport &transport, NavigationController *navigation,
               const std::shared_ptr<ExtensionCommand> &command, tsapi::AbstractEventCore *eventCore,
               ToastService &toast, AbstractSelectionService &selection, QObject *parent = nullptr)
      : AbstractUI(transport), m_navigation(navigation), m_command(command), m_eventCore(eventCore),
        m_toast(toast), m_selection(selection) {
    connect(&m_modelWatcher, &QFutureWatcher<ParsedRenderData>::finished, this, &ExtUIService::modelCreated);
    connect(navigation, &NavigationController::viewPoped, this, &ExtUIService::handleViewPoped);
  }

  void setSubtitleOverride(const std::optional<QString> &subtitle) {
    m_command->setSubtitleOverride(subtitle);
  }

  void setHeadlessRenderSink(HeadlessRenderCallback sink) { m_headlessSink = std::move(sink); }

  void stopHeadless() {
    m_stopped = true;
    m_headlessSink = nullptr;
    m_renderQueue = {};
    m_views.clear();
  }

  void notifyHandler(const std::string &handler, const QJsonArray &args) {
    m_eventCore->emithandlerActivated(handler, qJsonValueToGlazeGeneric(args).get_array());
  }

  Void::Future render(std::string json) override {
    if (m_stopped) return Void::ok();
    m_renderQueue.push(std::move(json));
    processNextRender();
    return Void::ok();
  }

  Void::Future showToast(std::string id, std::string title, std::string message,
                         tsapi::ToastStyle style) override {
    if (m_headlessSink) return Void::ok();
    // like raycast, fall back to a HUD as nobody would see the toast
    if (!m_navigation->isWindowOpened()) {
      m_navigation->showHud(QString::fromStdString(title));
      return Void::ok();
    }

    m_toast.setToast(QString::fromStdString(title), mapToastStyle(style), QString::fromStdString(message));
    return Void::ok();
  }

  Void::Future updateToast(std::string id, std::string title) override { return Void::ok(); }

  Void::Future hideToast(std::string id) override {
    if (m_headlessSink) return Void::ok();
    m_toast.clear();
    return Void::ok();
  }

  Void::Future showHud(std::string text, bool clear_root, tsapi::PopToRootType popToRoot) override {
    if (m_headlessSink) return Void::ok();
    m_navigation->closeWindow({
        .popToRootType = mapPopToRoot(popToRoot),
        .clearRootSearch = clear_root,
    });
    m_navigation->showHud(QString::fromStdString(text));
    return Void::ok();
  }

  Void::Future closeMainWindow(bool clearRoot, tsapi::PopToRootType popToRoot) override {
    if (m_headlessSink) return Void::ok();
    using namespace std::chrono_literals;
    m_navigation->closeWindow({.popToRootType = mapPopToRoot(popToRoot), .clearRootSearch = clearRoot}, 50ms);
    return Void::ok();
  }

  Void::Future popToRoot(bool clearSearchBar) override {
    if (m_headlessSink) return Void::ok();
    m_navigation->popToRoot({.clearSearch = clearSearchBar});
    return Void::ok();
  }

  tsapi::Result<bool>::Future confirmAlert(tsapi::ConfirmAlertPayload payload) override {
    if (m_headlessSink || m_stopped) return tsapi::Result<bool>::ok(false);
    auto alert = new CallbackAlertWidget;
    auto promise = std::make_shared<QPromise<tsapi::Result<bool>::Type>>();
    auto future = promise->future();

    promise->start();
    alert->setTitle(QString::fromStdString(payload.title));
    alert->setMessage(QString::fromStdString(payload.description));
    alert->setConfirmText(QString::fromStdString(payload.primaryAction.title), SemanticColor::Red);
    alert->setCancelText(QString::fromStdString(payload.dismissAction.title), SemanticColor::Foreground);

    if (payload.icon) {
      ImageURL url = TsapiImage::parse(*payload.icon);
      if (url.isBuiltin()) { url.setFill(SemanticColor::Red); }
      alert->setIcon(url);
    }

    alert->setCallback([promise](bool value) mutable {
      promise->addResult(tsapi::Result<bool>::Type{value});
      promise->finish();
    });

    m_navigation->setDialog(alert);

    return future;
  }

  Void::Future pushView() override {
    const bool isRootView = m_views.empty();
    if (m_headlessSink) {
      auto sink = isRootView ? m_headlessSink : HeadlessRenderCallback{[](const RenderModel &) {}};
      m_views.emplace_back(ViewEntry{nullptr, std::move(sink)});
      QTimer::singleShot(0, this, [this]() { emitviewPushed(); });
      return Void::ok();
    }

    auto notifyFn = makeNotifyFn();
    auto *host = new ExtensionViewHost(notifyFn);
    host->setIsRootView(isRootView);
    connect(host, &ExtensionViewHost::deferredRequested, this,
            [this](const std::vector<std::string> &mount, const std::vector<std::string> &release) {
              emitdeferredRequested(mount, release);
            });

    m_navigation->pushView(host);
    m_navigation->setNavigationTitle(m_command->name());
    m_navigation->setNavigationIcon(m_command->iconUrl());

    m_views.emplace_back(ViewEntry{host, [host](const RenderModel &m) { host->render(m); }});

    QTimer::singleShot(0, this, [this]() { emitviewPushed(); });

    return Void::ok();
  }

  Void::Future popView() override {
    if (m_headlessSink) {
      if (m_views.size() > 1) {
        m_views.pop_back();
        emitviewPoped();
      }
      return Void::ok();
    }
    m_navigation->popCurrentView();
    return Void::ok();
  }

  Void::Future setSearchText(std::string text) override {
    if (m_headlessSink) return Void::ok();
    m_navigation->setSearchText(QString::fromStdString(text));
    return Void::ok();
  }

  tsapi::Result<std::string>::Future getSelectedText() override {
    using Result = tsapi::Result<std::string>;

    return m_selection.selectedText().then(this, [](AbstractSelectionService::Result result) -> Result::Type {
      if (!result) return std::unexpected(result.error().toStdString());
      return result->toStdString();
    });
  }

  tsapi::Result<void>::Future sendDesktopNotification(tsapi::DesktopNotificationPayload data) override {
    if (m_headlessSink || m_stopped) return Void::ok();
    QString title = QString::fromStdString(data.title);
    QString body = QString::fromStdString(data.body);
    auto urgency = mapNotificationUrgency(data.urgency);

    if (!data.icon) {
      m_notificationClient.provider()->send({title, body, std::nullopt, urgency});
      return Void::ok();
    }

    ImageURL iconUrl = TsapiImage::parse(*data.icon);

    auto promise = std::make_shared<QPromise<Void::Type>>();
    auto future = promise->future();
    promise->start();

    auto renderFuture = ImageRendering::renderFirstFrame(iconUrl, QSize(128, 128));
    auto *watcher = new QFutureWatcher<QImage>(this);
    connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher, promise, title, body, urgency]() {
      QImage image = watcher->result();
      const auto iconPath = image.isNull() ? std::nullopt : cacheNotificationIcon(image);
      m_notificationClient.provider()->send({title, body, iconPath, urgency});
      promise->addResult(Void::Type{});
      promise->finish();
      watcher->deleteLater();
    });
    watcher->setFuture(renderFuture);

    return future;
  }

private slots:
  void modelCreated() {
    m_renderInFlight = false;
    if (m_stopped) return;
    auto models = m_modelWatcher.result();

    for (size_t i = 0; i < models.items.size() && i < m_views.size(); ++i) {
      const auto &model = models.items[i];
      const auto renderFn = m_views[i].renderFn;
      if (model.dirty && renderFn) renderFn(model.root);
      if (m_stopped) return;
    }

    processNextRender();
  }

  void handleViewPoped(const BaseView *view) {
    auto it =
        std::ranges::find_if(m_views, [view](const ViewEntry &entry) { return entry.baseView == view; });

    if (it == m_views.end()) return;
    if (m_views.size() > 1) { emitviewPoped(); }

    m_views.pop_back();
  }

private:
  void processNextRender() {
    if (m_stopped || m_renderInFlight || m_renderQueue.empty()) return;

    auto json = std::move(m_renderQueue.front());
    m_renderQueue.pop();

    m_renderInFlight = true;

    m_modelWatcher.setFuture(
        QtConcurrent::run([tree = m_renderTree, batch = std::move(json)]() -> ParsedRenderData {
          const auto views = tree->apply(batch);
          return views ? parseRenderViews(*tree, *views) : ParsedRenderData{};
        }));
  }

  ExtensionActionPanelBuilder::NotifyFn makeNotifyFn() {
    return [this](const QString &handler, const QJsonArray &args) {
      m_eventCore->emithandlerActivated(handler.toStdString(), qJsonValueToGlazeGeneric(args).get_array());
    };
  }

  static PopToRootType mapPopToRoot(tsapi::PopToRootType type) {
    switch (type) {
    case tsapi::PopToRootType::Immediate:
      return PopToRootType::Immediate;
    case tsapi::PopToRootType::Suspended:
      return PopToRootType::Suspended;
    default:
      return PopToRootType::Default;
    }
  }

  // notification servers read the icon whenever they want, so it has to outlive the command
  static std::optional<QString> cacheNotificationIcon(const QImage &image) {
    QByteArray png;
    QBuffer buffer(&png);
    if (!buffer.open(QIODevice::WriteOnly) || !image.save(&buffer, "PNG")) return std::nullopt;

    const auto hash = QCryptographicHash::hash(png, QCryptographicHash::Sha256).toHex().toStdString();
    const auto dir = Omnicast::cacheDir() / "notification-icons";
    const auto path = dir / (hash + ".png");
    const auto qpath = QString::fromStdString(path.string());

    std::error_code ec;
    if (std::filesystem::exists(path, ec)) return qpath;
    std::filesystem::create_directories(dir, ec);

    QSaveFile file(qpath);
    if (!file.open(QIODevice::WriteOnly) || file.write(png) != png.size() || !file.commit()) {
      qWarning() << "Failed to write notification icon to" << qpath;
      return std::nullopt;
    }
    return qpath;
  }

  static AbstractDesktopNotificationClient::Urgency
  mapNotificationUrgency(tsapi::NotificationUrgency urgency) {
    using Urgency = AbstractDesktopNotificationClient::Urgency;
    switch (urgency) {
    case tsapi::NotificationUrgency::Low:
      return Urgency::Low;
    case tsapi::NotificationUrgency::High:
      return Urgency::High;
    default:
      return Urgency::Normal;
    }
  }

  static ToastStyle mapToastStyle(tsapi::ToastStyle style) {
    switch (style) {
    case tsapi::ToastStyle::Success:
      return ToastStyle::Success;
    case tsapi::ToastStyle::Info:
      return ToastStyle::Info;
    case tsapi::ToastStyle::Warning:
      return ToastStyle::Warning;
    case tsapi::ToastStyle::Error:
      return ToastStyle::Danger;
    case tsapi::ToastStyle::Dynamic:
      return ToastStyle::Dynamic;
    default:
      return ToastStyle::Success;
    }
  }

  std::vector<ViewEntry> m_views;
  HeadlessRenderCallback m_headlessSink;
  std::queue<std::string> m_renderQueue;
  // only touched by the task that parses a render, and a single one of those runs at a time
  std::shared_ptr<RenderTree> m_renderTree = std::make_shared<RenderTree>();
  QFutureWatcher<ParsedRenderData> m_modelWatcher;
  // a parsed render is only done once applied: the watcher stops running before modelCreated is called,
  // and giving it a new future in between would discard the result
  bool m_renderInFlight = false;
  bool m_stopped = false;
  NavigationController *m_navigation;
  std::shared_ptr<ExtensionCommand> m_command;
  tsapi::AbstractEventCore *m_eventCore;
  ToastService &m_toast;
  AbstractSelectionService &m_selection;
  DesktopNotificationClient m_notificationClient;
};
