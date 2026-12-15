#include "services/builtin-icon/builtin-icon.hpp"
#include "glyph/emoji.hpp"
#include "extension/model/image-model.hpp"
#include "services/asset-resolver/asset-resolver.hpp"
#include "theme/theme.hpp"
#include "ui/image/omni-painter.hpp"
#include "theme/theme-file.hpp"
#include <qdir.h>
#include <qstringview.h>
#include <QFile>
#include <QIcon>
#include <qurlquery.h>
#include "url.hpp"
#include "glyph/glyph.hpp"

namespace fs = std::filesystem;

ImageURL &ImageURL::setFill(const std::optional<ColorLike> &color) {
  _fillColor = color;
  return *this;
}

ImageURL &ImageURL::setMask(OmniPainter::ImageMaskType mask) {
  _mask = mask;
  return *this;
}

ImageURL &ImageURL::setBackgroundTint(const ColorLike &tint) {
  _bgTint = tint;
  return *this;
}

ImageURL &ImageURL::setBadge(BuiltinIcon icon) {
  if (const auto *name = BuiltinIconService::nameForIcon(icon)) _badge = QString::fromLatin1(name);
  return *this;
}

ImageURL &ImageURL::setBadge(const QString &builtinName) {
  _badge = builtinName;
  return *this;
}

ImageURLType ImageURL::type() const { return _type; }
const QString &ImageURL::name() const { return _name; }
std::optional<ColorLike> ImageURL::backgroundTint() const { return _bgTint; }
const std::optional<ColorLike> &ImageURL::fillColor() const { return _fillColor; }
OmniPainter::ImageMaskType ImageURL::mask() const { return _mask; }
const std::optional<QString> &ImageURL::badge() const { return _badge; }

ImageURL &ImageURL::withFallback(const ImageURL &fallback) {
  _fallback = fallback.toString();
  return *this;
}

static QString resolveThemedLocalPath(const QString &path) {
  QString const suffix =
      QStringLiteral("@") + (ThemeService::instance().theme().isLight() ? "light" : "dark");

  qsizetype const baseStart = path.lastIndexOf('/') + 1;
  qsizetype const dotPos = path.indexOf('.', baseStart);
  QString const themed = dotPos == -1 ? path + suffix : path.left(dotPos) + suffix + path.mid(dotPos);

  if (QFile::exists(themed)) return themed;
  return path;
}

ImageURL ImageURL::resolved() const {
  ImageURL out = *this;
  if (auto fill = fillColor())
    out.setFill(ThemeService::instance().theme().resolve(*fill));
  else if (type() == ImageURLType::Builtin || type() == ImageURLType::Symbol)
    out.setFill(ThemeService::instance().theme().resolve(SemanticColor::Foreground));
  if (auto bg = backgroundTint()) out.setBackgroundTint(ThemeService::instance().theme().resolve(*bg));
  if (out.type() == ImageURLType::Local) out.setName(resolveThemedLocalPath(out.name()));
  return out;
}

QUrl ImageURL::url() const {
  QUrl url;

  url.setScheme("icon");
  url.setHost(nameForType(_type));
  url.setPath("/" + _name);

  QUrlQuery query;

  if (_fallback) query.addQueryItem("fallback", *_fallback);
  if (_bgTint) query.addQueryItem("bg_tint", OmniPainter::serializeColor(*_bgTint));
  if (_fillColor) query.addQueryItem("fill", OmniPainter::serializeColor(_fillColor.value()));
  if (_badge) query.addQueryItem("badge", *_badge);
  if (_mask == OmniPainter::CircleMask)
    query.addQueryItem("mask", "circle");
  else if (_mask == OmniPainter::RoundedRectangleMask)
    query.addQueryItem("mask", "roundedRectangle");

  url.setQuery(query);

  return url;
}

void ImageURL::setType(ImageURLType type) { _type = type; }
void ImageURL::setName(const QString &name) { _name = name; }

ImageURL::ImageURL(const QString &s) noexcept { *this = std::move(QUrl(s)); }

ImageURL::ImageURL() = default;

ImageURL::ImageURL(const QUrl &url) {
  if (url.scheme() != "icon") { return; }

  _type = typeForName(url.host());

  if (_type == Invalid) { return; }

  _name = url.path().sliced(1);

  auto query = QUrlQuery(url.query());

  if (auto bgTint = query.queryItemValue("bg_tint"); !bgTint.isEmpty()) {
    if (auto tint = tintForName(bgTint); tint != SemanticColor::InvalidTint)
      _bgTint = tint;
    else
      _bgTint = QColor(bgTint);
  }
  if (auto fill = query.queryItemValue("fill"); !fill.isEmpty()) {
    if (auto tint = tintForName(fill); tint != SemanticColor::InvalidTint)
      _fillColor = tint;
    else
      _fillColor = QColor(fill);
  }
  if (auto fallback = query.queryItemValue("fallback"); !fallback.isEmpty()) { _fallback = fallback; }
  if (auto badge = query.queryItemValue("badge"); !badge.isEmpty()) { _badge = badge; }
  if (auto mask = query.queryItemValue("mask"); !mask.isEmpty()) {
    if (mask == "circle")
      _mask = OmniPainter::ImageMaskType::CircleMask;
    else if (mask == "roundedRectangle")
      _mask = OmniPainter::ImageMaskType::RoundedRectangleMask;
  }

  _isValid = true;
}

ImageURL::ImageURL(const ImageLikeModel &imageLike) : ImageURL(imageLike, {}) {}

ImageURL::ImageURL(const ImageLikeModel &imageLike, const std::filesystem::path &assets) {
  if (auto image = std::get_if<ExtensionImageModel>(&imageLike)) {
    struct {
      QString operator()(const ThemedIconSource &icon) {
        if (ThemeService::instance().theme().isLight()) { return icon.light; }
        return icon.dark;
      }
      QString operator()(const QString &icon) { return icon; }
    } visitor;

    auto source = std::visit(visitor, image->source);

    QUrl const url(source);

    if (auto fallback = image->fallback) {
      withFallback(ImageURL(ImageLikeModel(ExtensionImageModel{.source = *fallback}), assets));
    }

    if (auto tintColor = image->tintColor) { setFill(tintColor); }
    if (auto mask = image->mask) { setMask(*mask); }

    if (url.isValid()) {
      // some of our own APIs send icon:// urls as an opaque way to
      // represent e.g internal app icons. They are not meant to be
      // stable or anything, but they can be passed back to other extension
      // APIs to display the icon.
      if (url.scheme() == "icon") {
        *this = url;
        return;
      }

      if (url.scheme() == "file") {
        setType(ImageURLType::Local);
        setName(url.host() + url.path());
        return;
      }

      if (url.scheme() == "data") {
        setType(ImageURLType::DataURI);
        setName(source);
        return;
      }

      if (url.scheme() == "https" || url.scheme() == "http") {
        setType(ImageURLType::Http);
        setName(url.toString());
        return;
      }
    }

    if (emoji::isUtf8EncodedEmoji(source.toStdString())) {
      setType(ImageURLType::Emoji);
      setName(source);
      return;
    }

    if (const auto *item = glyph::lookup(source.toStdString())) {
      setType(item->kind == glyph::Kind::Emoji ? ImageURLType::Emoji : ImageURLType::Symbol);
      setName(source);
      return;
    }

    if (QFile(":icons/" + source + ".svg").exists()) {
      setType(ImageURLType::Builtin);
      setFill(image->tintColor.value_or(SemanticColor::Foreground));
      setName(source);
      return;
    }

    if (QFile(source).exists()) {
      setType(ImageURLType::Local);
      setName(source);
      return;
    }

    const auto resolved = [&] -> std::optional<std::filesystem::path> {
      if (assets.empty()) return RelativeAssetResolver::instance()->resolve(source.toStdString());
      auto path = assets / source.toStdString();
      std::error_code ec;
      return std::filesystem::exists(path, ec) ? std::optional(std::move(path)) : std::nullopt;
    }();
    if (resolved) {
      setType(ImageURLType::Local);
      setName(QString::fromStdString(resolved->string()));
      return;
    }

    if (!QIcon::fromTheme(source).isNull()) {
      setType(ImageURLType::System);
      setName(source);
      return;
    }
  }

  if (auto fileIcon = std::get_if<ExtensionFileIconModel>(&imageLike)) {
    *this = ImageURL::fileIcon(fileIcon->file);
  }
}

ImageURL ImageURL::builtinByName(QStringView name) {
  ImageURL url;

  url.setType(ImageURLType::Builtin);
  url.setName(name.toString());
  url.setFill(SemanticColor::Foreground);

  return url;
}

ImageURL ImageURL::builtin(BuiltinIcon icon) {
  if (auto name = BuiltinIconService::nameForIcon(icon)) {
    return ImageURL::builtinByName(QString::fromLatin1(name));
  }
  if (auto name = BuiltinIconService::nameForIcon(BuiltinIconService::unknownIcon())) {
    return ImageURL::builtinByName(QString::fromLatin1(name));
  }
  return {};
}

ImageURL::ImageURL(BuiltinIcon icon) { *this = ImageURL::builtin(icon); }

ImageURL ImageURL::favicon(const QString &domain) {
  ImageURL url;

  url.setType(ImageURLType::Favicon);
  url.setName(domain);

  return url;
}

ImageURL ImageURL::system(const QString &name) {
  ImageURL url;

  url.setType(ImageURLType::System);
  url.setName(name);

  return url;
}

ImageURL ImageURL::local(const QString &path) {
  ImageURL url;

  url.setType(ImageURLType::Local);
  url.setName(path);

  return url;
}

ImageURL ImageURL::local(const std::filesystem::path &path) { return local(QString(path.c_str())); }

ImageURL ImageURL::macBundle(const std::filesystem::path &bundlePath) {
  ImageURL url;
  QString const name = QString::fromStdString(bundlePath.string());

  url.setType(ImageURLType::MacBundle);
  url.setName(name);

  return url;
}

ImageURL ImageURL::winShellIcon(const QString &parsingName) {
  ImageURL url;

  url.setType(ImageURLType::WinShellIcon);
  url.setName(parsingName);

  return url;
}

ImageURL ImageURL::winStockIcon(int stockIconId) {
  ImageURL url;

  url.setType(ImageURLType::WinStockIcon);
  url.setName(QString::number(stockIconId));

  return url;
}

ImageURL ImageURL::http(const QUrl &httpUrl) {
  ImageURL url;

  url.setType(ImageURLType::Http);
  url.setName(httpUrl.toString());

  return url;
}

ImageURL ImageURL::emoji(const QString &emoji) {
  ImageURL url;

  url.setType(ImageURLType::Emoji);
  url.setName(emoji);

  return url;
}

ImageURL ImageURL::symbol(const QString &symbol) {
  ImageURL url;

  url.setType(ImageURLType::Symbol);
  url.setName(symbol);

  return url;
}

ImageURL ImageURL::fontPreview(const QString &family, const QString &glyph) {
  ImageURL url;

  // family and glyph packed into the name, split by a unit separator.
  url.setType(ImageURLType::FontPreview);
  url.setName(family + QChar(0x1F) + glyph);

  return url;
}

ImageURL ImageURL::rawData(const QByteArray &data, const QString &mimeType) {
  ImageURL url;

  url.setType(ImageURLType::DataURI);
  url.setName(QString("data:%1;base64,%2").arg(mimeType).arg(data.toBase64()));

  return url;
}

ImageURL ImageURL::fileIcon(const fs::path &path) {
  ImageURL url;

  url.setType(ImageURLType::FileIcon);
  url.setName(QString::fromStdString(path.string()));

  return url;
}

ImageURL ImageURL::fileThumbnail(const fs::path &path) {
  ImageURL url;
  url.setType(ImageURLType::FileThumbnail);
  url.setName(QString::fromStdString(path.string()));
  return url;
}
