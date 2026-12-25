#include <array>
#include <cmath>
#include <QDateTime>
#include "clipboard-service.hpp"

namespace {

constexpr std::uint32_t DEFAULT_PAGE_SIZE = 100;
constexpr std::uint32_t MAX_PAGE_SIZE = 500;
constexpr double MAX_SAFE_INTEGER = 9007199254740991.0;

std::string historyError(std::string_view code) { return "ClipboardHistory/" + std::string(code); }

bool validTimestamp(std::optional<double> value) {
  return !value || (std::abs(*value) <= MAX_SAFE_INTEGER && std::trunc(*value) == *value);
}

std::optional<std::int64_t> toTimestamp(std::optional<double> value) {
  return value.transform([](double seconds) { return static_cast<std::int64_t>(seconds); });
}

bool validMimeType(std::string_view value) {
  return !value.empty() && value.find_first_of(std::string_view{"\r\n\0", 3}) == std::string_view::npos;
}

std::optional<std::vector<ClipboardDataOffer>>
decodeOffers(const std::vector<tsapi::ClipboardHistoryOfferInput> &offers) {
  std::vector<ClipboardDataOffer> result;
  result.reserve(offers.size());
  for (const auto &offer : offers) {
    if (!validMimeType(offer.mimeType)) return std::nullopt;
    auto data = QByteArray::fromBase64Encoding(QByteArray::fromStdString(offer.base64),
                                               QByteArray::AbortOnBase64DecodingErrors);
    if (!data) return std::nullopt;
    result.emplace_back(QString::fromStdString(offer.mimeType), *std::move(data));
  }
  return result;
}

tsapi::ClipboardHistoryKind historyKind(ClipboardOfferKind kind) {
  switch (kind) {
  case ClipboardOfferKind::Text:
    return tsapi::ClipboardHistoryKind::Text;
  case ClipboardOfferKind::Link:
    return tsapi::ClipboardHistoryKind::Link;
  case ClipboardOfferKind::Image:
    return tsapi::ClipboardHistoryKind::Image;
  case ClipboardOfferKind::File:
    return tsapi::ClipboardHistoryKind::File;
  default:
    return tsapi::ClipboardHistoryKind::Unknown;
  }
}

template <typename Entry> tsapi::ClipboardHistoryInfo historyInfo(const Entry &entry) {
  return {
      .id = entry.id.toStdString(),
      .createdAt = static_cast<double>(entry.createdAt),
      .updatedAt = static_cast<double>(entry.updatedAt),
      .pinnedAt = entry.pinnedAt.transform([](std::int64_t value) { return static_cast<double>(value); }),
      .sourceApp = entry.sourceApp.transform([](const QString &app) { return app.toStdString(); }),
      .preferredMimeType = entry.preferredMimeType.toStdString(),
      .kind = historyKind(entry.kind),
      .textPreview = entry.textPreview.toStdString(),
      .keywords = entry.keywords.toStdString(),
      .keywordsGenerated = entry.keywordsGenerated,
      .contentHash = entry.md5sum.toStdString(),
  };
}

ClipboardHistoryChange::Origin mutationOrigin(std::optional<tsapi::ClipboardHistoryMutationOrigin> origin) {
  return origin == tsapi::ClipboardHistoryMutationOrigin::Import ? ClipboardHistoryChange::Origin::Import
                                                                 : ClipboardHistoryChange::Origin::Local;
}

std::string_view readErrorCode(ClipboardService::SelectionReadError::Code code) {
  using Code = ClipboardService::SelectionReadError::Code;
  switch (code) {
  case Code::SelectionNotFound:
    return "SelectionNotFound";
  case Code::OfferNotFound:
    return "OfferNotFound";
  case Code::DataUnavailable:
    return "DataUnavailable";
  case Code::DataCorrupted:
    return "DataCorrupted";
  case Code::DecryptionRequired:
    return "DecryptionRequired";
  case Code::DecryptionFailed:
    return "DecryptionFailed";
  case Code::DatabaseError:
    return "DatabaseError";
  }
  std::unreachable();
}

tsapi::ClipboardHistoryOperation historyOperation(ClipboardHistoryChange::Operation operation) {
  using Operation = ClipboardHistoryChange::Operation;
  switch (operation) {
  case Operation::Inserted:
    return tsapi::ClipboardHistoryOperation::Inserted;
  case Operation::Updated:
    return tsapi::ClipboardHistoryOperation::Updated;
  case Operation::Removed:
    return tsapi::ClipboardHistoryOperation::Removed;
  }
  std::unreachable();
}

tsapi::ClipboardHistoryOrigin historyOrigin(ClipboardHistoryChange::Origin origin) {
  using Origin = ClipboardHistoryChange::Origin;
  switch (origin) {
  case Origin::Capture:
    return tsapi::ClipboardHistoryOrigin::Capture;
  case Origin::Import:
    return tsapi::ClipboardHistoryOrigin::Import;
  case Origin::Local:
    return tsapi::ClipboardHistoryOrigin::Local;
  case Origin::Eviction:
    return tsapi::ClipboardHistoryOrigin::Eviction;
  }
  std::unreachable();
}

tsapi::ClipboardHistoryChange historyEvent(const ClipboardHistoryChange &change) {
  using Native = ClipboardHistoryChange::Field;
  using Wire = tsapi::ClipboardHistoryField;
  constexpr auto FIELD_MAP = std::to_array<std::pair<Native, Wire>>({
      {Native::Offers, Wire::Offers},
      {Native::Recency, Wire::Recency},
      {Native::Pin, Wire::Pin},
      {Native::Keywords, Wire::Keywords},
      {Native::GeneratedMetadata, Wire::GeneratedMetadata},
  });

  tsapi::ClipboardHistoryChange result{
      .operation = historyOperation(change.operation),
      .origin = historyOrigin(change.origin),
  };
  result.selectionIds.reserve(change.selectionIds.size());
  for (const auto &id : change.selectionIds)
    result.selectionIds.emplace_back(id.toStdString());
  if (change.fields) result.fields.reserve(FIELD_MAP.size());
  for (const auto &[native, wire] : FIELD_MAP) {
    if (change.fields.testFlag(native)) result.fields.emplace_back(wire);
  }
  return result;
}

} // namespace

tsapi::Result<tsapi::ClipboardHistoryPage>::Future
ExtClipboardService::listHistory(std::optional<std::string> cursor, std::optional<std::uint32_t> limit) {
  using Result = tsapi::Result<tsapi::ClipboardHistoryPage>;
  const auto size = limit.value_or(DEFAULT_PAGE_SIZE);
  if (size == 0 || size > MAX_PAGE_SIZE) return Result::fail(historyError("InvalidInput"));

  return m_clipboard.listHistorySelections(QString::fromStdString(cursor.value_or("")), size)
      .then(QtFuture::Launch::Async, [](std::expected<ClipboardHistoryPage, QString> page) -> Result::Type {
        if (!page) return std::unexpected(historyError("DatabaseError"));
        tsapi::ClipboardHistoryPage result{
            .nextCursor = page->nextCursor.transform([](const QString &id) { return id.toStdString(); }),
        };
        result.entries.reserve(page->entries.size());
        for (const auto &entry : page->entries) {
          tsapi::ClipboardHistorySummary summary{.info = historyInfo(entry)};
          summary.offers.reserve(entry.offers.size());
          for (const auto &offer : entry.offers) {
            summary.offers.emplace_back(offer.mimeType.toStdString(), static_cast<double>(offer.size),
                                        offer.md5sum.toStdString());
          }
          result.entries.emplace_back(std::move(summary));
        }
        return result;
      });
}

tsapi::Result<tsapi::ClipboardHistoryReadResult>::Future
ExtClipboardService::readHistory(std::string id, std::optional<std::vector<std::string>> mimeTypes) {
  using Result = tsapi::Result<tsapi::ClipboardHistoryReadResult>;
  if (id.empty()) return Result::fail(historyError("InvalidInput"));
  std::vector<QString> formats;
  if (mimeTypes) {
    formats.reserve(mimeTypes->size());
    for (const auto &type : *mimeTypes) {
      if (!validMimeType(type)) return Result::fail(historyError("InvalidInput"));
      formats.emplace_back(QString::fromStdString(type));
    }
  }

  return m_clipboard.readSelectionOffersAsync(QString::fromStdString(id), std::move(formats))
      .then(QtFuture::Launch::Async,
            [](std::expected<ClipboardHistorySelection, ClipboardService::SelectionReadError> result)
                -> Result::Type {
              if (!result) {
                using Code = ClipboardService::SelectionReadError::Code;
                if (result.error().code == Code::SelectionNotFound)
                  return tsapi::ClipboardHistoryReadResult{};
                return std::unexpected(historyError(readErrorCode(result.error().code)));
              }
              tsapi::ClipboardHistoryEntry entry{.info = historyInfo(*result)};
              entry.offers.reserve(result->offers.size());
              for (const auto &offer : result->offers) {
                entry.offers.emplace_back(offer.mimeType.toStdString(), offer.md5sum.toStdString(),
                                          offer.data.toBase64().toStdString());
              }
              return tsapi::ClipboardHistoryReadResult{.entry = std::move(entry)};
            });
}

tsapi::Result<bool>::Future ExtClipboardService::copyHistory(std::string id) {
  using Result = tsapi::Result<bool>;
  if (id.empty()) return Result::fail(historyError("InvalidInput"));

  return m_clipboard.readSelectionOffersAsync(QString::fromStdString(id), {})
      .then(this,
            [this](std::expected<ClipboardHistorySelection, ClipboardService::SelectionReadError> selection)
                -> Result::Type {
              if (!selection) {
                const auto code = selection.error().code;
                if (code == ClipboardService::SelectionReadError::Code::SelectionNotFound) return false;
                return std::unexpected(historyError(readErrorCode(code)));
              }
              if (!m_clipboard.copyHistorySelection(*std::move(selection))) {
                return std::unexpected(historyError("WriteFailed"));
              }
              return true;
            });
}

tsapi::Result<tsapi::ClipboardHistoryInsertResult>::Future
ExtClipboardService::insertHistory(tsapi::ClipboardHistoryInsert entry) {
  using Result = tsapi::Result<tsapi::ClipboardHistoryInsertResult>;
  if (!validTimestamp(entry.createdAt) || !validTimestamp(entry.updatedAt) ||
      !validTimestamp(entry.pinnedAt)) {
    return Result::fail(historyError("InvalidInput"));
  }
  auto offers = decodeOffers(entry.offers);
  if (!offers) return Result::fail(historyError("InvalidOffers"));
  ClipboardSelection selection{
      .offers = std::move(*offers),
      .sourceApp =
          entry.sourceApp.transform([](const std::string &app) { return QString::fromStdString(app); }),
  };
  const auto createdAt = toTimestamp(entry.createdAt).value_or(QDateTime::currentSecsSinceEpoch());
  return m_clipboard
      .insertSelection(std::move(selection),
                       {.createdAt = createdAt,
                        .updatedAt = toTimestamp(entry.updatedAt).value_or(createdAt),
                        .pinnedAt = toTimestamp(entry.pinnedAt),
                        .keywords = QString::fromStdString(entry.keywords.value_or(""))})
      .then([](ClipboardService::InsertSelectionResult result) -> Result::Type {
        if (!result) {
          using Code = ClipboardService::SelectionInsertionError::Code;
          return std::unexpected(historyError(
              result.error().code == Code::InvalidOffers ? "InvalidOffers" : "PersistenceError"));
        }
        return tsapi::ClipboardHistoryInsertResult{.id = result->id.toStdString(),
                                                   .inserted = result->inserted};
      });
}

tsapi::Result<bool>::Future
ExtClipboardService::updateHistory(std::string id, tsapi::ClipboardHistoryUpdate patch,
                                   std::optional<tsapi::ClipboardHistoryMutationOrigin> origin) {
  using Result = tsapi::Result<bool>;
  const bool clearPin = patch.clearPin.value_or(false);
  if (id.empty() || !validTimestamp(patch.updatedAt) || !validTimestamp(patch.pinnedAt) ||
      (clearPin && patch.pinnedAt)) {
    return Result::fail(historyError("InvalidInput"));
  }

  ClipboardSelectionUpdate update{
      .keywords =
          patch.keywords.transform([](const std::string &value) { return QString::fromStdString(value); }),
      .updatedAt = toTimestamp(patch.updatedAt),
  };
  if (clearPin || patch.pinnedAt) update.pinnedAt.emplace(toTimestamp(patch.pinnedAt));
  if (patch.offers) {
    update.offers = decodeOffers(*patch.offers);
    if (!update.offers) return Result::fail(historyError("InvalidOffers"));
  }
  const auto result =
      m_clipboard.updateSelection(QString::fromStdString(id), std::move(update), mutationOrigin(origin));
  if (result) return Result::ok(true);
  using Error = ClipboardService::SelectionUpdateError;
  switch (result.error()) {
  case Error::SelectionNotFound:
    return Result::ok(false);
  case Error::InvalidOffers:
    return Result::fail(historyError("InvalidOffers"));
  case Error::PersistenceError:
    return Result::fail(historyError("PersistenceError"));
  }
  std::unreachable();
}

tsapi::Result<bool>::Future
ExtClipboardService::removeHistory(std::string id,
                                   std::optional<tsapi::ClipboardHistoryMutationOrigin> origin) {
  using Result = tsapi::Result<bool>;
  if (id.empty()) return Result::fail(historyError("InvalidInput"));
  const auto removed = m_clipboard.removeSelection(QString::fromStdString(id), mutationOrigin(origin));
  if (removed) return Result::ok(true);
  if (removed.error() == ClipboardRemovalError::SelectionNotFound) return Result::ok(false);
  return Result::fail(historyError("DatabaseError"));
}

ExtClipboardService::Void::Future ExtClipboardService::setHistoryEvents(bool enabled) {
  if (enabled && !m_historyConnection) {
    m_historyConnection =
        connect(&m_clipboard, &ClipboardService::historyChanged, this,
                [this](const ClipboardHistoryChange &change) { emithistoryChanged(historyEvent(change)); });
  } else if (!enabled && m_historyConnection) {
    disconnect(m_historyConnection);
    m_historyConnection = {};
  }
  return Void::ok();
}
