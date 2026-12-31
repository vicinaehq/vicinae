#pragma once
#include <qobject.h>
#include <qstringview.h>
#include <qtmetamacros.h>
#include <QMimeData>
#include <QClipboard>
#include <QGuiApplication>
#include <vector>
#include "common/clipboard-formats.hpp"

namespace Clipboard {
struct CopyOptions {
  bool concealed = false;
  bool transient = false;
  std::optional<QString> sourceApp;
};
} // namespace Clipboard

struct ClipboardDataOffer {
  QString mimeType;

  /**
   * The selection content.
   * If the offer is an image, this is the entire image data.
   */
  QByteArray data;
};

/**
 * A clipboard selection, made of an arbitrary number of offers.
 * If the list of offers contains the same mime type multiple times, only the
 * first one is considered.
 * This also means you don't need to worry about deduping yourself.
 */
struct ClipboardSelection {
  std::vector<ClipboardDataOffer> offers;
  /**
   * The id of the application that added the selection.
   * Some servers can't know this for security reasons.
   */
  std::optional<QString> sourceApp;
  bool isPassword = false;
};

class AbstractClipboardServer : public QObject {
  Q_OBJECT

public:
  /**
   * Called when the clipboard server is started.
   * The server is started only after it has been selected as the suitable one for the current environment:
   * that is; if `isActivatable` returned `true`.
   */
  virtual bool start() = 0;

  virtual QString id() const = 0;

  /**
   * Simple healthcheck, return true if you are not able to implement this
   */
  virtual bool isAlive() const = 0;

  /**
   * If multiple servers are activatable for the same environment, the one with the highest priority
   * will be started.
   */
  virtual int activationPriority() const { return 1; }

  /**
   * Called to decide whether this server is suitable to run in the current environment.
   * You should make this as specific as you can.
   */
  virtual bool isActivatable() const = 0;

  /**
   * Called when clipboard monitoring is disabled.
   * Servers may keep their process alive if needed for other purposes (e.g. clipboard writes).
   */
  virtual bool stop() { return true; }

  /**
   * Set clipboard content synchronously.
   */
  bool setClipboardContent(QMimeData *data, const Clipboard::CopyOptions &options = {}) {
    if (options.concealed || options.transient) { data->setData(Clipboard::CONCEALED_MIME_TYPE, "1"); }
    return writeClipboard(data, options);
  }

  /**
   * Captures the current platform clipboard so `restoreSnapshot()` can put it back after a temporary
   * write. Returns false when the platform has no native snapshot support.
   */
  virtual bool snapshotClipboard() { return false; }

  virtual bool hasSnapshot() const { return false; }

  /**
   * Restores the last snapshot taken by `snapshotClipboard()`, unless something else wrote to the
   * clipboard in the meantime. Returns true when handled natively.
   */
  virtual bool restoreSnapshot() { return false; }

  AbstractClipboardServer() = default;

signals:
  void selectionAdded(const ClipboardSelection &selection);
  // A concealed or transient write of ours is live on the clipboard. Never recorded.
  void selectionWritten();
  void primarySelectionChanged(const QString &text);

protected:
  /**
   * Platform write. Default implementation uses Qt's clipboard.
   */
  virtual bool writeClipboard(QMimeData *data, const Clipboard::CopyOptions &options) {
    Q_UNUSED(options);
    QGuiApplication::clipboard()->setMimeData(data);
    return true;
  }
};
