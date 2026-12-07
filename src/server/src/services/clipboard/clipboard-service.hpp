#pragma once
#include "command/command-types.hpp"
#include "common/types.hpp"
#include "services/clipboard/clipboard-content.hpp"
#include "services/clipboard/clipboard-db.hpp"
#include "services/clipboard/clipboard-encrypter.hpp"
#include "services/clipboard/clipboard-server.hpp"
#include "services/clipboard/link-preview-fetcher.hpp"
#include <QSize>
#include <QString>
#include <chrono>
#include <expected>
#include <filesystem>
#include <optional>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <QFileSystemWatcher>
#include <qcontainerfwd.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <qfuture.h>
#include <qfuturewatcher.h>
#include <qimage.h>
#include <qmimedata.h>
#include <qmimedatabase.h>
#include <qstringview.h>
#include <QTimer>

class AppService;
class AppRuntime;

namespace AI {
class BackgroundQueue;
}

class ClipboardService : public QObject, public NonCopyable {
  Q_OBJECT

signals:
  void allSelectionsRemoved() const;
  void itemCopied(const InsertClipboardHistoryLine &item) const;
  void itemInserted(const ClipboardHistoryEntry &entry) const;
  void selectionPinStatusChanged(const QString &id, bool pinned) const;
  void selectionKeywordsChanged(const QString &id, const QString &keywords) const;
  void selectionMetadataGenerated(const QString &id) const;
  void selectionRemoved(const QString &id) const;
  void selectionContentChanged(const QString &id) const;
  /**
   * When a selection is copied, its update time is modified which makes it appear on top
   * of the list.
   */
  void selectionUpdated() const;
  void monitoringChanged(bool value) const;
  void primarySelectionChanged(const QString &text) const;
  void selectionObserved() const;

public:
  enum class OfferDecryptionError {
    DecryptionRequired, // if encryption is disabled and data was previous encrypted
    DecryptionFailed,
    DataUnavailable,
  };

  ClipboardService(const std::filesystem::path &path, AppService &appService, AppRuntime &appRuntime,
                   AI::BackgroundQueue &aiQueue, std::optional<db::EncryptionKey> key = std::nullopt);

  static QString readText();
  static Clipboard::ReadContent readContent();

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
  AbstractClipboardServer *clipboardServer() const;
  bool removeSelection(const QString &id);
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
  ClipboardSelection retrieveSelection(int offset = 0);
  std::optional<ClipboardSelection> retrieveSelectionById(const QString &id);
  bool copySelectionRecord(const QString &id, const Clipboard::CopyOptions &options);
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

  /**
   * Whether the pages behind copied web links are fetched to show their title, description and image.
   */
  void setLinkPreviews(bool value);
  bool isEncryptionReady() const;

  /**
   * std::nullopt to disable eviction
   */
  void setHistoryEvictionThreshold(std::optional<std::chrono::seconds> threshold,
                                   bool preserveTaggedSelections = true);

  void pauseEviction();
  void resumeEviction();

private:
  ClipboardDatabase openDatabase() const { return ClipboardDatabase(m_dbKey); }

  std::unique_ptr<ClipboardEncrypter> m_encrypter;

  QMimeDatabase _mimeDb;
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

  /**
   * Unique selection hash obtained by hashing all the data offer hashes together.
   * This is used to prevent reinserting the exact same selection multiple times.
   */
  QByteArray computeSelectionHash(const ClipboardSelection &selection) const;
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

  struct StoredOffer {
    QString md5sum;
    QString textPreview;
  };

  /**
   * Indexes the offer and writes its data to disk. Meant to be called from inside a transaction.
   */
  std::optional<StoredOffer> storeOffer(ClipboardDatabase &db, const QString &selectionId,
                                        const ClipboardDataOffer &offer,
                                        const QString &preferredMimeType) const;

  void watchExport(const QString &selectionId, const std::filesystem::path &path);
  void removeExport(const QString &selectionId);
  void markExportChanged(const QString &selectionId);
  void syncChangedExports();

  static ClipboardOfferKind getKind(const ClipboardDataOffer &offer);

  void tagInsertedImage(const ClipboardHistoryEntry &entry);
  void fetchLinkPreview(const ClipboardHistoryEntry &entry);
  void applyLinkMetadata(const QString &id, const LinkMetadata::Metadata &metadata);

  void runEvictionPass();
  void armEvictionTimer(std::optional<int64_t> oldestTimestamp);

  void restoreClipboard();

  bool m_monitoring = false;
  bool m_ignorePasswords = true;
  std::vector<std::string> m_ignoredApps;
  std::optional<std::string> m_imageTaggingModel;
  bool m_linkPreviews = false;
  LinkPreviewFetcher m_linkPreviewFetcher;
  std::optional<ClipboardSelection> m_lastSelection;
  QTimer m_restoreTimer;
  QFutureWatcher<std::expected<ClipboardHistoryEntry, QString>> m_indexingSelection;
  std::optional<std::chrono::seconds> m_evictionThreshold;
  bool m_preserveTaggedSelections = true;
  bool m_evictionPaused = false;
  bool m_evictionDeferred = false;
  QTimer m_historyEvictionTimer;
};
