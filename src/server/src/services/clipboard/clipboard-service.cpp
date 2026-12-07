#include <QClipboard>
#include "clipboard-service.hpp"
#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <numeric>
#include <QGuiApplication>
#include <qfuturewatcher.h>
#include <qstandardpaths.h>
#include <qtconcurrentrun.h>
#include <qthreadpool.h>
#include "common/clipboard-formats.hpp"
#include "common/types.hpp"
#ifdef Q_OS_LINUX
#include "x11/x11-clipboard-server.hpp"
#endif
#include <qclipboard.h>
#include <qimagereader.h>
#include <qlogging.h>
#include <qmimedata.h>
#include <qnamespace.h>
#include <qstringview.h>
#include <QtConcurrent/QtConcurrent>
#include <QFutureWatcher>
#include <QBuffer>
#include <QImage>
#include "clipboard-server-factory.hpp"
#include <quuid.h>
#include "fuzzy/fuzzy-searchable.hpp"
#include "services/ai/background-queue.hpp"
#include "services/clipboard/clipboard-db.hpp"
#include "services/clipboard/clipboard-image-labels.hpp"
#include "vicinae.hpp"
#include "services/app-service/app-service.hpp"
#include "services/app-runtime/app-runtime.hpp"
#include "services/clipboard/selection-mime-data.hpp"
#include "services/clipboard/clipboard-encrypter.hpp"
#include "services/clipboard/clipboard-mime.hpp"
#include "services/clipboard/clipboard-server.hpp"
#include "utils.hpp"
#ifdef Q_OS_LINUX
#ifdef Q_OS_LINUX
#include "services/clipboard/gnome/gnome-clipboard-server.hpp"
#include "data-control/data-control-clipboard-server.hpp"
#endif
#endif
#ifdef Q_OS_MACOS
#include "macos/macos-clipboard-server.hpp"
#endif
#ifdef Q_OS_WIN
#include "windows/windows-clipboard-server.hpp"
#endif

namespace fs = std::filesystem;

bool ClipboardService::setPinned(const QString &id, bool pinned) {
  if (!openDatabase().setPinned(id, pinned)) { return false; }

  emit selectionPinStatusChanged(id, pinned);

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

  const auto now = duration_cast<seconds>(system_clock::now().time_since_epoch());
  const auto delay = std::clamp(seconds(*oldestTimestamp) + *m_evictionThreshold - now + 1s, 1s, maxDelay);

  m_historyEvictionTimer.start(duration_cast<milliseconds>(delay));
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
  QThreadPool::globalInstance()->start(
      [this, t = *m_evictionThreshold, preserve = m_preserveTaggedSelections]() {
        auto db = openDatabase();
        auto evicted = db.evictOlderThan(t, preserve);
        const auto oldest = db.oldestEvictableTimestamp(preserve);
        std::error_code ec{};
        std::size_t evictedCount = 0;

        for (const auto &offer : evicted.offers) {
          fs::path path = m_dataDir / offer.toStdString();
          if (fs::remove(path, ec)) {
            ++evictedCount;
          } else {
            qWarning() << "failed to remove clipboard offer at" << path;
          }
        }

        if (evictedCount > 0) qInfo() << "evicted" << evictedCount << "clipboard offers";

        QMetaObject::invokeMethod(this, [this, oldest, selections = std::move(evicted.selections)]() {
          for (const auto &id : selections) {
            removeExport(id);
          }
          armEvictionTimer(oldest);
        });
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

bool ClipboardService::removeSelection(const QString &selectionId) {
  auto cdb = openDatabase();

  for (const auto &offer : cdb.removeSelection(selectionId)) {
    fs::remove(m_dataDir / offer.toStdString());
  }

  removeExport(selectionId);

  emit selectionRemoved(selectionId);

  return true;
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
  auto cdb = openDatabase();
  const auto preferred = cdb.findPreferredOffer(selectionId);

  if (!preferred) return false;

  ClipboardDataOffer const offer{.mimeType = preferred->mimeType, .data = std::move(data)};
  std::vector<QString> staleOffers;

  const bool ok = cdb.transaction([&](ClipboardDatabase *db) {
    auto removed = db->clearSelectionOffers(selectionId);
    if (!removed) return false;
    staleOffers = std::move(*removed);

    const auto stored = storeOffer(*db, selectionId, offer, offer.mimeType);

    return stored && db->setSelectionHash(selectionId, stored->md5sum, 1);
  });

  if (!ok) {
    qWarning() << "Failed to replace the content of selection" << selectionId;
    return false;
  }

  std::error_code ec;

  for (const auto &id : staleOffers) {
    fs::remove(m_dataDir / id.toStdString(), ec);
  }

  emit selectionContentChanged(selectionId);
  emit selectionUpdated();

  return true;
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

QByteArray ClipboardService::computeSelectionHash(const ClipboardSelection &selection) const {
  QCryptographicHash hash(QCryptographicHash::Md5);

  for (const auto &offer : selection.offers) {
    hash.addData(QCryptographicHash::hash(offer.data, QCryptographicHash::Md5));
  }

  return hash.result();
}

bool ClipboardService::isClearSelection(const ClipboardSelection &selection) const {
  return std::accumulate(selection.offers.begin(), selection.offers.end(), 0,
                         [](size_t acc, auto &&item) { return acc + item.data.size(); }) == 0;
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
  if (!openDatabase().setKeywords(id, keywords)) return false;

  emit selectionKeywordsChanged(id, keywords);

  return true;
}

bool ClipboardService::applyGeneratedMetadata(const QString &id, const QString &title,
                                              const QString &keywords) {
  if (!openDatabase().applyGeneratedMetadata(id, title, keywords)) return false;

  emit selectionMetadataGenerated(id);

  return true;
}

void ClipboardService::setImageTaggingModel(std::optional<std::string> model) {
  m_imageTaggingModel = std::move(model);
  if (!m_imageTaggingModel) m_aiQueue.cancel(this);
}

void ClipboardService::setLinkPreviews(bool value) {
  m_linkPreviews = value;
  if (!m_linkPreviews) m_linkPreviewFetcher.abortAll();
}

void ClipboardService::fetchLinkPreview(const ClipboardHistoryEntry &entry) {
  // a selection that was already in the history comes back without an id
  if (!m_linkPreviews || entry.id.isEmpty() || entry.kind != ClipboardOfferKind::Link) return;

  auto data = getMainOfferData(entry.id);
  if (!data) return;

  m_linkPreviewFetcher.fetch(entry.id, QUrl::fromEncoded(data->trimmed(), QUrl::StrictMode));
}

void ClipboardService::applyLinkMetadata(const QString &id, const LinkMetadata::Metadata &metadata) {
  if (!m_linkPreviews) return;
  if (openDatabase().setLinkMetadata(id, metadata)) emit selectionMetadataGenerated(id);
}

void ClipboardService::tagInsertedImage(const ClipboardHistoryEntry &entry) {
  // a selection that was already in the history comes back without an id
  if (!m_imageTaggingModel || entry.id.isEmpty() || !entry.mimeType.startsWith(QLatin1String("image/")))
    return;

  auto image = getMainOfferData(entry.id);
  if (!image) return;

  const auto applyLabels = [this, id = entry.id](const AI::Result<QString> &response) {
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
    std::ranges::sort(selection.offers, [](auto &&a, auto &&b) {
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

std::optional<ClipboardService::StoredOffer>
ClipboardService::storeOffer(ClipboardDatabase &db, const QString &selectionId,
                             const ClipboardDataOffer &offer, const QString &preferredMimeType) const {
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

  auto md5sum = QCryptographicHash::hash(offer.data, QCryptographicHash::Md5).toHex();
  auto offerId = QUuid::createUuid().toString(QUuid::WithoutBraces);
  ClipboardEncryptionType encryption = ClipboardEncryptionType::None;

  if (m_encrypter) encryption = ClipboardEncryptionType::Local;

  InsertClipboardOfferPayload dto{
      .id = offerId,
      .selectionId = selectionId,
      .mimeType = offer.mimeType,
      .textPreview = textPreview,
      .md5sum = md5sum,
      .encryption = encryption,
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

  StoredOffer stored{.md5sum = md5sum, .textPreview = textPreview};
  fs::path const targetPath = m_dataDir / offerId.toStdString();
  QFile targetFile(targetPath);

  if (!targetFile.open(QIODevice::WriteOnly)) { return stored; }

  if (m_encrypter) {
    if (auto encrypted = m_encrypter->encrypt(offer.data)) {
      targetFile.write(encrypted.value());
    } else {
      qWarning() << "Failed to encrypt clipboard selection";
      return std::nullopt;
    }
  } else {
    targetFile.write(offer.data);
  }

  return stored;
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

  if (isClearSelection(selection)) {
    qInfo() << "Ignored clipboard clear selection";
    return;
  }

  QString preferredMimeType = getSelectionPreferredMimeType(selection);
  auto preferredOfferIt =
      std::ranges::find_if(selection.offers, [&](auto &&o) { return o.mimeType == preferredMimeType; });

  if (preferredOfferIt == selection.offers.end()) {
    qCritical() << "preferredOfferIt is invalid, this should not be possible!";
    return;
  }

  auto preferredKind = getKind(*preferredOfferIt);

  if (preferredKind == ClipboardOfferKind::Unknown) {
    qWarning() << "Ignoring selection with primary offer of unknown kind" << preferredMimeType;
    return;
  }

  auto selectionHash = QCryptographicHash::hash(preferredOfferIt->data, QCryptographicHash::Md5).toHex();

  if (preferredKind == ClipboardOfferKind::Text && preferredOfferIt->data.trimmed().isEmpty()) {
    qInfo() << "Ignored text selection with empty text";
    return;
  }

  // we wait synchronously instead of queuing, in practice this will almost never happen,
  // so adding queuing infrastructure seems unnecessary here.
  if (m_indexingSelection.isRunning()) m_indexingSelection.waitForFinished();

  m_indexingSelection.setFuture(
      QtConcurrent::run([this, selection = std::move(selection), selectionHash, preferredKind,
                         preferredMimeType]() -> std::expected<ClipboardHistoryEntry, QString> {
        ClipboardHistoryEntry insertedEntry;
        auto cdb = openDatabase();
        const bool ok = cdb.transaction([&](ClipboardDatabase *db) {
          if (db->tryBubbleUpSelection(selectionHash)) {
            qInfo() << "A similar clipboard selection is already indexed: moving it on top of the history";
            return true;
          }

          QString const selectionId = QUuid::createUuid().toString(QUuid::WithoutBraces);

          if (!db->insertSelection({.id = selectionId,
                                    .offerCount = static_cast<int>(selection.offers.size()),
                                    .hash = selectionHash,
                                    .preferredMimeType = preferredMimeType,
                                    .kind = preferredKind,
                                    .source = selection.sourceApp})) {
            qWarning() << "failed to insert selection";
            return false;
          }

          // Index all offers, including empty ones
          for (const auto &offer : selection.offers) {
            auto stored = storeOffer(*db, selectionId, offer, preferredMimeType);

            if (!stored) return false;

            // Set the insertedEntry for the preferred offer
            if (offer.mimeType == preferredMimeType) {
              insertedEntry.id = selectionId;
              insertedEntry.pinnedAt = 0;
              insertedEntry.updatedAt = {};
              insertedEntry.mimeType = offer.mimeType;
              insertedEntry.md5sum = stored->md5sum;
              insertedEntry.textPreview = stored->textPreview;
              insertedEntry.kind = preferredKind;
            }
          }

          return true;
        });

        if (!ok) return std::unexpected(QStringLiteral("Failed to insert selection"));

        return insertedEntry;
      }));
}

std::optional<ClipboardSelection> ClipboardService::retrieveSelectionById(const QString &id) {
  auto cdb = openDatabase();
  ClipboardSelection populatedSelection;
  const auto selection = cdb.findSelection(id);

  if (!selection) return std::nullopt;

  for (const auto &offer : selection->offers) {
    ClipboardDataOffer populatedOffer;
    fs::path const path = m_dataDir / offer.id.toStdString();
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly)) { continue; }

    auto data = decryptOffer(file.readAll(), offer.encryption);

    if (!data) return {};

    populatedOffer.data = data.value();
    populatedOffer.mimeType = offer.mimeType;
    populatedSelection.offers.emplace_back(populatedOffer);
  }

  populatedSelection.sourceApp = selection->source;
  return populatedSelection;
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

  auto db = openDatabase();

  if (!db.tryBubbleUpSelection(id)) {
    qWarning() << "Failed to bubble up selection with id" << id;
    return false;
  }

  // we don't want subscribers to block before the actual copy happens
  QMetaObject::invokeMethod(this, [this]() { emit selectionUpdated(); }, Qt::QueuedConnection);

  return copySelection(*std::move(selection), options);
}

QString ClipboardService::readText() { return QGuiApplication::clipboard()->text(); }

Clipboard::ReadContent ClipboardService::readContent() {
  Clipboard::ReadContent content;
  const QMimeData *mimeData = QGuiApplication::clipboard()->mimeData();

  if (!mimeData) return content;

  if (mimeData->hasUrls()) {
    const auto urls = mimeData->urls();
    content.urls.assign(urls.begin(), urls.end());
  }

  if (mimeData->hasHtml()) { content.html = mimeData->html(); }
  if (mimeData->hasText()) { content.text = mimeData->text(); }

  return content;
}

bool ClipboardService::removeAllSelections() {
  auto db = openDatabase();
  const auto removed = db.removeAll(m_preserveTaggedSelections);

  if (!removed) {
    qWarning() << "Failed to remove all clipboard selections";
    return false;
  }

  if (m_preserveTaggedSelections) {
    std::error_code ec{};

    for (const auto &id : removed->offers) {
      fs::remove(m_dataDir / id.toStdString(), ec);
    }

    for (const auto &id : removed->selections) {
      removeExport(id);
    }
  } else {
    std::error_code ec{};

    fs::remove_all(m_dataDir);
    fs::create_directories(m_dataDir);

    if (const auto paths = m_exportWatcher.files() + m_exportWatcher.directories(); !paths.isEmpty()) {
      m_exportWatcher.removePaths(paths);
    }
    m_exports.clear();
    fs::remove_all(m_exportDir, ec);
  }

  emit allSelectionsRemoved();

  return true;
}

AbstractClipboardServer *ClipboardService::clipboardServer() const { return m_clipboardServer.get(); }

ClipboardService::ClipboardService(const std::filesystem::path &path, AppService &appService,
                                   AppRuntime &appRuntime, AI::BackgroundQueue &aiQueue,
                                   std::optional<db::EncryptionKey> key)
    : m_appService(appService), m_appRuntime(appRuntime), m_aiQueue(aiQueue), m_dbKey(key) {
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
  m_readDb = std::make_shared<ClipboardDatabase>(m_dbKey);

  connect(m_clipboardServer.get(), &AbstractClipboardServer::selectionAdded, this,
          [this](const ClipboardSelection &selection) {
            emit selectionObserved();
            saveSelection(selection);
          });
  connect(m_clipboardServer.get(), &AbstractClipboardServer::selectionWritten, this,
          &ClipboardService::selectionObserved);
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
  connect(&m_linkPreviewFetcher, &LinkPreviewFetcher::fetched, this, &ClipboardService::applyLinkMetadata);
  connect(&m_indexingSelection, &decltype(m_indexingSelection)::finished, this, [this]() {
    if (m_indexingSelection.isCanceled()) return;
    if (auto result = m_indexingSelection.result()) {
      emit itemInserted(*result);
      tagInsertedImage(*result);
      fetchLinkPreview(*result);
    }

    if (m_evictionThreshold && !m_historyEvictionTimer.isActive()) {
      const auto now = std::chrono::duration_cast<std::chrono::seconds>(
          std::chrono::system_clock::now().time_since_epoch());
      armEvictionTimer(now.count());
    }
  });
}
