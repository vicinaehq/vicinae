#include "image-renderer.hpp"
#include "favicon/favicon-service.hpp"
#include "services/font-service/font-service.hpp"
#include "image-stream.hpp"
#include "service-registry.hpp"
#include "theme/theme.hpp"
#include "theme/theme-file.hpp"
#include "theme/contrast-helper.hpp"
#include "ui/image/url.hpp"
#ifdef Q_OS_MACOS
#include "ui/image/mac-file-icon-loader.hpp"
#endif
#ifdef Q_OS_WIN
#include "ui/image/win-file-icon-loader.hpp"
#endif
#include <QBuffer>
#include <QByteArrayView>
#include <QCoreApplication>
#include <QFile>
#include <QFontMetricsF>
#include <QFutureWatcher>
#include <QGuiApplication>
#include <QIcon>
#include <QImageReader>
#include <QMimeDatabase>
#include <QPainter>
#include <QPromise>
#include <QRawFont>
#include <QSvgRenderer>
#include <QThread>
#include <QThreadPool>
#include <QtConcurrent>
#include <QtMath>
#include <algorithm>
#include <cmath>
#include <mutex>

namespace ImageRendering {

static constexpr int AA_PAD = 2;

QThreadPool &decodingPool() {
  static QThreadPool pool;
  static std::once_flag flag;
  std::call_once(flag, []() { pool.setMaxThreadCount(4); });
  return pool;
}

QImage renderBuiltinSvg(const QString &iconName, const QSize &size) {
  QString const iconPath = QStringLiteral(":icons/%1.svg").arg(iconName);
  QSvgRenderer renderer(iconPath);
  if (!renderer.isValid()) return {};

  QImage canvas(size.width() + AA_PAD * 2, size.height() + AA_PAD * 2, QImage::Format_ARGB32_Premultiplied);
  canvas.fill(Qt::transparent);
  QPainter painter(&canvas);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
  renderer.setAspectRatioMode(Qt::KeepAspectRatio);
  renderer.render(&painter, QRectF(AA_PAD, AA_PAD, size.width(), size.height()));
  return canvas;
}

// Shared glyph draw. Emoji and symbols differ only in the font and whether font
// merging (fallback) is allowed: emoji force the color emoji font with no
// merging; symbols use a text font with merging so fallback resolves the wide
// symbol ranges (math, box-drawing, etc.).
static QImage renderGlyph(const QString &glyph, const QSize &size, QFont font, bool allowMerging) {
  QImage canvas(size, QImage::Format_ARGB32_Premultiplied);
  canvas.fill(Qt::transparent);

  font.setStyleStrategy(allowMerging ? QFont::PreferDefault : QFont::NoFontMerging);
  font.setPixelSize(static_cast<int>(size.height() * 0.8));

  QPainter painter(&canvas);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
  painter.setFont(font);
  painter.drawText(canvas.rect(), Qt::AlignCenter, glyph);
  return canvas;
}

static bool fontCoversEmoji(const QFont &font, const QString &emoji) {
  const QRawFont raw = QRawFont::fromFont(font);
  if (!raw.isValid()) return false;

  for (const char32_t cp : emoji.toStdU32String()) {
    // joiners, variation selectors and tags are not mapped by most fonts
    const bool invisible = cp == 0x200D || cp == 0xFE0E || cp == 0xFE0F || (cp >= 0xE0020 && cp <= 0xE007F);
    if (!invisible && !raw.supportsCharacter(static_cast<uint>(cp))) return false;
  }
  return true;
}

QImage renderEmoji(const QString &emoji, const QSize &size) {
  auto *fontService = ServiceRegistry::instance()->fontService();
  if (!fontService) return QImage(size, QImage::Format_ARGB32_Premultiplied);

  const QFont &font = fontService->emojiFont();
  return renderGlyph(emoji, size, font, /*allowMerging=*/!fontCoversEmoji(font, emoji));
}

QImage renderSymbol(const QString &symbol, const QSize &size) {
  auto *fontService = ServiceRegistry::instance()->fontService();
  if (!fontService) return QImage(size, QImage::Format_ARGB32_Premultiplied);
  QFont font;
  font.setFamilies(fontService->symbolFontFamilies());
  return renderGlyph(symbol, size, font, /*allowMerging=*/true);
}

// spec is "family<US>glyph" (see ImageURL::fontPreview). Scales the glyph's ink box to fit
// the canvas so glyphs of any size are uniformly sized and never clipped.
QImage renderFontPreview(const QString &spec, const QSize &size) {
  const qsizetype sep = spec.indexOf(QChar(0x1F));
  const QString family = sep >= 0 ? spec.left(sep) : spec;
  const QString glyph = sep >= 0 ? spec.sliced(sep + 1) : QStringLiteral("Aa");

  QImage canvas(size, QImage::Format_ARGB32_Premultiplied);
  canvas.fill(Qt::transparent);

  // Empty family => placeholder: default font with merging so the glyph always resolves.
  QFont font = family.isEmpty() ? QFont() : QFont(family);
  font.setStyleStrategy(family.isEmpty() ? QFont::PreferDefault : QFont::NoFontMerging);
  font.setPixelSize(size.height());

  const QFontMetricsF metrics(font);
  const QRectF ink = metrics.tightBoundingRect(glyph);
  if (ink.isEmpty()) return canvas;

  constexpr qreal FILL = 0.7;
  const qreal scale = std::min(size.width() * FILL / ink.width(), size.height() * FILL / ink.height());

  QPainter painter(&canvas);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setRenderHint(QPainter::TextAntialiasing, true);
  painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
  painter.setFont(font);
  painter.translate(size.width() / 2.0, size.height() / 2.0);
  painter.scale(scale, scale);
  painter.drawText(QPointF(-ink.center().x(), -ink.center().y()), glyph);
  return canvas;
}

QImage renderSystemIcon(const QString &name, const QSize &size) {
#ifdef Q_OS_MACOS
  return renderMacSymbolIcon(name, size);
#endif

  // QIconLoader and QPixmap are GUI-thread only.
  // Calling it from another thread can result in the icon not being found from the very beginning or after
  // the next cache update.
  // https://github.com/vicinaehq/vicinae/issues/1450
  if (QThread::currentThread() != qApp->thread()) {
    QImage result;
    QMetaObject::invokeMethod(
        qApp, [&] { result = renderSystemIcon(name, size); }, Qt::BlockingQueuedConnection);
    return result;
  }

  QIcon const icon = QIcon::fromTheme(name);
  if (icon.isNull()) return {};

  qreal const dpr = qGuiApp->devicePixelRatio();
  QSize const logicalSize(qCeil(size.width() / dpr), qCeil(size.height() / dpr));
  return icon.pixmap(logicalSize, dpr).toImage();
}

static void applyFillColor(QImage &image, const QColor &fg) {
  if (!fg.isValid()) return;
  QImage tinted(image.size(), QImage::Format_ARGB32_Premultiplied);
  tinted.fill(Qt::transparent);
  QPainter painter(&tinted);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
  painter.drawImage(0, 0, image);
  painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
  painter.fillRect(tinted.rect(), fg);
  image = tinted;
}

QImage renderFileIcon(const QString &path, const QSize &size, const QColor &fg) {
#ifdef Q_OS_MACOS
  if (!fg.isValid()) {
    if (QImage native = renderMacFileIcon(path, size); !native.isNull()) { return native; }
  }
#endif
#ifdef Q_OS_WIN
  if (!fg.isValid()) {
    if (QImage native = renderWinShellIcon(path, size); !native.isNull()) { return native; }
  }
#endif

  QMimeDatabase const db;
  auto const mime = db.mimeTypeForFile(path, QMimeDatabase::MatchDefault);

  QImage img = renderSystemIcon(mime.iconName(), size);
  if (img.isNull()) img = renderSystemIcon(mime.genericIconName(), size);

  if (!img.isNull()) {
    if (fg.isValid()) applyFillColor(img, fg);
    return img;
  }

  QString const builtinName = mime.name() == QStringLiteral("inode/directory")
                                  ? QStringLiteral("folder")
                                  : QStringLiteral("blank-document");
  QColor const builtinFg =
      fg.isValid() ? fg : ThemeService::instance().theme().resolve(SemanticColor::Foreground);
  QImage builtin = renderBuiltinSvg(builtinName, size);
  applyFillColor(builtin, builtinFg);
  return builtin;
}

QImage decodeImageData(QIODevice *device, const QSize &size) {
  QImageReader reader(device);
  reader.setAutoTransform(true);
  if (!reader.canRead()) return {};

  if (size.isValid()) {
    auto original = reader.size();
    if (original.isValid() && (original.width() > size.width() || original.height() > size.height()))
      reader.setScaledSize(original.scaled(size, Qt::KeepAspectRatio));
  }

  QImage result = reader.read();

  if (!result.isNull() && size.isValid() &&
      (result.width() > size.width() || result.height() > size.height())) {
    result = result.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
  }

  return result;
}

QImage decodeImageData(const QByteArray &data, const QSize &size) {
  QBuffer buf;
  buf.setData(data);
  buf.open(QIODevice::ReadOnly);
  return decodeImageData(&buf, size);
}

static void applyCircleMask(QImage &image) {
  QImage masked(image.size(), QImage::Format_ARGB32_Premultiplied);
  masked.fill(Qt::transparent);
  QPainter painter(&masked);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setBrush(Qt::white);
  painter.setPen(Qt::NoPen);
  painter.drawEllipse(masked.rect());
  painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
  painter.drawImage(0, 0, image);
  image = masked;
}

static void applyRoundedRectMask(QImage &image) {
  QImage masked(image.size(), QImage::Format_ARGB32_Premultiplied);
  masked.fill(Qt::transparent);
  QPainter painter(&masked);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setBrush(Qt::white);
  painter.setPen(Qt::NoPen);
  int const side = qMin(masked.width(), masked.height());
  qreal const radius = side * 0.25;
  painter.drawRoundedRect(masked.rect(), radius, radius);
  painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
  painter.drawImage(0, 0, image);
  image = masked;
}

void applySafetyMargins(QImage &image) {
  if (image.isNull()) return;
  int const side = qMin(image.width(), image.height());
  int const margin = qRound(side * 0.07);

  QImage padded(image.size(), QImage::Format_ARGB32_Premultiplied);
  padded.fill(Qt::transparent);
  QRectF const dest(margin, margin, image.width() - margin * 2, image.height() - margin * 2);
  QPainter painter(&padded);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
  painter.drawImage(dest, image);
  image = padded;
}

static qreal inkRadius(const QImage &image) {
  QPointF const center(image.width() / 2.0, image.height() / 2.0);
  qreal maxSq = 0;
  for (int y = 0; y < image.height(); ++y) {
    const auto *line = reinterpret_cast<const QRgb *>(image.constScanLine(y));
    for (int x = 0; x < image.width(); ++x) {
      if (qAlpha(line[x]) == 0) continue;
      qreal const dx = x + 0.5 - center.x();
      qreal const dy = y + 0.5 - center.y();
      maxSq = std::max(maxSq, dx * dx + dy * dy);
    }
  }
  return std::sqrt(maxSq);
}

// Small black disc with a white builtin glyph in the bottom-right corner. Glyphs are
// normalized by how far their ink reaches from the center so that shapes hitting the
// corners of their box (an X) read the same size as ones hitting the edges (a plus).
void applyBadge(QImage &image, const QString &builtinName) {
  if (image.isNull()) return;

  constexpr qreal BADGE_SCALE = 0.44;
  constexpr qreal BADGE_GLYPH_REACH = 0.56;
  constexpr qreal BADGE_INSET_SCALE = 0.04;

  qreal const diameter = image.height() * BADGE_SCALE;
  qreal const inset = image.height() * BADGE_INSET_SCALE;
  QRectF const badgeRect(image.width() - diameter - inset, image.height() - diameter - inset, diameter,
                         diameter);

  int const renderSide = std::max(1, qRound(diameter));
  QImage glyph = renderBuiltinSvg(builtinName, QSize(renderSide, renderSide));
  applyFillColor(glyph, Qt::white);
  qreal const reach = inkRadius(glyph);
  qreal const glyphScale = reach > 0 ? (diameter / 2.0) * BADGE_GLYPH_REACH / reach : 0;
  QSizeF const glyphSize = QSizeF(glyph.size()) * glyphScale;

  QImage canvas(image.size(), QImage::Format_ARGB32_Premultiplied);
  canvas.fill(Qt::transparent);
  QPainter painter(&canvas);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
  painter.drawImage(0, 0, image);

  painter.setPen(Qt::NoPen);
  painter.setBrush(Qt::black);
  painter.drawEllipse(badgeRect);

  if (glyphScale > 0) {
    QRectF const dest(badgeRect.center() - QPointF(glyphSize.width() / 2.0, glyphSize.height() / 2.0),
                      glyphSize);
    painter.drawImage(dest, glyph);
  }
  image = canvas;
}

static bool hasBackdrop(const QColor &bg) { return bg.isValid() && bg.alpha() > 0; }

QSize backdropContentSize(const QSize &size) {
  int const margin = qRound(qMin(size.width(), size.height()) * 0.19);
  return {std::max(1, size.width() - margin * 2), std::max(1, size.height() - margin * 2)};
}

// Theme tints are tuned for text on the app background, not as fills: their
// lightness varies per hue, which makes a row of tiles look uneven. Clamp
// every tile into one tonal band so the set reads as a family and always
// supports a light glyph.
static QColor clampTileTone(const QColor &bg) {
  float h, s, l, a;
  bg.getHslF(&h, &s, &l, &a);
  if (h < 0.f) h = 0.f;
  if (s > 0.05f) s = std::clamp(s, 0.55f, 0.8f);
  l = std::clamp(l, 0.42f, 0.52f);
  return QColor::fromHslF(h, s, l, a);
}

static QColor shifted(const QColor &c, float dh, float ds, float dl) {
  float h, s, l, a;
  c.getHslF(&h, &s, &l, &a);
  if (h < 0.f) h = 0.f;
  h = std::fmod(h + dh + 1.f, 1.f);
  s = std::clamp(s + ds, 0.f, 1.f);
  l = std::clamp(l + dl, 0.f, 1.f);
  return QColor::fromHslF(h, s, l, a);
}

static QColor tileTop(const QColor &tile) { return shifted(tile, 0.025f, -0.03f, 0.10f); }
static QColor tileBottom(const QColor &tile) { return shifted(tile, -0.015f, 0.06f, -0.05f); }

static void applyBackdrop(QImage &image, const QSize &size, const QColor &tile) {
  QImage canvas(size, QImage::Format_ARGB32_Premultiplied);
  canvas.fill(Qt::transparent);
  QPainter painter(&canvas);
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

  QRectF const tileRect(0, 0, size.width(), size.height());
  int const side = qMin(size.width(), size.height());
  qreal const radius = side * 0.25;

  QLinearGradient gradient(tileRect.topLeft(), tileRect.bottomLeft());
  gradient.setColorAt(0, tileTop(tile));
  gradient.setColorAt(1, tileBottom(tile));
  painter.setBrush(gradient);
  painter.setPen(Qt::NoPen);
  painter.drawRoundedRect(tileRect, radius, radius);

  qreal const strokeWidth = std::max(1.0, side / 32.0);
  painter.setBrush(Qt::NoBrush);
  painter.setPen(QPen(QColor(255, 255, 255, 30), strokeWidth));
  qreal const inset = strokeWidth / 2.0;
  painter.drawRoundedRect(tileRect.adjusted(inset, inset, -inset, -inset), radius - inset, radius - inset);

  QRectF const dest((size.width() - image.width()) / 2.0, (size.height() - image.height()) / 2.0,
                    image.width(), image.height());

  QImage shadow(image.size(), QImage::Format_ARGB32_Premultiplied);
  shadow.fill(Qt::transparent);
  {
    QPainter shadowPainter(&shadow);
    shadowPainter.drawImage(0, 0, image);
    shadowPainter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    shadowPainter.fillRect(shadow.rect(), QColor(0, 0, 0, 70));
  }
  painter.drawImage(dest.translated(0, side * 0.035), shadow);
  painter.drawImage(dest, image);
  image = canvas;
}

void applyPostTransforms(QImage &image, const QColor &fg, const QColor &bg, const QSize &size,
                         OmniPainter::ImageMaskType mask) {
  if (image.isNull()) return;
  bool const hasBg = hasBackdrop(bg) && size.isValid();
  QColor const tile = hasBg ? clampTileTone(bg) : QColor();

  // On a tile, tintable content gets a contrast-derived fill instead of the
  // requested one; untinted content (emoji, raster) keeps its own colors.
  QColor fill = fg;
  if (hasBg && fg.isValid()) fill = ContrastHelper::getTonalContrastColor(tile, 5, 0.1);
  if (fill.isValid()) applyFillColor(image, fill);
  if (hasBg) applyBackdrop(image, size, tile);

  switch (mask) {
  case OmniPainter::CircleMask:
    applyCircleMask(image);
    break;
  case OmniPainter::RoundedRectangleMask:
    applyRoundedRectMask(image);
    break;
  case OmniPainter::NoMask:
    break;
  }
}

CommandIconPalette CommandIconPalette::current() {
  const auto &theme = ThemeService::instance().theme();
  return {.red = theme.resolve(SemanticColor::Red),
          .orange = theme.resolve(SemanticColor::Orange),
          .yellow = theme.resolve(SemanticColor::Yellow),
          .accent = theme.resolve(SemanticColor::Accent),
          .green = theme.resolve(SemanticColor::Green),
          .cyan = theme.resolve(SemanticColor::Cyan),
          .blue = theme.resolve(SemanticColor::Blue),
          .purple = theme.resolve(SemanticColor::Purple)};
}

QString CommandIconPalette::cacheKey() const {
  QString key;
  for (const QColor &color : {red, orange, yellow, accent, green, cyan, blue, purple})
    key += color.name(QColor::HexRgb);
  return key;
}

static QColor commandIconTint(QByteArrayView name, const CommandIconPalette &palette) {
  if (name == "red") return palette.red;
  if (name == "orange") return palette.orange;
  if (name == "yellow") return palette.yellow;
  if (name == "accent") return palette.accent;
  if (name == "green") return palette.green;
  if (name == "cyan") return palette.cyan;
  if (name == "blue") return palette.blue;
  if (name == "purple") return palette.purple;
  return QColor(128, 132, 138);
}

// A flat glyph can switch to a dark fill on a bright tile; an illustration
// cannot. Darken the tile instead until a white glyph reads on it.
static QColor commandIconTone(const QColor &tint) {
  static constexpr double GLYPH_CONTRAST = 3.6;
  float h, s, l, a;
  clampTileTone(tint).getHslF(&h, &s, &l, &a);
  if (h < 0.f) h = 0.f;
  while (l > 0.2f && ContrastHelper::getContrastRatio(Qt::white, QColor::fromHslF(h, s, l)) < GLYPH_CONTRAST)
    l -= 0.01f;
  return QColor::fromHslF(h, s, l);
}

// A command icon declares every tint-dependent colour as an XML entity in its
// DOCTYPE, along with the name of the tint it wants. Restating that block for
// the active theme recolours the icon; the arithmetic mirrors neutral() in
// scripts/icon-studio/src/styles.mjs.
static void retintCommandIcon(QByteArray &svg, const CommandIconPalette &palette) {
  static constexpr QByteArrayView TINT_DECLARATION = "<!ENTITY tint \"";
  qsizetype const start = svg.indexOf("<!DOCTYPE");
  qsizetype const end = svg.indexOf("]>", start);
  qsizetype const tintStart = svg.indexOf(TINT_DECLARATION, start);
  if (start < 0 || end < 0 || tintStart < 0 || tintStart > end) return;

  qsizetype const nameStart = tintStart + TINT_DECLARATION.size();
  QByteArrayView const tintName =
      QByteArrayView(svg).sliced(nameStart, svg.indexOf('"', nameStart) - nameStart);
  QColor const tone = commandIconTone(commandIconTint(tintName, palette));
  auto towardsWhite = [&tone](float amount) {
    auto channel = [amount](int value) { return qRound(255 + (value - 255) * amount); };
    return QColor(channel(tone.red()), channel(tone.green()), channel(tone.blue()));
  };
  auto entity = [](const char *name, const QColor &color) {
    return QByteArray("<!ENTITY ") + name + " \"" + color.name(QColor::HexRgb).toLatin1() + "\">";
  };

  QByteArray const doctype =
      "<!DOCTYPE svg [" + entity("tileTop", tileTop(tone)) + entity("tileBottom", tileBottom(tone)) +
      entity("tone", tone) + entity("deep", shifted(tone, 0.f, 0.04f, -0.2f)) +
      entity("accentLight", towardsWhite(0.08f)) + entity("accentDark", towardsWhite(0.24f)) + "]>";
  svg.replace(start, end + 2 - start, doctype);
}

QImage renderCommandIcon(const QString &name, const QSize &size, const CommandIconPalette &palette) {
  QFile file(QStringLiteral(":/command-icons/%1.svg").arg(name));
  if (!file.open(QIODevice::ReadOnly)) return {};
  QByteArray svg = file.readAll();
  retintCommandIcon(svg, palette);
  return decodeAndTransform(svg, size);
}

QFuture<QImage> renderFavicon(const QString &domain, const QSize &size, const QColor &fg, const QColor &bg,
                              OmniPainter::ImageMaskType mask) {
  auto promise = std::make_shared<QPromise<QImage>>();
  auto future = promise->future();
  promise->start();

  QMetaObject::invokeMethod(
      qApp,
      [promise, domain, size, fg, bg, mask]() {
        auto *svc = FaviconService::instance();
        if (!svc) {
          promise->addResult(QImage{});
          promise->finish();
          return;
        }
        svc->makeRequest(domain).then(
            &decodingPool(), [promise, size, fg, bg, mask](const FaviconService::FaviconResponse &result) {
              if (result) {
                QSize const contentSize = hasBackdrop(bg) ? backdropContentSize(size) : size;
                QImage img = result->scaled(contentSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                applyPostTransforms(img, fg, bg, size, mask);
                promise->addResult(std::move(img));
              } else {
                promise->addResult(QImage{});
              }
              promise->finish();
            });
      },
      Qt::QueuedConnection);

  return future;
}

QImage decodeAndTransform(const QByteArray &data, const QSize &size, const QColor &fg, const QColor &bg,
                          OmniPainter::ImageMaskType mask) {
  QSize const contentSize = hasBackdrop(bg) ? backdropContentSize(size) : size;
  QImage img;

  if (data.trimmed().startsWith("<?xml") || data.trimmed().startsWith("<svg")) {
    QSvgRenderer renderer(data);
    if (renderer.isValid()) {
      const QSize imageSize = contentSize.isEmpty()
                                  ? renderer.defaultSize()
                                  : renderer.defaultSize().scaled(contentSize, Qt::KeepAspectRatio);
      img = QImage(imageSize, QImage::Format_ARGB32_Premultiplied);
      img.fill(Qt::transparent);
      QPainter painter(&img);
      painter.setRenderHint(QPainter::Antialiasing, true);
      painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
      renderer.setAspectRatioMode(Qt::KeepAspectRatio);
      renderer.render(&painter, img.rect());
    }
  } else {
    img = decodeImageData(data, contentSize);
  }

  applyPostTransforms(img, fg, bg, size, mask);
  return img;
}

QFuture<QImage> renderFirstFrame(const ImageURL &url, const QSize &size, bool safetyMargins) {
  auto promise = std::make_shared<QPromise<QImage>>();
  auto future = promise->future();
  promise->start();

  QMetaObject::invokeMethod(
      qApp,
      [promise, url, size, safetyMargins]() {
        auto *stream = new ImageStream(url, size, {.safetyMargins = safetyMargins});
        auto finalize = [promise, stream](QImage img) {
          if (!promise->future().isFinished()) {
            promise->addResult(std::move(img));
            promise->finish();
          }
          stream->deleteLater();
        };
        QObject::connect(stream, &ImageStream::frameReady, stream,
                         [finalize](const QImage &img) { finalize(img); });
        QObject::connect(stream, &ImageStream::failed, stream, [finalize]() { finalize(QImage{}); });
        stream->start();
      },
      Qt::QueuedConnection);

  return future;
}

QThread &animationThread() {
  static auto *thread = [] {
    auto *t = new QThread();
    t->setObjectName(QStringLiteral("GifAnimation"));
    t->start();
    return t;
  }();
  return *thread;
}

} // namespace ImageRendering
