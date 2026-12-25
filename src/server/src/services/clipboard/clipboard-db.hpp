#pragma once
#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <functional>
#include <optional>
#include <vector>
#include <QString>
#include <QStringList>
#include "common/paginated.hpp"
#include "db/database.hpp"

enum class ClipboardEncryptionType : std::uint8_t {
  None,
  Local,
};

enum class ClipboardRemovalError : std::uint8_t {
  SelectionNotFound,
  DatabaseError,
};

struct PreferredClipboardOfferRecord {
  QString id;
  QString mimeType;
  ClipboardEncryptionType encryption;
};

enum class ClipboardOfferKind : std::uint8_t {
  Unknown = 0,
  Text,
  Link,
  Image,
  File,
  Count /* a link ot a file */
};

struct InsertSelectionPayload {
  QString id;
  int offerCount;
  QString hash;
  QString preferredMimeType;
  ClipboardOfferKind kind;
  std::optional<QString> source;
  std::int64_t createdAt;
  std::int64_t updatedAt;
  std::optional<std::int64_t> pinnedAt;
};

struct InsertClipboardOfferPayload {
  QString id;
  QString selectionId;
  QString mimeType;
  QString textPreview;
  QString md5sum;
  ClipboardEncryptionType encryption;
  ClipboardOfferKind kind;
  quint64 size;
  std::optional<QString> urlHost;
};

struct ClipboardHistoryEntry {
  QString id;
  QString mimeType;
  QString textPreview;
  std::optional<std::int64_t> pinnedAt;
  QString keywords;
  // written by a model rather than by the user
  bool keywordsGenerated = false;
  QString md5sum;
  std::int64_t updatedAt;
  uint64_t size;
  ClipboardOfferKind kind;
  std::optional<QString> urlHost;
  ClipboardEncryptionType encryption;
  std::vector<QString> offerMimeTypes;
};

struct ClipboardListSettings {
  QString query;
  std::optional<ClipboardOfferKind> kind;
};

struct ClipboardSelectionOfferRecord {
  QString id;
  QString mimeType;
  ClipboardEncryptionType encryption;
  std::uint64_t size;
  QString md5sum;
};

struct ClipboardSelectionRecord {
  QString id;
  std::vector<ClipboardSelectionOfferRecord> offers;
  std::optional<QString> source;
  ClipboardOfferKind kind = ClipboardOfferKind::Unknown;
  std::optional<std::size_t> offerCount;
  QString preferredMimeType;
  QString textPreview;
  std::int64_t createdAt;
  std::int64_t updatedAt;
  std::optional<std::int64_t> pinnedAt;
  QString keywords;
  bool keywordsGenerated;
};

struct RemovedSelections {
  std::vector<QString> selections;
  // so that the clipboard service can remove them from disk
  std::vector<QString> offers;
};

class ClipboardDatabase {

public:
  using TxHandle = std::function<bool(ClipboardDatabase *db)>;

  bool transaction(const TxHandle &handle);

  std::optional<ClipboardSelectionRecord> findSelection(const QString &id);
  std::expected<std::optional<ClipboardSelectionRecord>, QString> readSelectionRecord(const QString &id);
  std::expected<std::vector<ClipboardSelectionRecord>, QString> listSelectionRecords(const QString &afterId,
                                                                                     int limit);
  std::expected<std::vector<QString>, QString>
  findSelectionIdsByOfferHash(const QString &hash, const std::optional<QString> &mimeType, int limit = -1);

  PaginatedResponse<ClipboardHistoryEntry> query(int limit = 100, int offset = 0,
                                                 const ClipboardListSettings &opts = {}) const;

  static QStringList searchTerms(const QString &query);

  std::optional<RemovedSelections> removeAll(bool preserveTagged = false);

  bool setKeywords(const QString &id, const QString &keywords);
  std::optional<QString> retrieveKeywords(const QString &id);

  /**
   * Gives the selection a title and keywords written by a model. Unlike keywords set by the user, these do
   * not make the selection count as tagged. Returns whether keywords were written, or no value on failure.
   */
  std::optional<bool> applyGeneratedMetadata(const QString &id, const QString &title,
                                             const QString &keywords);

  bool setPinned(const QString &id, bool pinned);
  bool tryBubbleUpSelection(const QString &idLike);
  bool updateSelectionTimestamps(const QString &id, std::optional<std::int64_t> updatedAt,
                                 const std::optional<std::optional<std::int64_t>> &pinnedAt);
  bool insertSelection(const InsertSelectionPayload &payload);
  bool insertOffer(const InsertClipboardOfferPayload &payload);
  bool indexSelectionContent(const QString &selectionId, const QString &content);
  std::expected<std::vector<QString>, ClipboardRemovalError> removeSelection(const QString &selectionId);

  /**
   * Removes the offers and the indexed content of a selection, keeping the selection itself and its keywords.
   * Returns the IDs of the removed offers. Meant to be called from inside a transaction.
   */
  std::optional<std::vector<QString>> clearSelectionOffers(const QString &selectionId);
  bool setSelectionHash(const QString &selectionId, const QString &hash, int offerCount);
  bool setSelectionOfferMetadata(const QString &id, const QString &hash, int offerCount,
                                 const QString &preferredMimeType, ClipboardOfferKind kind);

  std::optional<PreferredClipboardOfferRecord> findPreferredOffer(const QString &selectionId);

  std::optional<RemovedSelections> evictOlderThan(std::chrono::seconds secs, bool preserveTagged = true);

  std::optional<int64_t> oldestEvictableTimestamp(bool preserveTagged = true);

  void runMigrations();

  explicit ClipboardDatabase(const std::filesystem::path &path,
                             std::optional<db::EncryptionKey> key = std::nullopt);
  ClipboardDatabase(ClipboardDatabase &&other) noexcept;
  ~ClipboardDatabase() = default;

private:
  std::optional<RemovedSelections> removeSelections(bool preserveTagged,
                                                    std::optional<std::chrono::seconds> maxAge);

  db::Database m_db;
};
