#pragma once
#include "command/command-types.hpp"
#include "common/types.hpp"
#include "services/clipboard/clipboard-content.hpp"
#include "services/clipboard/clipboard-db.hpp"
#include "services/clipboard/clipboard-encrypter.hpp"
#include "services/clipboard/clipboard-server.hpp"
#include <QSize>
#include <QString>
#include <chrono>
#include <expected>
#include <filesystem>
#include <mutex>
#include <optional>
#include <span>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <QFileSystemWatcher>
#include <QFlags>
#include <QMetaType>
#include <qcontainerfwd.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <qfuture.h>
#include <qimage.h>
#include <qmimedata.h>
#include <qmimedatabase.h>
#include <qstringview.h>
#include <QThreadPool>
#include <QTimer>

class AppService;
class AppRuntime;

struct ClipboardImportOptions {
  // Unix seconds.
  std::int64_t createdAt;
  std::int64_t updatedAt;
  std::optional<std::int64_t> pinnedAt;
  QString keywords;
};

struct ClipboardSelectionUpdate {
  std::optional<std::vector<ClipboardDataOffer>> offers;
  std::optional<QString> keywords;
  std::optional<std::int64_t> updatedAt;
  // Omit to preserve pin state, or call pinnedAt.emplace(std::nullopt) to unpin.
  std::optional<std::optional<std::int64_t>> pinnedAt;
};

struct ClipboardHistoryOffer {
  QString mimeType;
  QByteArray data;
  QString md5sum;
};

struct ClipboardHistoryOfferSummary {
  QString mimeType;
  std::uint64_t size;
  QString md5sum;
};

template <typename Offer> struct ClipboardHistorySelectionWithOffers {
  QString id;
  std::int64_t createdAt;
  std::int64_t updatedAt;
  std::optional<std::int64_t> pinnedAt;
  std::optional<QString> sourceApp;
  QString preferredMimeType;
  QString textPreview;
  ClipboardOfferKind kind;
  QString keywords;
  bool keywordsGenerated;
  QString md5sum;
  std::vector<Offer> offers;
};

using ClipboardHistorySelection = ClipboardHistorySelectionWithOffers<ClipboardHistoryOffer>;
using ClipboardHistorySelectionSummary = ClipboardHistorySelectionWithOffers<ClipboardHistoryOfferSummary>;

struct ClipboardHistoryPage {
  std::vector<ClipboardHistorySelectionSummary> entries;
  std::optional<QString> nextCursor;
};

struct ClipboardHistoryChange {
  enum class Operation : std::uint8_t { Inserted, Updated, Removed };
  enum class Origin : std::uint8_t { Capture, Import, Local, Eviction };
  enum class Field : std::uint8_t {
    Offers = 1 << 0,
    Recency = 1 << 1,
    Pin = 1 << 2,
    Keywords = 1 << 3,
    GeneratedMetadata = 1 << 4,
  };
  Q_DECLARE_FLAGS(Fields, Field)

  Operation operation;
  std::vector<QString> selectionIds;
  Origin origin = Origin::Local;
  Fields fields{};
};
Q_DECLARE_OPERATORS_FOR_FLAGS(ClipboardHistoryChange::Fields)
Q_DECLARE_METATYPE(ClipboardHistoryChange)

namespace AI {
class BackgroundQueue;
}

class ClipboardService : public QObject, public NonCopyable {
  Q_OBJECT

signals:
  // Delivered on the service thread after commit. Reads by ID return the latest state.
  void historyChanged(const ClipboardHistoryChange &change) const;
  void monitoringChanged(bool value) const;
  void primarySelectionChanged(const QString &text) const;
  void selectionObserved() const;

public:
  enum class OfferDecryptionError {
    DecryptionRequired, // if encryption is disabled and data was previous encrypted
    DecryptionFailed,
    DataUnavailable,
  };

  struct SelectionReadError {
    enum class Code {
      SelectionNotFound,
      OfferNotFound,
      DataUnavailable,
      DataCorrupted,
      DecryptionRequired,
      DecryptionFailed,
      DatabaseError,
    };

    Code code;
    std::optional<QString> mimeType;
  };

  struct SelectionInsertion {
    QString id;
    bool inserted;
  };

  struct SelectionInsertionError {
    enum class Code : std::uint8_t { InvalidOffers, PersistenceError };
    Code code;
    QString message;
  };

  using InsertSelectionResult = std::expected<SelectionInsertion, SelectionInsertionError>;

  enum class SelectionUpdateError : std::uint8_t {
    SelectionNotFound,
    InvalidOffers,
    PersistenceError,
  };

  ClipboardService(const std::filesystem::path &path, AppService &appService, AppRuntime &appRuntime,
                   AI::BackgroundQueue &aiQueue, std::optional<db::EncryptionKey> key = std::nullopt);

  static QString readText();
  Clipboard::ReadContent readContent() const;

  bool removeAllSelections();

  std::optional<QString> retrieveKeywords(const QString &id);
  bool setKeywords(const QString &id, const QString &keywords);

  /**
   * Gives the selection a title and keywords written by a model, which do not make it count as tagged.
   */
  bool applyGeneratedMetadata(const QString &id, const QString &title, const QString &keywords);

  std::expected<QByteArray, OfferDecryptionError> getMainOfferData(const QString &selectionId) const;

  /**
   * Writes the decrypted main offer to a file that can be handed to another application.
   * The file lives in the runtime directory and does not outlive the selection or the session.
   * Changes made to it are written back to the selection.
   */
  std::expected<std::filesystem::path, OfferDecryptionError> exportMainOffer(const QString &selectionId,
                                                                             std::string_view fileName);

  /**
   * Replaces the content of the selection's main offer. The other offers are dropped, as they would no
   * longer represent the same content.
   */
  bool replaceMainOfferData(const QString &selectionId, QByteArray data);
  // Replaces the payload and its derived metadata while preserving user tags and clipboard recency.
  bool replaceSelectionOffers(const QString &selectionId, std::vector<ClipboardDataOffer> offers);
  // Applies only the supplied fields to an existing entry in one transaction.
  std::expected<void, SelectionUpdateError>
  updateSelection(const QString &selectionId, ClipboardSelectionUpdate update,
                  ClipboardHistoryChange::Origin origin = ClipboardHistoryChange::Origin::Local);
  AbstractClipboardServer *clipboardServer() const;
  std::expected<void, ClipboardRemovalError>
  removeSelection(const QString &id,
                  ClipboardHistoryChange::Origin origin = ClipboardHistoryChange::Origin::Local);
  bool setPinned(const QString &id, bool pinned);
  QFuture<PaginatedResponse<ClipboardHistoryEntry>> listAll(int limit = 100, int offset = 0,
                                                            const ClipboardListSettings &opts = {}) const;
  static constexpr int CLIPBOARD_RESTORE_DELAY_MS = 800;
  static constexpr std::chrono::milliseconds EXPORT_SYNC_DEBOUNCE{500};

  bool copyText(const QString &text, const Clipboard::CopyOptions &options = {.concealed = true});
  void scheduleClipboardRestore(int delayMs = CLIPBOARD_RESTORE_DELAY_MS);
  bool copyHtml(const Clipboard::Html &data, const Clipboard::CopyOptions &options = {.concealed = false});
  bool copyFile(const std::filesystem::path &path,
                const Clipboard::CopyOptions &options = {.concealed = false});
  bool copyUrls(const std::vector<QUrl> &urls, const Clipboard::CopyOptions &options = {.concealed = false});
  bool copyContent(Clipboard::Content content, const Clipboard::CopyOptions &options = {.concealed = false});
  // Whether a target that only pastes plain text, such as a terminal, gets what the user expects from this
  // content. Not the case for images and for files that come without their path as text.
  bool pastesAsText(const Clipboard::Content &content) const;
  bool clear();
  void saveSelection(ClipboardSelection selection);
  // Imports into history independently of monitoring and leaves the system clipboard alone.
  QFuture<InsertSelectionResult> insertSelection(ClipboardSelection selection);
  QFuture<InsertSelectionResult> insertSelection(ClipboardSelection selection,
                                                 ClipboardImportOptions options);
  std::expected<ClipboardHistorySelection, SelectionReadError> readCompleteSelection(const QString &id) const;
  // An empty MIME list requests every offer. The selection hash always describes the full offer set.
  std::expected<ClipboardHistorySelection, SelectionReadError>
  readSelectionOffers(const QString &id, std::span<const QString> mimeTypes) const;
  QFuture<std::expected<ClipboardHistorySelection, SelectionReadError>>
  readSelectionOffersAsync(QString id, std::vector<QString> mimeTypes);
  QFuture<std::expected<ClipboardHistoryPage, QString>> listHistorySelections(QString afterId, int limit);
  ClipboardSelection retrieveSelection(int offset = 0);
  std::optional<ClipboardSelection> retrieveSelectionById(const QString &id);
  bool copySelectionRecord(const QString &id, const Clipboard::CopyOptions &options);
  bool copyHistorySelection(ClipboardHistorySelection selection);
  bool bubbleUpSelection(const QString &id);
  std::optional<QString> selectionPlainText(const QString &id);
  std::unique_ptr<QMimeData> dragMimeDataForSelection(const ClipboardSelection &selection) const;
  bool copySelection(const ClipboardSelection &selection, const Clipboard::CopyOptions &options);
  bool copyQMimeData(QMimeData *data, const Clipboard::CopyOptions &options = {});

  /**
   * Whether we have a working clipboard server implementation to use.
   * This does not take into account the current monitoring preference, only
   * whether we are able to monitor.
   */
  bool supportsMonitoring() const;
  bool monitoring() const;
  void setMonitoring(bool value);
  void setEncryptionKey(std::optional<db::EncryptionKey> key);
  void setIgnorePasswords(bool value);
  void setIgnoredApps(std::vector<std::string> ids);

  /**
   * The vision model that gives copied images a title and keywords, as "provider:id". Without one images
   * are left as they are.
   */
  void setImageTaggingModel(std::optional<std::string> model);
  bool isEncryptionReady() const;

  /**
   * std::nullopt to disable eviction
   */
  void setHistoryEvictionThreshold(std::optional<std::chrono::seconds> threshold,
                                   bool preserveTaggedSelections = true);

  void pauseEviction();
  void resumeEviction();

private:
  ClipboardDatabase openDatabase() const { return ClipboardDatabase(m_dbPath, m_dbKey); }

  std::unique_ptr<ClipboardEncrypter> m_encrypter;

  QMimeDatabase _mimeDb;
  std::filesystem::path m_dbPath;
  std::filesystem::path m_dataDir;
  std::filesystem::path m_exportDir;
  std::unordered_map<QString, std::filesystem::path> m_exports;
  std::vector<QString> m_changedExports;
  QFileSystemWatcher m_exportWatcher;
  QTimer m_exportDebounce;
  AppService &m_appService;
  AppRuntime &m_appRuntime;
  AI::BackgroundQueue &m_aiQueue;
  std::optional<db::EncryptionKey> m_dbKey;
  std::shared_ptr<ClipboardDatabase> m_readDb;
  std::unique_ptr<AbstractClipboardServer> m_clipboardServer;

  static QString getSelectionPreferredMimeType(const ClipboardSelection &selection);
  static QString getOfferTextPreview(const ClipboardDataOffer &offer);
  static QString getOfferImageSearchText(const ClipboardDataOffer &offer);
  static QString getOfferFileSearchText(const ClipboardDataOffer &offer);
  static std::optional<QSize> readImageSize(const ClipboardDataOffer &offer);

  bool isClearSelection(const ClipboardSelection &selection) const;

  /**
   * Canonical application id for the app that produced the selection. Servers that cannot know it
   * fall back to the frontmost application.
   */
  std::optional<QString> resolveSourceApp(const std::optional<QString> &sourceApp) const;

  /**
   * Sanitize the passed selection by removing duplicate offers.
   * The selection is sanitized in place, no copy is made.
   */
  static ClipboardSelection &sanitizeSelection(ClipboardSelection &selection);

  std::expected<QByteArray, ClipboardService::OfferDecryptionError>
  decryptOffer(const QByteArray &data, ClipboardEncryptionType type) const;

  struct OfferFingerprint {
    QString mimeType;
    QString md5sum;
    std::uint64_t size;
  };

  struct PreparedSelection {
    QString preferredMimeType;
    ClipboardOfferKind kind;
    QString preferredHash;
    QString hash;
    std::vector<OfferFingerprint> fingerprints;
  };

  std::expected<PreparedSelection, QString> prepareSelection(const ClipboardSelection &selection) const;
  static QString computeSelectionHash(std::span<const OfferFingerprint> fingerprints);
  static QString computeSelectionHash(const ClipboardSelectionRecord &record);
  template <typename Offer>
  static ClipboardHistorySelectionWithOffers<Offer>
  historySelectionFromRecord(ClipboardSelectionRecord &record);
  std::expected<std::optional<QString>, QString>
  findMatchingSelection(ClipboardDatabase &db, const PreparedSelection &prepared, bool matchAllOffers) const;
  std::expected<ClipboardHistoryOffer, SelectionReadError>
  readHistoryOffer(const ClipboardSelectionOfferRecord &offer) const;

  /**
   * Indexes the offer and writes its data to disk. Meant to be called from inside a transaction.
   */
  std::optional<InsertClipboardOfferPayload> storeOffer(ClipboardDatabase &db, const QString &selectionId,
                                                        const ClipboardDataOffer &offer,
                                                        const QString &preferredMimeType,
                                                        const QString &md5sum) const;
  bool storeSelectionOffers(ClipboardDatabase &db, const QString &id, const ClipboardSelection &selection,
                            const PreparedSelection &prepared, std::vector<QString> &writtenOffers) const;
  void removeOfferFiles(std::span<const QString> ids) const;
  void postHistoryChange(ClipboardHistoryChange change);

  enum class SelectionOrigin : std::uint8_t { Capture, Import };

  QFuture<InsertSelectionResult>
  enqueueSelection(ClipboardSelection selection, SelectionOrigin origin,
                   std::optional<ClipboardImportOptions> options = std::nullopt);
  InsertSelectionResult persistSelection(const ClipboardSelection &selection, SelectionOrigin origin,
                                         const std::optional<ClipboardImportOptions> &options);

  void watchExport(const QString &selectionId, const std::filesystem::path &path);
  void removeExport(const QString &selectionId);
  void markExportChanged(const QString &selectionId);
  void syncChangedExports();

  static ClipboardOfferKind getKind(const ClipboardDataOffer &offer);

  void tagInsertedImage(const QString &id);

  void runEvictionPass();
  void armEvictionTimer(std::optional<int64_t> oldestTimestamp);

  void restoreClipboard();
  void recordClipboardObservation();

  bool m_monitoring = false;
  bool m_ignorePasswords = true;
  std::vector<std::string> m_ignoredApps;
  std::optional<std::string> m_imageTaggingModel;
  std::optional<ClipboardSelection> m_lastSelection;
  std::optional<std::int64_t> m_selectionObservedAt;
  QTimer m_restoreTimer;
  std::optional<std::chrono::seconds> m_evictionThreshold;
  bool m_preserveTaggedSelections = true;
  bool m_evictionPaused = false;
  bool m_evictionDeferred = false;
  QTimer m_historyEvictionTimer;
  // Keep writes and their queued notifications in the same order across both threads.
  std::mutex m_historyWriteMutex;
  QThreadPool m_historyWritePool;
};
