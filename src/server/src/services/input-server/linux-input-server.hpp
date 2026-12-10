#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <QObject>
#include <QPointer>
#include <QProcess>
#include <qlogging.h>
#include "common/common.hpp"
#include "generated/snippet-client.hpp"
#include "keyboard/xkb-layout-resolver.hpp"

class InputServerBus : public QObject, public snippet_gen::AbstractTransport {
  Q_OBJECT

  struct MessageBuffer {
    QByteArray data;
  };

  MessageBuffer m_message;
  QIODevice *m_device = nullptr;
  void send(std::string_view data) override;
  void readyRead();

public:
  InputServerBus(QIODevice *device);

signals:
  void messageReceived(const QByteArray &msg);
};

class LinuxInputServer : public QObject {
  Q_OBJECT

signals:
  void keywordTriggered(std::string trigger) const;
  void undoTriggered(std::string trigger) const;
  void serverReady();

public:
  static constexpr int MAX_RESTART_ATTEMPTS = 5;
  static constexpr int BASE_RESTART_DELAY_MS = 1000;

  // `sessionLayout` may be null, then the input server falls back to xkbcommon's default layout
  explicit LinuxInputServer(Keyboard::XkbLayoutResolver *sessionLayout);

  void setEnabled(bool value);

  void start();
  void stop() { m_process.close(); }

  void registerSnippet(snippet_gen::CreateSnippetRequest payload);
  void unregisterSnippet(std::string_view keyword);

  // XKB layout name used instead of the session keymap, nullopt to follow the session again
  void setLayoutOverride(std::optional<std::string> layout);
  void resetContext();

  void injectExpand(unsigned charsToDelete, unsigned prePasteDelayUs, bool terminal,
                    unsigned cursorLeftMoves);
  void injectUndo(unsigned backspaceCount, const std::string &trigger);
  void injectPaste(bool terminal);
  void setKeyDelay(int us);
  bool supportsKeyInjection() const { return m_supportsInjection; }

  bool isRunning() const { return m_process.state() == QProcess::ProcessState::Running; }

private:
  void syncKeymap();
  std::optional<std::uint32_t> pasteKey() const;
  void handleError();
  void handleCrash();

  QProcess m_process;
  InputServerBus m_bus;
  snippet_gen::RpcTransport m_rpc;
  snippet_gen::Client m_client;
  QPointer<Keyboard::XkbLayoutResolver> m_sessionLayout;
  std::optional<std::string> m_layoutOverride;
  bool m_supportsInjection = false;
  std::optional<bool> m_enabled;
  int m_crashCount = 0;
};
