#pragma once
#include "ui/image/url.hpp"
#include "ui/image/omni-painter.hpp"
#include "ui/image/image-renderer.hpp"
#include <QFuture>
#include <QImage>
#include <QObject>
#include <QSize>
#include <atomic>
#include <functional>
#include <memory>

class FetchReply;
class QMovie;

struct ImageStreamOptions {
  bool safetyMargins = false;
  bool cache = true;
  bool fallback = true;
};

class ImageStream : public QObject {
  Q_OBJECT

signals:
  void frameReady(const QImage &frame);
  void failed();

public:
  ImageStream(const ImageURL &url, const QSize &size, ImageStreamOptions opts = {},
              QObject *parent = nullptr);
  ~ImageStream() override;

  // Looks up the cache; if hit, emits frameReady synchronously and returns true.
  // Otherwise dispatches the rendering pipeline asynchronously and returns false.
  // Connect to frameReady/failed before calling.
  bool start();

private:
  void startStatic();
  void startFetchable();
  void dispatch();
  void tryFallback();

  void onDataReceived(const QByteArray &data);
  void decodeStatic(const QByteArray &data);
  void startAnimation(QByteArray data);
  void applyOverlays(QImage &img) const;
  void emitStaticFrame(QImage img);
  void handleStaticFuture(QFuture<QImage> future);

  ImageURL m_url;
  QSize m_size;
  QColor m_fg;
  QColor m_bg;
  ImageRendering::CommandIconPalette m_commandIconPalette;
  OmniPainter::ImageMaskType m_mask = OmniPainter::NoMask;
  std::optional<QString> m_badge;
  QString m_cacheKey;
  QString m_originalCacheKey;
  QString m_latestCacheKey;
  QString m_originalLatestCacheKey;
  int m_fallbacksRemaining = 2;
  ImageStreamOptions m_opts;

  QMovie *m_movie = nullptr;
  FetchReply *m_pendingReply = nullptr;
  std::function<void()> m_cancelNativeRequest;
  std::shared_ptr<std::atomic<bool>> m_canceled = std::make_shared<std::atomic<bool>>(false);
};
