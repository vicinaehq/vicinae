#include <algorithm>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <limits>
#include <utility>
#include <QBuffer>
#include <QClipboard>
#include <QCryptographicHash>
#include <QDataStream>
#include <QDateTime>
#include <QFile>
#include <QGuiApplication>
#include <QImage>
#include <QImageReader>
#include <QPromise>
#include <QSaveFile>
#include <QScopeGuard>
#include <QtConcurrent/QtConcurrentRun>
#include <QUuid>
#include "clipboard-service.hpp"
#include "clipboard-server-factory.hpp"
#include "common/clipboard-formats.hpp"
#include "common/enumerate.hpp"
#include "common/types.hpp"
#include "fuzzy/fuzzy-searchable.hpp"
#include "services/ai/background-queue.hpp"
#include "services/app-runtime/app-runtime.hpp"
#include "services/app-service/app-service.hpp"
#include "services/clipboard/clipboard-db.hpp"
#include "services/clipboard/clipboard-encrypter.hpp"
#include "services/clipboard/clipboard-image-labels.hpp"
#include "services/clipboard/clipboard-mime.hpp"
#include "services/clipboard/clipboard-server.hpp"
#include "services/clipboard/selection-mime-data.hpp"
#include "utils.hpp"
#include "vicinae.hpp"
#ifdef Q_OS_LINUX
#include "data-control/data-control-clipboard-server.hpp"
#include "gnome/gnome-clipboard-server.hpp"
#include "x11/x11-clipboard-server.hpp"
#endif
#ifdef Q_OS_MACOS
#include "macos/macos-clipboard-server.hpp"
#endif
#ifdef Q_OS_WIN
#include "windows/windows-clipboard-server.hpp"
#endif

namespace fs = std::filesystem;
using HistoryChange = ClipboardHistoryChange;

static QString hashOfferData(const QByteArray &data) {
  return QString::fromLatin1(QCryptographicHash::hash(data, QCryptographicHash::Md5).toHex());
}

bool ClipboardService::setPinned(const QString &id, bool pinned) {
  const std::scoped_lock writeLock(m_historyWriteMutex);
  if (!openDatabase().setPinned(id, pinned)) { return false; }

  postHistoryChange({.operation = HistoryChange::Operation::Updated,
                     .selectionIds = {id},
                     .fields = HistoryChange::Field::Pin});

  return true;
}

bool ClipboardService::clear() {
  QGuiApplication::clipboard()->clear();
  return true;
}

bool ClipboardService::supportsMonitoring() const { return m_clipboardServer->id() != "dummy"; }

bool ClipboardService::copyContent(Clipboard::Content content, const Clipboard::CopyOptions &options) {
  const auto visitor = overloads{
      [&](const Clipboard::Html &html) { return copyHtml(html, options); },
      [&](const Clipboard::File &file) { return copyFile(file.path, options); },
      [&](const Clipboard::Urls &urls) { return copyUrls(urls.values, options); },
      [&](const Clipboard::Text &text) { return copyText(text.text, options); },
      [&](ClipboardSelection &&selection) { return copySelection(std::move(selection), options); },
      [&](const Clipboard::SelectionRecordHandle &handle) { return copySelectionRecord(handle.id, options); },
      [](const auto &dummy) {
        qWarning() << "attempt to copy NoData content";
        return false;
      },
  };

  return std::visit(visitor, content);
}

bool ClipboardService::pastesAsText(const Clipboard::Content &content) const {
  const auto isPlainText = [](const QString &mimeType) {
    return std::ranges::any_of(Clipboard::PLAIN_TEXT_MIME_TYPES,
                               [&](const char *type) { return mimeType == QLatin1StringView(type); });
  };
  const auto classify = [](ClipboardOfferKind kind, bool hasPlainText) {
    return kind != ClipboardOfferKind::Image && (kind != ClipboardOfferKind::File || hasPlainText);
  };
  const auto visitor = overloads{
      [](const Clipboard::File &) { return false; },
      [](const Clipboard::Urls &) { return false; },
      [&](const Clipboard::SelectionRecordHandle &handle) {
        const auto record = openDatabase().findSelection(handle.id);
        if (!record) return true;
        return classify(record->kind, std::ranges::any_of(record->offers, isPlainText,
                                                          &ClipboardSelectionOfferRecord::mimeType));
      },
      [&](const ClipboardSelection &selection) {
        const auto it = std::ranges::find(selection.offers, getSelectionPreferredMimeType(selection),
                                          &ClipboardDataOffer::mimeType);
        const auto kind = it != selection.offers.end() ? getKind(*it) : ClipboardOfferKind::Unknown;
        return classify(kind, Clipboard::findPlainTextOffer(selection) != selection.offers.end());
      },
      [](const auto &) { return true; },
  };

  return std::visit(visitor, content);
}

bool ClipboardService::copyFile(const std::filesystem::path &path, const Clipboard::CopyOptions &options) {
  QMimeData *data = new QMimeData;

  data->setUrls({QUrl::fromLocalFile(QString::fromStdString(path.string()))});

  return copyQMimeData(data, options);
}

bool ClipboardService::copyUrls(const std::vector<QUrl> &urls, const Clipboard::CopyOptions &options) {
  auto data = Clipboard::mimeDataForContent(Clipboard::Urls{urls});

  return copyQMimeData(data.release(), options);
}

void ClipboardService::setEncryptionKey(std::optional<db::EncryptionKey> key) {
  m_historyWritePool.waitForDone();

  if (key) {
    m_encrypter = std::make_unique<ClipboardEncrypter>(
        QByteArray(reinterpret_cast<const char *>(key->data()), key->size()));
  } else {
    m_encrypter.reset();
  }
}

bool ClipboardService::isEncryptionReady() const { return m_encrypter.get(); }

void ClipboardService::setIgnorePasswords(bool value) { m_ignorePasswords = value; }

void ClipboardService::setIgnoredApps(std::vector<std::string> ids) { m_ignoredApps = std::move(ids); }

std::optional<QString> ClipboardService::resolveSourceApp(const std::optional<QString> &sourceApp) const {
  if (sourceApp && !sourceApp->isEmpty()) {
    if (auto app = m_appService.find(*sourceApp)) return app->id();
    return sourceApp;
  }
  if (auto app = m_appRuntime.frontmostApp()) return app->id();
  return std::nullopt;
}

void ClipboardService::setHistoryEvictionThreshold(std::optional<std::chrono::seconds> threshold,
                                                   bool preserveTaggedSelections) {
  if (threshold == m_evictionThreshold && preserveTaggedSelections == m_preserveTaggedSelections) return;

  m_evictionThreshold = threshold;
  m_preserveTaggedSelections = preserveTaggedSelections;
  constexpr auto MISCONFIGURATION_GRACE_DELAY = std::chrono::seconds(60);

  m_historyEvictionTimer.stop();

  if (m_evictionThreshold) m_historyEvictionTimer.start(MISCONFIGURATION_GRACE_DELAY);
}

void ClipboardService::armEvictionTimer(std::optional<int64_t> oldestTimestamp) {
  using namespace std::chrono;
  using namespace std::chrono_literals;

  constexpr auto maxDelay = duration_cast<seconds>(6h);

  if (!m_evictionThreshold || !oldestTimestamp) return;

  const auto now = QDateTime::currentSecsSinceEpoch();
  const auto delay = std::clamp(static_cast<double>(*oldestTimestamp) - static_cast<double>(now) +
                                    static_cast<double>(m_evictionThreshold->count()) + 1.0,
                                1.0, static_cast<double>(maxDelay.count()));
  const auto interval = duration_cast<milliseconds>(duration<double>(delay));
  if (!m_historyEvictionTimer.isActive() || interval < m_historyEvictionTimer.remainingTimeAsDuration()) {
    m_historyEvictionTimer.start(interval);
  }
}

void ClipboardService::pauseEviction() { m_evictionPaused = true; }

void ClipboardService::resumeEviction() {
  m_evictionPaused = false;
  if (std::exchange(m_evictionDeferred, false)) runEvictionPass();
}

void ClipboardService::runEvictionPass() {
  if (!m_evictionThreshold) return;

  if (m_evictionPaused) {
    m_evictionDeferred = true;
    return;
  }

  // this can be expensive, so we run it in a separate thread
  m_historyWritePool.start([this, t = *m_evictionThreshold, preserve = m_preserveTaggedSelections]() {
    const std::scoped_lock writeLock(m_historyWriteMutex);
    auto db = openDatabase();
    auto evicted = db.evictOlderThan(t, preserve);
    const auto oldest = db.oldestEvictableTimestamp(preserve);
    if (!evicted) {
      qWarning() << "Failed to evict clipboard selections";
      QMetaObject::invokeMethod(this, [this, oldest] { armEvictionTimer(oldest); }, Qt::QueuedConnection);
      return;
    }

    removeOfferFiles(evicted->offers);
    if (!evicted->selections.empty())
      qInfo() << "Evicted clipboard selections:" << evicted->selections.size();

    QMetaObject::invokeMethod(
        this,
        [this, oldest, selections = std::move(evicted->selections)]() mutable {
          for (const auto &id : selections) {
            removeExport(id);
          }
          armEvictionTimer(oldest);
          if (!selections.empty()) {
            emit historyChanged({.operation = HistoryChange::Operation::Removed,
                                 .selectionIds = std::move(selections),
                                 .origin = HistoryChange::Origin::Eviction});
          }
        },
        Qt::QueuedConnection);
  });
}

void ClipboardService::setMonitoring(bool value) {
  if (m_monitoring == value) return;

  bool ok = true;

  if (value) {
    qInfo() << "Starting clipboard server" << m_clipboardServer->id();
    ok = m_clipboardServer->start();
    if (ok) {
      qInfo() << "Clipboard server" << m_clipboardServer->id() << "started successfully.";
    } else {
      qWarning() << "Failed to start clipboard server" << m_clipboardServer->id();
    }
  } else {
    qInfo() << "Stopping clipboard server" << m_clipboardServer->id();
    ok = m_clipboardServer->stop();
    if (ok) {
      qInfo() << "Clipboard server" << m_clipboardServer->id() << "stopped successfully.";
    } else {
      qWarning() << "Failed to stop clipboard server" << m_clipboardServer->id();
    }
  }

  if (!ok) return;

  if (!value) m_selectionObservedAt.reset();
  m_monitoring = value;
  emit monitoringChanged(value);
}

bool ClipboardService::monitoring() const { return m_monitoring; }

bool ClipboardService::copyHtml(const Clipboard::Html &data, const Clipboard::CopyOptions &options) {
  auto mimeData = new QMimeData;

  mimeData->setData("text/html", data.html.toUtf8());

  if (auto text = data.text) mimeData->setData("text/plain", text->toUtf8());

  return copyQMimeData(mimeData, options);
}

bool ClipboardService::copyText(const QString &text, const Clipboard::CopyOptions &options) {
  auto mimeData = new QMimeData;

  mimeData->setData("text/plain", text.toUtf8());
  mimeData->setData("text/plain;charset=utf-8", text.toUtf8());

  return copyQMimeData(mimeData, options);
}

void ClipboardService::scheduleClipboardRestore(int delayMs) {
  if (!m_lastSelection || m_lastSelection->offers.empty()) return;

  m_restoreTimer.stop();
  m_restoreTimer.setSingleShot(true);
  m_restoreTimer.setInterval(delayMs);
  m_restoreTimer.disconnect();
  connect(&m_restoreTimer, &QTimer::timeout, this, &ClipboardService::restoreClipboard);
  m_restoreTimer.start();
}

static void rerankByPreviewMatch(std::vector<ClipboardHistoryEntry> &entries, const QString &queryText) {
  auto const utf8 = queryText.toUtf8();
  fuzzy::Query const query{std::string_view(utf8.constData(), static_cast<size_t>(utf8.size()))};

  if (query.empty()) return;

  std::vector<Scored<ClipboardHistoryEntry>> scored;
  scored.reserve(entries.size());

  for (auto &entry : entries) {
    auto const preview = entry.textPreview.toUtf8();
    auto const match = fuzzy::scoreWeighted(
        {{std::string_view(preview.constData(), static_cast<size_t>(preview.size())), 1.0}}, query);
    scored.push_back({.data = std::move(entry), .score = match.accepted() ? match.score : -1});
  }

  std::ranges::stable_sort(scored, std::greater{});
  std::ranges::transform(scored, entries.begin(), [](auto &s) { return std::move(s.data); });
}

QFuture<PaginatedResponse<ClipboardHistoryEntry>>
ClipboardService::listAll(int limit, int offset, const ClipboardListSettings &opts) const {
  return QtConcurrent::run([db = m_readDb, opts, limit, offset]() {
    auto response = db->query(limit, offset, opts);
    rerankByPreviewMatch(response.data, opts.query);
    return response;
  });
}

ClipboardOfferKind ClipboardService::getKind(const ClipboardDataOffer &offer) {
  if (offer.mimeType == "text/uri-list") {
    QString const text = offer.data;
    auto uris = text.split("\r\n", Qt::SkipEmptyParts);
    auto isLocalFile = [](const QString &uri) { return QUrl(uri).isLocalFile(); };
    if (!uris.isEmpty() && std::ranges::all_of(uris, isLocalFile)) return ClipboardOfferKind::File;
    return ClipboardOfferKind::Text;
  }

  if (offer.mimeType.startsWith("image/")) { return ClipboardOfferKind::Image; }
  if (offer.mimeType == "text/html") { return ClipboardOfferKind::Text; }

  if (Utils::isTextMimeType(offer.mimeType)) {
    auto url = QUrl::fromEncoded(offer.data, QUrl::StrictMode);

    if (url.isLocalFile()) { return ClipboardOfferKind::File; }
    if (!url.scheme().isEmpty()) { return ClipboardOfferKind::Link; }

    return ClipboardOfferKind::Text;
  }

  return ClipboardOfferKind::Unknown;
}

QString ClipboardService::getSelectionPreferredMimeType(const ClipboardSelection &selection) {
  auto uriIt = std::ranges::find_if(selection.offers, [](const auto &offer) {
    return offer.mimeType == "text/uri-list" && !offer.data.isEmpty();
  });
  if (uriIt != selection.offers.end() && getKind(*uriIt) == ClipboardOfferKind::File) {
    return uriIt->mimeType;
  }

  auto imageIt = std::ranges::find_if(selection.offers, [](const auto &offer) {
    return offer.mimeType.startsWith("image/") && !offer.data.isEmpty();
  });

  auto isRemoteUrl = [](const QByteArray &data) {
    auto url = QUrl::fromEncoded(data.trimmed(), QUrl::StrictMode);
    return url.scheme().length() > 1 && !url.isLocalFile();
  };

  if (auto it = Clipboard::findPlainTextOffer(selection); it != selection.offers.end()) {
    if (imageIt == selection.offers.end() || !isRemoteUrl(it->data)) return it->mimeType;
  }

  if (imageIt != selection.offers.end()) return imageIt->mimeType;

  auto htmlIt = std::ranges::find_if(selection.offers, [](const auto &offer) {
    return offer.mimeType == "text/html" && !offer.data.isEmpty();
  });
  if (htmlIt != selection.offers.end()) return htmlIt->mimeType;

  auto fallbackIt = std::ranges::find_if(selection.offers, [](const auto &offer) {
    return !offer.mimeType.startsWith("text/_moz_html") && !offer.data.isEmpty();
  });
  if (fallbackIt != selection.offers.end()) return fallbackIt->mimeType;

  if (!selection.offers.empty()) return selection.offers.front().mimeType;

  return {};
}

std::expected<void, ClipboardRemovalError> ClipboardService::removeSelection(const QString &selectionId,
                                                                             HistoryChange::Origin origin) {
  const std::scoped_lock writeLock(m_historyWriteMutex);
  auto deletedOffers = openDatabase().removeSelection(selectionId);
  if (!deletedOffers) {
    if (deletedOffers.error() == ClipboardRemovalError::DatabaseError) {
      qWarning() << "Failed to delete clipboard selection" << selectionId;
    }
    return std::unexpected(deletedOffers.error());
  }

  removeOfferFiles(*deletedOffers);
  removeExport(selectionId);
  postHistoryChange(
      {.operation = HistoryChange::Operation::Removed, .selectionIds = {selectionId}, .origin = origin});
  return {};
}

std::expected<QByteArray, ClipboardService::OfferDecryptionError>
ClipboardService::decryptOffer(const QByteArray &data, ClipboardEncryptionType type) const {
  switch (type) {
  case ClipboardEncryptionType::Local: {
    if (!m_encrypter) { return std::unexpected(OfferDecryptionError::DecryptionRequired); }
    auto decryption = m_encrypter->decrypt(data);
    if (!decryption) { return std::unexpected(OfferDecryptionError::DecryptionFailed); }
    return decryption.value();
  }
  default:
    return data;
  }
}

std::expected<QByteArray, ClipboardService::OfferDecryptionError>
ClipboardService::getMainOfferData(const QString &selectionId) const {
  auto cdb = openDatabase();

  auto offer = cdb.findPreferredOffer(selectionId);

  if (!offer) {
    qWarning() << "Can't find preferred offer for selection" << selectionId;
    return std::unexpected(OfferDecryptionError::DataUnavailable);
  };

  fs::path const path = m_dataDir / offer->id.toStdString();

  QFile file(path);

  if (!file.open(QIODevice::ReadOnly)) {
    qWarning() << "Failed to open file at" << path;
    return std::unexpected(OfferDecryptionError::DataUnavailable);
  }

  return decryptOffer(file.readAll(), offer->encryption);
}

std::expected<fs::path, ClipboardService::OfferDecryptionError>
ClipboardService::exportMainOffer(const QString &selectionId, std::string_view fileName) {
  auto data = getMainOfferData(selectionId);

  if (!data) return std::unexpected(data.error());

  fs::path const dir = m_exportDir / selectionId.toStdString();
  std::error_code ec;

  fs::create_directories(dir, ec);
  fs::permissions(m_exportDir, fs::perms::owner_all, ec);

  fs::path path = dir / fileName;
  QFile file(path);

  if (!file.open(QIODevice::WriteOnly) ||
      !file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner) ||
      file.write(*data) != data->size()) {
    qWarning() << "Failed to export clipboard offer to" << path << ":" << file.errorString();
    return std::unexpected(OfferDecryptionError::DataUnavailable);
  }

  file.close();
  watchExport(selectionId, path);

  return path;
}

bool ClipboardService::replaceMainOfferData(const QString &selectionId, QByteArray data) {
  const std::scoped_lock writeLock(m_historyWriteMutex);
  auto cdb = openDatabase();
  const auto preferred = cdb.findPreferredOffer(selectionId);

  if (!preferred) return false;

  ClipboardDataOffer const offer{.mimeType = preferred->mimeType, .data = std::move(data)};
  std::vector<QString> staleOffers;
  std::optional<InsertClipboardOfferPayload> stored;

  const bool ok = cdb.transaction([&](ClipboardDatabase *db) {
    auto removed = db->clearSelectionOffers(selectionId);
    if (!removed) return false;
    staleOffers = std::move(*removed);

    stored = storeOffer(*db, selectionId, offer, offer.mimeType, hashOfferData(offer.data));

    if (!stored) return false;
    const OfferFingerprint fingerprint{stored->mimeType, stored->md5sum, stored->size};
    return db->setSelectionHash(selectionId, computeSelectionHash(std::span(&fingerprint, 1)), 1);
  });

  if (!ok) {
    if (stored) removeOfferFiles(std::span(&stored->id, 1));
    qWarning() << "Failed to replace the content of selection" << selectionId;
    return false;
  }

  removeOfferFiles(staleOffers);

  postHistoryChange({.operation = HistoryChange::Operation::Updated,
                     .selectionIds = {selectionId},
                     .fields = HistoryChange::Field::Offers});

  return true;
}

bool ClipboardService::replaceSelectionOffers(const QString &selectionId,
                                              std::vector<ClipboardDataOffer> offers) {
  return updateSelection(selectionId, {.offers = std::move(offers)}).has_value();
}

std::expected<void, ClipboardService::SelectionUpdateError>
ClipboardService::updateSelection(const QString &selectionId, ClipboardSelectionUpdate update,
                                  HistoryChange::Origin origin) {
  ClipboardSelection selection;
  std::optional<PreparedSelection> prepared;
  if (update.offers) {
    selection.offers = std::move(*update.offers);
    sanitizeSelection(selection);
    auto result = prepareSelection(selection);
    if (!result) return std::unexpected(SelectionUpdateError::InvalidOffers);
    prepared = std::move(*result);
  }

  const std::scoped_lock writeLock(m_historyWriteMutex);
  auto cdb = openDatabase();
  std::vector<QString> writtenOffers;
  writtenOffers.reserve(selection.offers.size());
  auto cleanup = qScopeGuard([&] { removeOfferFiles(writtenOffers); });
  std::vector<QString> staleOffers;
  auto error = SelectionUpdateError::PersistenceError;
  std::optional<std::int64_t> evictableAt;
  HistoryChange::Fields fields;

  const bool ok = cdb.transaction([&](ClipboardDatabase *db) {
    const auto lookup = db->readSelectionRecord(selectionId);
    if (!lookup) return false;
    if (!*lookup) {
      error = SelectionUpdateError::SelectionNotFound;
      return false;
    }
    const auto &existing = **lookup;

    if (prepared &&
        !db->setSelectionOfferMetadata(selectionId, prepared->hash, static_cast<int>(selection.offers.size()),
                                       prepared->preferredMimeType, prepared->kind)) {
      return false;
    }
    if (update.keywords && !db->setKeywords(selectionId, *update.keywords)) return false;
    if ((update.updatedAt || update.pinnedAt) &&
        !db->updateSelectionTimestamps(selectionId, update.updatedAt, update.pinnedAt)) {
      return false;
    }
    if (prepared) {
      auto removed = db->clearSelectionOffers(selectionId);
      if (!removed) return false;
      staleOffers = std::move(*removed);
      if (!storeSelectionOffers(*db, selectionId, selection, *prepared, writtenOffers)) return false;
      fields |= HistoryChange::Field::Offers;
      if (existing.keywordsGenerated) fields |= HistoryChange::Field::Keywords;
    }

    if (update.updatedAt || update.pinnedAt || update.keywords) {
      const auto pinnedAt = update.pinnedAt.value_or(existing.pinnedAt);
      const bool tagged = update.keywords ? !update.keywords->isEmpty()
                                          : !existing.keywordsGenerated && !existing.keywords.isEmpty();
      if (!m_preserveTaggedSelections || (!pinnedAt && !tagged)) {
        evictableAt = update.updatedAt.value_or(existing.updatedAt);
      }
    }
    return true;
  });
  if (!ok) return std::unexpected(error);
  cleanup.dismiss();

  if (prepared) {
    removeOfferFiles(staleOffers);
    removeExport(selectionId);
  }
  if (update.keywords) fields |= HistoryChange::Field::Keywords;
  if (update.pinnedAt) fields |= HistoryChange::Field::Pin;
  if (update.updatedAt) fields |= HistoryChange::Field::Recency;
  if (fields) {
    postHistoryChange({.operation = HistoryChange::Operation::Updated,
                       .selectionIds = {selectionId},
                       .origin = origin,
                       .fields = fields});
  }
  armEvictionTimer(evictableAt);
  return {};
}

void ClipboardService::watchExport(const QString &selectionId, const fs::path &path) {
  m_exports.insert_or_assign(selectionId, path);
  m_exportWatcher.addPath(QString::fromStdString(path.parent_path().string()));
  m_exportWatcher.addPath(QString::fromStdString(path.string()));
}

void ClipboardService::removeExport(const QString &selectionId) {
  const auto it = m_exports.find(selectionId);

  if (it == m_exports.end()) return;

  std::error_code ec;

  m_exportWatcher.removePath(QString::fromStdString(it->second.string()));
  m_exportWatcher.removePath(QString::fromStdString(it->second.parent_path().string()));
  fs::remove_all(it->second.parent_path(), ec);
  m_exports.erase(it);
}

void ClipboardService::markExportChanged(const QString &selectionId) {
  if (!std::ranges::contains(m_changedExports, selectionId)) m_changedExports.emplace_back(selectionId);
  m_exportDebounce.start();
}

void ClipboardService::syncChangedExports() {
  for (const auto &selectionId : std::exchange(m_changedExports, {})) {
    const auto it = m_exports.find(selectionId);

    if (it == m_exports.end()) continue;

    // editors that save by renaming a new file over the old one drop the file watch
    m_exportWatcher.addPath(QString::fromStdString(it->second.string()));

    QFile file(it->second);

    if (!file.open(QIODevice::ReadOnly)) continue;

    auto data = file.readAll();

    if (data.trimmed().isEmpty()) continue;

    const auto current = getMainOfferData(selectionId);

    if (!current || *current == data) continue;

    replaceMainOfferData(selectionId, std::move(data));
  }
}

QString ClipboardService::computeSelectionHash(std::span<const OfferFingerprint> fingerprints) {
  QByteArray identity;
  QDataStream stream(&identity, QIODevice::WriteOnly);
  stream.setVersion(QDataStream::Qt_6_0);
  for (const auto &offer : fingerprints) {
    stream << offer.mimeType.toUtf8() << quint64(offer.size) << offer.md5sum.toLatin1();
  }
  return hashOfferData(identity);
}

QString ClipboardService::computeSelectionHash(const ClipboardSelectionRecord &record) {
  std::vector<OfferFingerprint> fingerprints;
  fingerprints.reserve(record.offers.size());
  for (const auto &offer : record.offers) {
    fingerprints.emplace_back(offer.mimeType, offer.md5sum, offer.size);
  }
  std::ranges::sort(fingerprints, {}, &OfferFingerprint::mimeType);
  return computeSelectionHash(fingerprints);
}

template <typename Offer>
ClipboardHistorySelectionWithOffers<Offer>
ClipboardService::historySelectionFromRecord(ClipboardSelectionRecord &record) {
  return {
      .id = std::move(record.id),
      .createdAt = record.createdAt,
      .updatedAt = record.updatedAt,
      .pinnedAt = record.pinnedAt,
      .sourceApp = std::move(record.source),
      .preferredMimeType = std::move(record.preferredMimeType),
      .textPreview = std::move(record.textPreview),
      .kind = record.kind,
      .keywords = std::move(record.keywords),
      .keywordsGenerated = record.keywordsGenerated,
      .md5sum = computeSelectionHash(record),
  };
}

bool ClipboardService::isClearSelection(const ClipboardSelection &selection) const {
  return std::ranges::all_of(selection.offers, [](const auto &offer) { return offer.data.isEmpty(); });
}

std::optional<QSize> ClipboardService::readImageSize(const ClipboardDataOffer &offer) {
  QBuffer buffer;
  QImageReader const reader(&buffer);

  buffer.setData(offer.data);
  if (auto size = reader.size(); size.isValid()) { return size; }
  return std::nullopt;
}

QString ClipboardService::getOfferImageSearchText(const ClipboardDataOffer &offer) {
  if (auto size = readImageSize(offer)) {
    return QStringLiteral("image %1x%2").arg(size->width()).arg(size->height());
  }
  return QStringLiteral("image");
}

QString ClipboardService::getOfferFileSearchText(const ClipboardDataOffer &offer) {
  QString const text = offer.data;
  auto const uris = text.split("\r\n", Qt::SkipEmptyParts);
  QStringList paths;

  paths.reserve(uris.size() + 1);
  paths << QStringLiteral("file");
  for (const QString &uri : uris) {
    QUrl const url(uri);
    paths << (url.isLocalFile() ? url.toLocalFile() : uri);
  }

  return paths.join('\n');
}

QString ClipboardService::getOfferTextPreview(const ClipboardDataOffer &offer) {
  switch (getKind(offer)) {
  case ClipboardOfferKind::Text:
  case ClipboardOfferKind::Link:
  case ClipboardOfferKind::File:
    return offer.data.simplified().mid(0, 50);
  case ClipboardOfferKind::Image: {
    if (auto size = readImageSize(offer)) {
      return tr("Image (%1x%2)").arg(size->width()).arg(size->height());
    }
    return tr("Image");
  }
  default:
    return tr("Unknown");
  }
}

std::optional<QString> ClipboardService::retrieveKeywords(const QString &id) {
  return openDatabase().retrieveKeywords(id);
}

bool ClipboardService::setKeywords(const QString &id, const QString &keywords) {
  const std::scoped_lock writeLock(m_historyWriteMutex);
  if (!openDatabase().setKeywords(id, keywords)) return false;

  postHistoryChange({.operation = HistoryChange::Operation::Updated,
                     .selectionIds = {id},
                     .fields = HistoryChange::Field::Keywords});

  return true;
}

bool ClipboardService::applyGeneratedMetadata(const QString &id, const QString &title,
                                              const QString &keywords) {
  const std::scoped_lock writeLock(m_historyWriteMutex);
  const auto keywordsUpdated = openDatabase().applyGeneratedMetadata(id, title, keywords);
  if (!keywordsUpdated) return false;

  HistoryChange::Fields fields = HistoryChange::Field::GeneratedMetadata;
  if (*keywordsUpdated) fields |= HistoryChange::Field::Keywords;
  postHistoryChange({.operation = HistoryChange::Operation::Updated, .selectionIds = {id}, .fields = fields});

  return true;
}

void ClipboardService::setImageTaggingModel(std::optional<std::string> model) {
  m_imageTaggingModel = std::move(model);
  if (!m_imageTaggingModel) m_aiQueue.cancel(this);
}

void ClipboardService::tagInsertedImage(const QString &id) {
  if (!m_imageTaggingModel) return;

  auto image = getMainOfferData(id);
  if (!image) return;

  const auto applyLabels = [this, id](const AI::Result<QString> &response) {
    if (!response) {
      qWarning() << "Failed to tag clipboard image:" << response.error().c_str();
      return;
    }

    if (const auto labels = ClipboardImageLabels::parse(*response)) {
      applyGeneratedMetadata(id, labels->title, labels->keywords);
    } else {
      qWarning() << "Failed to tag clipboard image: the model did not follow the expected format";
    }
  };

  QtConcurrent::run(ClipboardImageLabels::request, *m_imageTaggingModel, std::move(*image))
      .then(this, [this, applyLabels](std::optional<TextRewrite::Request> request) {
        if (!request || !m_imageTaggingModel) return;

        if (!m_aiQueue.submit(std::move(*request), this, applyLabels)) {
          qWarning() << "Too many AI requests are waiting, leaving a clipboard image untagged";
        }
      });
}

ClipboardSelection &ClipboardService::sanitizeSelection(ClipboardSelection &selection) {
  {
    std::ranges::stable_sort(selection.offers, [](auto &&a, auto &&b) {
      return std::ranges::lexicographical_compare(a.mimeType, b.mimeType);
    });
    const auto [first, last] =
        std::ranges::unique(selection.offers, [](auto &&a, auto &&b) { return a.mimeType == b.mimeType; });

    selection.offers.erase(first, last);
  }

  {
    // we never want to index raw image data, as we cannot propose it back without paying
    // a significant price for it.
    auto it = std::ranges::find_if(selection.offers,
                                   [](auto &&offer) { return offer.mimeType == Clipboard::QT_IMAGE_DATA; });

    if (it != selection.offers.end()) selection.offers.erase(it);
  }

  return selection;
}

std::optional<InsertClipboardOfferPayload> ClipboardService::storeOffer(ClipboardDatabase &db,
                                                                        const QString &selectionId,
                                                                        const ClipboardDataOffer &offer,
                                                                        const QString &preferredMimeType,
                                                                        const QString &md5sum) const {
  ClipboardOfferKind const kind = getKind(offer);
  bool const isIndexableText = kind == ClipboardOfferKind::Text || kind == ClipboardOfferKind::Link;
  QString const textPreview = getOfferTextPreview(offer);

  if (isIndexableText && !offer.data.isEmpty()) {
    if (!db.indexSelectionContent(selectionId, offer.data)) {
      qWarning() << "Failed to index selection content for offer" << offer.mimeType;
      return std::nullopt;
    }
  }

  // Index both the localized preview (what the user sees) and a stable English form
  if (kind == ClipboardOfferKind::Image && offer.mimeType == preferredMimeType) {
    if (!db.indexSelectionContent(selectionId, textPreview) ||
        !db.indexSelectionContent(selectionId, getOfferImageSearchText(offer))) {
      qWarning() << "Failed to index image offer" << offer.mimeType;
      return std::nullopt;
    }
  }

  if (kind == ClipboardOfferKind::File && offer.mimeType == preferredMimeType) {
    if (!db.indexSelectionContent(selectionId, getOfferFileSearchText(offer))) {
      qWarning() << "Failed to index file offer" << offer.mimeType;
      return std::nullopt;
    }
  }

  ClipboardEncryptionType encryption = ClipboardEncryptionType::None;

  if (m_encrypter) encryption = ClipboardEncryptionType::Local;

  InsertClipboardOfferPayload dto{
      .id = QUuid::createUuid().toString(QUuid::WithoutBraces),
      .selectionId = selectionId,
      .mimeType = offer.mimeType,
      .textPreview = textPreview,
      .md5sum = md5sum,
      .encryption = encryption,
      .kind = kind,
      .size = static_cast<quint64>(offer.data.size()),
  };

  if (kind == ClipboardOfferKind::Link) {
    auto url = QUrl::fromEncoded(offer.data, QUrl::StrictMode);
    if (url.scheme().startsWith("http")) { dto.urlHost = url.host(); }
  }

  if (!db.insertOffer(dto)) {
    qWarning() << "Failed to insert offer" << offer.mimeType;
    return std::nullopt;
  }

  auto data = offer.data;

  if (m_encrypter) {
    auto encrypted = m_encrypter->encrypt(data);
    if (!encrypted) {
      qWarning() << "Failed to encrypt clipboard selection";
      return std::nullopt;
    }
    data = std::move(*encrypted);
  }

  fs::path const targetPath = m_dataDir / dto.id.toStdString();
  QSaveFile targetFile(QString::fromStdString(targetPath.string()));
  if (!targetFile.open(QIODevice::WriteOnly) || targetFile.write(data) != data.size() ||
      !targetFile.commit()) {
    qWarning() << "Failed to store clipboard offer at" << targetPath << targetFile.errorString();
    return std::nullopt;
  }

  return dto;
}

bool ClipboardService::storeSelectionOffers(ClipboardDatabase &db, const QString &id,
                                            const ClipboardSelection &selection,
                                            const PreparedSelection &prepared,
                                            std::vector<QString> &writtenOffers) const {
  for (const auto &[index, offer] : vicinae::enumerate(selection.offers)) {
    auto stored = storeOffer(db, id, offer, prepared.preferredMimeType, prepared.fingerprints[index].md5sum);
    if (!stored) return false;

    writtenOffers.emplace_back(std::move(stored->id));
  }
  return true;
}

void ClipboardService::removeOfferFiles(std::span<const QString> ids) const {
  for (const auto &id : ids) {
    const auto path = m_dataDir / id.toStdString();
    std::error_code error;
    fs::remove(path, error);
    if (error) qWarning() << "Failed to remove clipboard offer at" << path << error.message().c_str();
  }
}

void ClipboardService::postHistoryChange(ClipboardHistoryChange change) {
  QMetaObject::invokeMethod(
      this, [this, change = std::move(change)] { emit historyChanged(change); }, Qt::QueuedConnection);
}

void ClipboardService::saveSelection(ClipboardSelection selection) {
  if (!m_monitoring) return;

  selection.sourceApp = resolveSourceApp(selection.sourceApp);
  m_lastSelection = selection;

  sanitizeSelection(selection);

  qInfo() << "Received new clipboard selection with" << selection.offers.size()
          << "offers (password=" << selection.isPassword << ")";

  for (const auto &offer : selection.offers) {
    qInfo().nospace() << offer.mimeType << " (size=" << formatSize(offer.data.size()) << ")";
  }

  if (m_ignorePasswords && selection.isPassword) {
    qInfo() << "Ignored password clipboard selection";
    return;
  }

  if (selection.sourceApp && std::ranges::contains(m_ignoredApps, selection.sourceApp->toStdString())) {
    qInfo() << "Ignored clipboard selection from excluded app" << *selection.sourceApp;
    return;
  }

  enqueueSelection(std::move(selection), SelectionOrigin::Capture);
}

QFuture<ClipboardService::InsertSelectionResult>
ClipboardService::insertSelection(ClipboardSelection selection) {
  sanitizeSelection(selection);
  return enqueueSelection(std::move(selection), SelectionOrigin::Import);
}

QFuture<ClipboardService::InsertSelectionResult>
ClipboardService::insertSelection(ClipboardSelection selection, ClipboardImportOptions options) {
  sanitizeSelection(selection);
  return enqueueSelection(std::move(selection), SelectionOrigin::Import, std::move(options));
}

QFuture<ClipboardService::InsertSelectionResult>
ClipboardService::enqueueSelection(ClipboardSelection selection, SelectionOrigin origin,
                                   std::optional<ClipboardImportOptions> options) {
  QPromise<InsertSelectionResult> promise;
  auto future = promise.future();
  promise.start();
  m_historyWritePool.start([this, selection = std::move(selection), origin, options = std::move(options),
                            promise = std::move(promise)]() mutable {
    try {
      if (!promise.isCanceled()) {
        auto result = persistSelection(selection, origin, options);
        if (!result && origin == SelectionOrigin::Capture) {
          qInfo() << "Could not save clipboard selection:" << result.error().message;
        }
        promise.addResult(std::move(result));
      }
    } catch (...) { promise.setException(std::current_exception()); }
    promise.finish();
  });
  return future;
}

std::expected<ClipboardService::PreparedSelection, QString>
ClipboardService::prepareSelection(const ClipboardSelection &selection) const {
  if (isClearSelection(selection)) { return std::unexpected(QStringLiteral("Clipboard selection is empty")); }

  const auto preferredMimeType = getSelectionPreferredMimeType(selection);
  const auto preferredOffer =
      std::ranges::find(selection.offers, preferredMimeType, &ClipboardDataOffer::mimeType);

  if (preferredOffer == selection.offers.end()) {
    return std::unexpected(QStringLiteral("Clipboard selection has no preferred offer"));
  }

  const auto preferredKind = getKind(*preferredOffer);

  if (preferredKind == ClipboardOfferKind::Unknown) {
    return std::unexpected(
        QStringLiteral("Unsupported preferred clipboard format %1").arg(preferredMimeType));
  }

  if (preferredKind == ClipboardOfferKind::Text && preferredOffer->data.trimmed().isEmpty()) {
    return std::unexpected(QStringLiteral("Clipboard text is empty"));
  }

  PreparedSelection prepared{.preferredMimeType = preferredMimeType, .kind = preferredKind};
  prepared.fingerprints.reserve(selection.offers.size());
  for (const auto &offer : selection.offers) {
    prepared.fingerprints.emplace_back(offer.mimeType, hashOfferData(offer.data),
                                       static_cast<std::uint64_t>(offer.data.size()));
    if (offer.mimeType == preferredMimeType) prepared.preferredHash = prepared.fingerprints.back().md5sum;
  }
  prepared.hash = computeSelectionHash(prepared.fingerprints);
  return prepared;
}

std::expected<std::optional<QString>, QString>
ClipboardService::findMatchingSelection(ClipboardDatabase &db, const PreparedSelection &prepared,
                                        bool matchAllOffers) const {
  auto candidates = db.findSelectionIdsByOfferHash(
      prepared.preferredHash, matchAllOffers ? std::optional(prepared.preferredMimeType) : std::nullopt,
      matchAllOffers ? -1 : 1);
  if (!candidates) return std::unexpected(std::move(candidates.error()));

  for (const auto &id : *candidates) {
    if (!matchAllOffers) return id;

    // Older rows only stored a preferred-offer hash. Their per-offer hashes still describe the full
    // selection.
    auto record = db.readSelectionRecord(id);
    if (!record) return std::unexpected(std::move(record.error()));
    if (*record && (*record)->offers.size() == prepared.fingerprints.size() &&
        computeSelectionHash(**record) == prepared.hash) {
      return id;
    }
  }
  return std::nullopt;
}

ClipboardService::InsertSelectionResult
ClipboardService::persistSelection(const ClipboardSelection &selection, SelectionOrigin origin,
                                   const std::optional<ClipboardImportOptions> &options) {
  auto prepared = prepareSelection(selection);
  if (!prepared) {
    return std::unexpected(
        SelectionInsertionError{SelectionInsertionError::Code::InvalidOffers, std::move(prepared.error())});
  }

  const std::scoped_lock writeLock(m_historyWriteMutex);
  auto cdb = openDatabase();
  QString id;
  bool inserted = false;
  std::vector<QString> writtenOffers;
  writtenOffers.reserve(selection.offers.size());
  auto cleanup = qScopeGuard([&] { removeOfferFiles(writtenOffers); });

  const bool ok = cdb.transaction([&](ClipboardDatabase *db) {
    auto existing = findMatchingSelection(*db, *prepared, origin == SelectionOrigin::Import);
    if (!existing) {
      qWarning() << "Failed to look up clipboard selection:" << existing.error();
      return false;
    }
    if (*existing) {
      id = std::move(**existing);
      return origin == SelectionOrigin::Import || db->tryBubbleUpSelection(id);
    }

    const auto now = QDateTime::currentSecsSinceEpoch();
    const auto timestamps = options.value_or(ClipboardImportOptions{.createdAt = now, .updatedAt = now});
    id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    if (!db->insertSelection({.id = id,
                              .offerCount = static_cast<int>(selection.offers.size()),
                              .hash = prepared->hash,
                              .preferredMimeType = prepared->preferredMimeType,
                              .kind = prepared->kind,
                              .source = selection.sourceApp,
                              .createdAt = timestamps.createdAt,
                              .updatedAt = timestamps.updatedAt,
                              .pinnedAt = timestamps.pinnedAt})) {
      return false;
    }

    if (!storeSelectionOffers(*db, id, selection, *prepared, writtenOffers)) return false;
    if (!timestamps.keywords.isEmpty() && !db->setKeywords(id, timestamps.keywords)) return false;

    inserted = true;
    return true;
  });

  if (!ok) {
    return std::unexpected(SelectionInsertionError{SelectionInsertionError::Code::PersistenceError,
                                                   QStringLiteral("Failed to insert clipboard selection")});
  }
  cleanup.dismiss();

  const bool captured = origin == SelectionOrigin::Capture;
  if (inserted || captured) {
    postHistoryChange(
        {.operation = inserted ? HistoryChange::Operation::Inserted : HistoryChange::Operation::Updated,
         .selectionIds = {id},
         .origin = captured ? HistoryChange::Origin::Capture : HistoryChange::Origin::Import,
         .fields = inserted ? HistoryChange::Fields{} : HistoryChange::Field::Recency});
    const bool tagImage =
        inserted && captured && prepared->preferredMimeType.startsWith(QLatin1String("image/"));
    QMetaObject::invokeMethod(
        this,
        [this, id, tagImage, options] {
          if (tagImage) tagInsertedImage(id);
          if (options) {
            if (!m_preserveTaggedSelections || (!options->pinnedAt && options->keywords.isEmpty())) {
              armEvictionTimer(options->updatedAt);
            }
          } else if (m_evictionThreshold && !m_historyEvictionTimer.isActive()) {
            armEvictionTimer(QDateTime::currentSecsSinceEpoch());
          }
        },
        Qt::QueuedConnection);
  }
  return SelectionInsertion{.id = std::move(id), .inserted = inserted};
}

std::expected<ClipboardHistorySelection, ClipboardService::SelectionReadError>
ClipboardService::readCompleteSelection(const QString &id) const {
  return readSelectionOffers(id, {});
}

std::expected<ClipboardHistorySelection, ClipboardService::SelectionReadError>
ClipboardService::readSelectionOffers(const QString &id, std::span<const QString> mimeTypes) const {
  using Code = SelectionReadError::Code;
  auto lookup = openDatabase().readSelectionRecord(id);
  if (!lookup) {
    qWarning() << "Failed to read clipboard selection:" << lookup.error();
    return std::unexpected(SelectionReadError{Code::DatabaseError});
  }
  if (!*lookup) return std::unexpected(SelectionReadError{Code::SelectionNotFound});
  auto &record = **lookup;

  if (record.offers.empty() || (record.offerCount && *record.offerCount != record.offers.size())) {
    return std::unexpected(SelectionReadError{Code::DataUnavailable});
  }
  for (const auto &mimeType : mimeTypes) {
    if (!std::ranges::contains(record.offers, mimeType, &ClipboardSelectionOfferRecord::mimeType)) {
      return std::unexpected(SelectionReadError{Code::OfferNotFound, mimeType});
    }
  }

  auto selection = historySelectionFromRecord<ClipboardHistoryOffer>(record);
  selection.offers.reserve(mimeTypes.empty() ? record.offers.size() : mimeTypes.size());
  for (const auto &offer : record.offers) {
    if (!mimeTypes.empty() && !std::ranges::contains(mimeTypes, offer.mimeType)) continue;
    auto data = readHistoryOffer(offer);
    if (!data) return std::unexpected(std::move(data.error()));
    selection.offers.emplace_back(std::move(*data));
  }

  return selection;
}

QFuture<std::expected<ClipboardHistorySelection, ClipboardService::SelectionReadError>>
ClipboardService::readSelectionOffersAsync(QString id, std::vector<QString> mimeTypes) {
  return QtConcurrent::run(&m_historyWritePool, [this, id = std::move(id), mimeTypes = std::move(mimeTypes)] {
    const std::scoped_lock writeLock(m_historyWriteMutex);
    return readSelectionOffers(id, mimeTypes);
  });
}

QFuture<std::expected<ClipboardHistoryPage, QString>> ClipboardService::listHistorySelections(QString afterId,
                                                                                              int limit) {
  return QtConcurrent::run(
      &m_historyWritePool,
      [this, afterId = std::move(afterId), limit] -> std::expected<ClipboardHistoryPage, QString> {
        if (limit <= 0 || limit == std::numeric_limits<int>::max()) {
          return std::unexpected(QStringLiteral("Invalid clipboard history page size"));
        }
        auto records = openDatabase().listSelectionRecords(afterId, limit + 1);
        if (!records) return std::unexpected(std::move(records.error()));

        ClipboardHistoryPage page;
        if (std::cmp_greater(records->size(), limit)) {
          records->pop_back();
          page.nextCursor = records->back().id;
        }
        page.entries.reserve(records->size());
        for (auto &record : *records) {
          auto summary = historySelectionFromRecord<ClipboardHistoryOfferSummary>(record);
          summary.offers.reserve(record.offers.size());
          for (auto &offer : record.offers) {
            summary.offers.emplace_back(std::move(offer.mimeType), offer.size, std::move(offer.md5sum));
          }
          page.entries.emplace_back(std::move(summary));
        }
        return page;
      });
}

std::expected<ClipboardHistoryOffer, ClipboardService::SelectionReadError>
ClipboardService::readHistoryOffer(const ClipboardSelectionOfferRecord &offer) const {
  using Code = SelectionReadError::Code;
  QFile file(m_dataDir / offer.id.toStdString());
  if (!file.open(QIODevice::ReadOnly)) {
    return std::unexpected(SelectionReadError{Code::DataUnavailable, offer.mimeType});
  }
  const auto bytes = file.readAll();
  if (file.error() != QFileDevice::NoError) {
    return std::unexpected(SelectionReadError{Code::DataUnavailable, offer.mimeType});
  }

  auto data = decryptOffer(bytes, offer.encryption);
  if (!data) {
    auto code = Code::DataUnavailable;
    switch (data.error()) {
    case OfferDecryptionError::DecryptionRequired:
      code = Code::DecryptionRequired;
      break;
    case OfferDecryptionError::DecryptionFailed:
      code = Code::DecryptionFailed;
      break;
    case OfferDecryptionError::DataUnavailable:
      break;
    }
    return std::unexpected(SelectionReadError{code, offer.mimeType});
  }
  if (std::cmp_not_equal(data->size(), offer.size) || hashOfferData(*data) != offer.md5sum) {
    return std::unexpected(SelectionReadError{Code::DataCorrupted, offer.mimeType});
  }
  return ClipboardHistoryOffer{.mimeType = offer.mimeType, .data = std::move(*data), .md5sum = offer.md5sum};
}

static ClipboardSelection selectionForClipboard(ClipboardHistorySelection selection) {
  ClipboardSelection populatedSelection{.sourceApp = std::move(selection.sourceApp)};
  populatedSelection.offers.reserve(selection.offers.size());
  for (auto &offer : selection.offers) {
    populatedSelection.offers.emplace_back(std::move(offer.mimeType), std::move(offer.data));
  }
  return populatedSelection;
}

std::optional<ClipboardSelection> ClipboardService::retrieveSelectionById(const QString &id) {
  auto selection = readCompleteSelection(id);
  if (!selection) return std::nullopt;

  return selectionForClipboard(*std::move(selection));
}

bool ClipboardService::copyQMimeData(QMimeData *data, const Clipboard::CopyOptions &options) {
  return m_clipboardServer->setClipboardContent(data, options);
}

void ClipboardService::restoreClipboard() {
  if (!m_lastSelection || m_lastSelection->offers.empty()) return;

  auto data = Clipboard::mimeDataForSelection(*m_lastSelection);

  // Restore is transient so we don't re-index a selection that was already on the clipboard.
  m_clipboardServer->setClipboardContent(data.release(),
                                         {.transient = true, .sourceApp = m_lastSelection->sourceApp});
  m_lastSelection.reset();
}

std::unique_ptr<QMimeData>
ClipboardService::dragMimeDataForSelection(const ClipboardSelection &selection) const {
  return std::make_unique<DragAndDropSelectionMimeData>(selection);
}

bool ClipboardService::copySelection(const ClipboardSelection &selection,
                                     const Clipboard::CopyOptions &options) {
  if (selection.offers.empty()) {
    qWarning() << "Not copying selection with no offers";
    return false;
  }

  auto enrichedOptions = options;

  if (!enrichedOptions.sourceApp) enrichedOptions.sourceApp = selection.sourceApp;

  auto mimeData = Clipboard::mimeDataForSelection(selection);

  return copyQMimeData(mimeData.release(), enrichedOptions);
}

bool ClipboardService::copySelectionRecord(const QString &id, const Clipboard::CopyOptions &options) {
  auto selection = retrieveSelectionById(id);

  if (!selection) {
    qWarning() << "copySelectionRecord: could not get selection for ID" << id;
    return false;
  }

  if (!bubbleUpSelection(id)) return false;

  return copySelection(*std::move(selection), options);
}

bool ClipboardService::copyHistorySelection(ClipboardHistorySelection selection) {
  return copySelection(selectionForClipboard(std::move(selection)),
                       {.concealed = true, .requireConcealment = true});
}

bool ClipboardService::bubbleUpSelection(const QString &id) {
  const std::scoped_lock writeLock(m_historyWriteMutex);
  if (!openDatabase().tryBubbleUpSelection(id)) {
    qWarning() << "Failed to bubble up selection with id" << id;
    return false;
  }

  postHistoryChange({.operation = HistoryChange::Operation::Updated,
                     .selectionIds = {id},
                     .fields = HistoryChange::Field::Recency});
  return true;
}

std::optional<QString> ClipboardService::selectionPlainText(const QString &id) {
  if (auto selection = retrieveSelectionById(id)) return Clipboard::plainTextForSelection(*selection);
  return std::nullopt;
}

QString ClipboardService::readText() { return QGuiApplication::clipboard()->text(); }

Clipboard::ReadContent ClipboardService::readContent() const {
  const QMimeData *mimeData = QGuiApplication::clipboard()->mimeData();
  Clipboard::ReadContent content{.observedAt = m_selectionObservedAt};

  if (!mimeData) return content;

  if (mimeData->hasUrls()) {
    const auto urls = mimeData->urls();
    content.urls.assign(urls.begin(), urls.end());
  }

  if (mimeData->hasHtml()) { content.html = mimeData->html(); }
  if (mimeData->hasText()) { content.text = mimeData->text(); }

  return content;
}

void ClipboardService::recordClipboardObservation() {
  m_selectionObservedAt = QDateTime::currentSecsSinceEpoch();
}

bool ClipboardService::removeAllSelections() {
  m_historyWritePool.waitForDone();
  const std::scoped_lock writeLock(m_historyWriteMutex);
  auto db = openDatabase();
  auto removed = db.removeAll(m_preserveTaggedSelections);

  if (!removed) {
    qWarning() << "Failed to remove all clipboard selections";
    return false;
  }

  if (m_preserveTaggedSelections) {
    removeOfferFiles(removed->offers);

    for (const auto &id : removed->selections) {
      removeExport(id);
    }
  } else {
    std::error_code ec{};

    fs::remove_all(m_dataDir, ec);
    if (ec) qWarning() << "Failed to remove clipboard data directory" << ec.message().c_str();
    fs::create_directories(m_dataDir, ec);
    if (ec) qWarning() << "Failed to recreate clipboard data directory" << ec.message().c_str();

    if (const auto paths = m_exportWatcher.files() + m_exportWatcher.directories(); !paths.isEmpty()) {
      m_exportWatcher.removePaths(paths);
    }
    m_exports.clear();
    fs::remove_all(m_exportDir, ec);
    if (ec) qWarning() << "Failed to remove clipboard export directory" << ec.message().c_str();
  }

  if (!removed->selections.empty()) {
    postHistoryChange(
        {.operation = HistoryChange::Operation::Removed, .selectionIds = std::move(removed->selections)});
  }

  return true;
}

AbstractClipboardServer *ClipboardService::clipboardServer() const { return m_clipboardServer.get(); }

ClipboardService::ClipboardService(const std::filesystem::path &path, AppService &appService,
                                   AppRuntime &appRuntime, AI::BackgroundQueue &aiQueue,
                                   std::optional<db::EncryptionKey> key)
    : m_dbPath(path), m_appService(appService), m_appRuntime(appRuntime), m_aiQueue(aiQueue), m_dbKey(key) {
  qRegisterMetaType<ClipboardHistoryChange>();
  m_historyWritePool.setMaxThreadCount(1);
  m_dataDir = path.parent_path() / "clipboard-data";
  m_exportDir = Omnicast::runtimeDir() / "clipboard-open";

  {
    std::error_code ec;
    fs::remove_all(m_exportDir, ec);
  }

  {
    ClipboardServerFactory factory;

#ifdef Q_OS_LINUX
    factory.registerServer<GnomeClipboardServer>();
    factory.registerServer<DataControlClipboardServer>();
    factory.registerServer<X11ClipboardServer>();
#endif
#ifdef Q_OS_MACOS
    factory.registerServer<MacosClipboardServer>();
#endif
#ifdef Q_OS_WIN
    factory.registerServer<WindowsClipboardServer>();
#endif
    m_clipboardServer = factory.createFirstActivatable();
    qInfo() << "Activated clipboard server" << m_clipboardServer->id();
  }

  fs::create_directories(m_dataDir);
  openDatabase().runMigrations();
  m_readDb = std::make_shared<ClipboardDatabase>(m_dbPath, m_dbKey);

  connect(m_clipboardServer.get(), &AbstractClipboardServer::selectionAdded, this,
          [this](const ClipboardSelection &selection) {
            recordClipboardObservation();
            emit selectionObserved();
            saveSelection(selection);
          });
  connect(m_clipboardServer.get(), &AbstractClipboardServer::selectionWritten, this, [this] {
    recordClipboardObservation();
    emit selectionObserved();
  });
  connect(QGuiApplication::clipboard(), &QClipboard::dataChanged, this,
          &ClipboardService::recordClipboardObservation);
  connect(m_clipboardServer.get(), &AbstractClipboardServer::primarySelectionChanged, this,
          &ClipboardService::primarySelectionChanged);
  m_exportDebounce.setSingleShot(true);
  m_exportDebounce.setInterval(EXPORT_SYNC_DEBOUNCE);
  connect(&m_exportDebounce, &QTimer::timeout, this, &ClipboardService::syncChangedExports);
  connect(&m_exportWatcher, &QFileSystemWatcher::fileChanged, this,
          [this](const QString &path) { markExportChanged(QFileInfo(path).dir().dirName()); });
  connect(&m_exportWatcher, &QFileSystemWatcher::directoryChanged, this,
          [this](const QString &path) { markExportChanged(QFileInfo(path).fileName()); });
  m_historyEvictionTimer.setSingleShot(true);
  m_historyEvictionTimer.setTimerType(Qt::VeryCoarseTimer);
  connect(&m_historyEvictionTimer, &QTimer::timeout, this, &ClipboardService::runEvictionPass);
}
