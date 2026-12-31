#include <QImage>
#include "clipboard-mime.hpp"
#include <QUrl>
#include <QBuffer>
#include <QTextDocumentFragment>
#include <algorithm>
#include <array>
#include <qlogging.h>
#include <ranges>
#include <concepts>
#include "common/clipboard-formats.hpp"

static bool isLegacyContentType(const QString &str) {
  if (str.startsWith("-x") || str.startsWith("-X")) return false;
  return str.isUpper() && !str.contains('/');
}

namespace Clipboard {

std::unique_ptr<QMimeData> mimeDataForContent(const Content &content) {
  return std::visit(
      [](const auto &value) -> std::unique_ptr<QMimeData> {
        using T = std::decay_t<decltype(value)>;
        auto data = std::make_unique<QMimeData>();

        if constexpr (std::same_as<T, Text>) {
          data->setText(value.text);
        } else if constexpr (std::same_as<T, Html>) {
          data->setHtml(value.html);
          if (value.text) data->setText(*value.text);
        } else if constexpr (std::same_as<T, File>) {
          data->setUrls({QUrl::fromLocalFile(QString::fromStdString(value.path.string()))});
        } else if constexpr (std::same_as<T, Urls>) {
          data->setUrls(QList<QUrl>(value.values.begin(), value.values.end()));
        } else {
          return nullptr;
        }

        return data;
      },
      content);
}

static std::vector<ClipboardDataOffer>::const_iterator findOffer(const ClipboardSelection &selection,
                                                                 QLatin1StringView mimeType) {
  return std::ranges::find_if(selection.offers, [&](const ClipboardDataOffer &offer) {
    return offer.mimeType == mimeType && !offer.data.isEmpty();
  });
}

std::vector<ClipboardDataOffer>::const_iterator findPlainTextOffer(const ClipboardSelection &selection) {
  for (const auto *mimeType : Clipboard::PLAIN_TEXT_MIME_TYPES) {
    if (auto it = findOffer(selection, QLatin1StringView(mimeType)); it != selection.offers.end()) return it;
  }

  return selection.offers.end();
}

std::unique_ptr<QMimeData> mimeDataForSelection(const ClipboardSelection &selection) {
  auto data = std::make_unique<QMimeData>();

  for (const auto &offer : selection.offers) {
    if (offer.data.isEmpty() || data->hasFormat(offer.mimeType)) continue;
    data->setData(offer.mimeType, offer.data);
  }

  // Qt derives the X11 text targets (UTF8_STRING, STRING...) from text/plain
  if (!data->hasFormat("text/plain")) {
    if (auto text = plainTextForSelection(selection)) data->setText(*text);
  }

  // Some Wayland clients, such as Firefox, only paste plain text that advertises a UTF-8 charset.
  if (data->hasFormat("text/plain") && !data->hasFormat("text/plain;charset=utf-8")) {
    data->setData("text/plain;charset=utf-8", data->data("text/plain"));
  }

  return data;
}

std::optional<QString> plainTextForSelection(const ClipboardSelection &selection) {
  if (const auto it = findPlainTextOffer(selection); it != selection.offers.end()) {
    return QString::fromUtf8(it->data);
  }

  if (const auto it = findOffer(selection, QLatin1StringView("text/html")); it != selection.offers.end()) {
    auto text = QTextDocumentFragment::fromHtml(QString::fromUtf8(it->data)).toPlainText();
    text.remove(QChar::ObjectReplacementCharacter);
    if (text = text.trimmed(); !text.isEmpty()) return text;
  }

  return std::nullopt;
}

bool hasDroppableFormatting(std::span<const QString> mimeTypes) {
  static constexpr auto HTML_MIME_TYPES = std::to_array<const char *>({"text/html"});
  static constexpr auto RTF_MIME_TYPES =
      std::to_array<const char *>({"text/rtf", "text/richtext", "application/rtf"});
  const auto hasAnyOf = [&](std::span<const char *const> types) {
    return std::ranges::any_of(mimeTypes, [&](const QString &mimeType) {
      return std::ranges::any_of(types,
                                 [&](const char *type) { return mimeType == QLatin1StringView(type); });
    });
  };

  return hasAnyOf(HTML_MIME_TYPES) ||
         (hasAnyOf(RTF_MIME_TYPES) && hasAnyOf(Clipboard::PLAIN_TEXT_MIME_TYPES));
}

std::optional<ClipboardSelection> selectionFromMimeData(const QMimeData *mimeData) {
  if (!mimeData) return std::nullopt;

  if (mimeData->hasFormat(Clipboard::CONCEALED_MIME_TYPE)) {
    qInfo() << "Clipboard: dropping concealed selection";
    return std::nullopt;
  }

  auto formats = mimeData->formats();

  ClipboardSelection selection;
  selection.isPassword = mimeData->hasFormat(Clipboard::PASSWORD_HINT_MIME_TYPE);
  selection.offers.reserve(formats.size() + 3);

  if (mimeData->hasImage()) {
    // Prefer image formats in order: PNG > JPEG/JPG > SVG > anything else
    QString selectedFormat;

    if (formats.contains("image/png")) {
      selectedFormat = "image/png";
    } else if (formats.contains("image/jpeg")) {
      selectedFormat = "image/jpeg";
    } else if (formats.contains("image/jpg")) {
      selectedFormat = "image/jpg";
    } else if (formats.contains("image/svg+xml")) {
      selectedFormat = "image/svg+xml";
    } else {
      // Find any other image format
      for (const auto &format : formats) {
        if (format.startsWith("image/")) {
          selectedFormat = format;
          break;
        }
      }
    }

    ClipboardDataOffer offer;

    if (selectedFormat.isEmpty()) {
      auto image = qvariant_cast<QImage>(mimeData->imageData());
      if (!image.isNull()) {
        QBuffer buf(&offer.data);
        image.save(&buf, "PNG");
        offer.mimeType = "image/png";
        selection.offers.emplace_back(offer);
      }
    } else {
      offer.mimeType = selectedFormat;
      offer.data = mimeData->data(selectedFormat);
      selection.offers.emplace_back(offer);
    }
  }

  if (mimeData->hasText()) {
    selection.offers.emplace_back(
        ClipboardDataOffer{.mimeType = "text/plain;charset=utf-8", .data = mimeData->text().toUtf8()});
  }

  if (mimeData->hasHtml()) {
    selection.offers.emplace_back(
        ClipboardDataOffer{.mimeType = "text/html", .data = mimeData->html().toUtf8()});
  }

  if (mimeData->hasUrls()) {
    ClipboardDataOffer offer;
    offer.mimeType = "text/uri-list";
    for (const auto &url : mimeData->urls()) {
      if (!offer.data.isEmpty()) { offer.data += "\r\n"; }
      offer.data += url.toString().toUtf8();
    }
    selection.offers.emplace_back(std::move(offer));
  }

  // We also want to index other formats that are not text, image, or legacy X11 target types.

  auto isIndexableFormat = [](const QString &fmt) {
#ifdef Q_OS_WIN
    // Unmapped native formats; reading one forces delayed rendering in the source app
    if (fmt.startsWith(Clipboard::WIN_NATIVE_MIME_PREFIX)) return false;
#endif
    // Qt-internal synthetic format
    if (fmt == "application/x-qt-image") return false;
    return !isLegacyContentType(fmt) && !fmt.startsWith("text/") && !fmt.startsWith("image/") &&
           fmt != Clipboard::PASSWORD_HINT_MIME_TYPE;
  };

  for (const auto &format : formats | std::views::filter(isIndexableFormat)) {
    QByteArray const data = mimeData->data(format);
    selection.offers.emplace_back(ClipboardDataOffer{format, data});
  }

  return selection;
}

} // namespace Clipboard
