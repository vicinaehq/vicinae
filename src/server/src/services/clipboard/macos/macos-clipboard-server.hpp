#pragma once

#include "services/clipboard/clipboard-server.hpp"
#include <QTimer>

class MacosClipboardServer : public AbstractClipboardServer {
  Q_OBJECT

public:
  MacosClipboardServer();
  ~MacosClipboardServer() override;

  bool start() override;
  bool stop() override;
  bool isActivatable() const override;
  bool isAlive() const override;
  QString id() const override;
  bool snapshotClipboard() override;
  bool hasSnapshot() const override;
  bool restoreSnapshot() override;

private:
  static constexpr int POLL_INTERVAL_MS = 500;

  struct PasteboardInfo {
    bool drop = false;
    std::optional<QString> sourceApp;
  };

  struct PasteboardFlavor {
    QString type;
    QByteArray data;
  };

  struct PasteboardSnapshot {
    std::vector<std::vector<PasteboardFlavor>> items;
    long long writtenChangeCount = -1;
  };

  bool writeClipboard(QMimeData *data, const Clipboard::CopyOptions &options) override;
  void poll();
  long long currentChangeCount() const;
  PasteboardInfo inspectPasteboard() const;
  std::optional<QString> frontmostBundleId() const;
  void beginAppNapActivity();
  void endAppNapActivity();

  QTimer m_timer;
  long long m_lastChangeCount = -1;
  void *m_appNapActivity = nullptr;
  std::optional<PasteboardSnapshot> m_snapshot;
};
