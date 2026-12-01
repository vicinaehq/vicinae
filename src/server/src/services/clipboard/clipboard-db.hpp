#pragma once
#include <cstdint>
#include <QString>
#include <QStringList>
#include <optional>
#include <functional>
#include <vector>
#include "common/paginated.hpp"
#include "db/database.hpp"
#include "services/clipboard/link-metadata.hpp"

enum class ClipboardEncryptionType : std::uint8_t {
  None,
  Local,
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

struct InsertClipboardHistoryLine {
  QString mimeType;
  QString textPreview;
  QString md5sum;
};

struct ClipboardHistoryEntry {
  QString id;
  QString mimeType;
  QString textPreview;
  uint64_t pinnedAt;
  QString keywords;
  // written by a model rather than by the user
  bool keywordsGenerated = false;
  QString md5sum;
  uint64_t updatedAt;
  uint64_t size;
  ClipboardOfferKind kind;
  std::optional<QString> urlHost;
  ClipboardEncryptionType encryption;
  std::optional<QString> linkTitle;
  std::optional<QString> linkDescription;
  std::optional<QString> linkImage;
};

struct ClipboardListSettings {
  QString query;
  std::optional<ClipboardOfferKind> kind;
};

struct ClipboardSelectionOfferRecord {
  QString id;
  QString mimeType;
  ClipboardEncryptionType encryption;
};

struct ClipboardSelectionRecord {
  std::vector<ClipboardSelectionOfferRecord> offers;
  std::optional<QString> source;
  ClipboardOfferKind kind = ClipboardOfferKind::Unknown;
};

struct RemovedSelections {
  std::vector<QString> selections;
  // so that the clipboard service can remove them from disk
  std::vector<QString> offers;

  void add(const QString &selectionId, const QString &offerId) {
    if (selections.empty() || selections.back() != selectionId) selections.emplace_back(selectionId);
    offers.emplace_back(offerId);
  }
};

class ClipboardDatabase {

public:
  using TxHandle = std::function<bool(ClipboardDatabase *db)>;

  bool transaction(const TxHandle &handle);

  std::optional<ClipboardSelectionRecord> findSelection(const QString &id);

  PaginatedResponse<ClipboardHistoryEntry> query(int limit = 100, int offset = 0,
                                                 const ClipboardListSettings &opts = {}) const;

  static QStringList searchTerms(const QString &query);

  std::optional<RemovedSelections> removeAll(bool preserveTagged = false);

  bool setKeywords(const QString &id, const QString &keywords);
  std::optional<QString> retrieveKeywords(const QString &id);

  /**
   * Gives the selection a title and keywords written by a model. Unlike keywords set by the user, these do
   * not make the selection count as tagged. Fails if the selection is gone.
   */
  bool applyGeneratedMetadata(const QString &id, const QString &title, const QString &keywords);

  /**
   * Stores the preview of the page behind a copied link and makes its title and description searchable.
   * Fails if the selection is gone.
   */
  bool setLinkMetadata(const QString &id, const LinkMetadata::Metadata &metadata);

  bool setPinned(const QString &id, bool pinned);
  bool tryBubbleUpSelection(const QString &idLike);
  bool insertSelection(const InsertSelectionPayload &payload);
  bool insertOffer(const InsertClipboardOfferPayload &payload);
  bool indexSelectionContent(const QString &selectionId, const QString &content);
  std::vector<QString> removeSelection(const QString &selectionId);

  /**
   * Removes the offers and the indexed content of a selection, keeping the selection itself and its keywords.
   * Returns the IDs of the removed offers. Meant to be called from inside a transaction.
   */
  std::optional<std::vector<QString>> clearSelectionOffers(const QString &selectionId);
  bool setSelectionHash(const QString &selectionId, const QString &hash, int offerCount);

  std::optional<PreferredClipboardOfferRecord> findPreferredOffer(const QString &selectionId);

  RemovedSelections evictOlderThan(std::chrono::seconds secs, bool preserveTagged = true);

  std::optional<int64_t> oldestEvictableTimestamp(bool preserveTagged = true);

  void runMigrations();

  explicit ClipboardDatabase(std::optional<db::EncryptionKey> key);
  ClipboardDatabase(ClipboardDatabase &&other) noexcept;
  ~ClipboardDatabase() = default;

private:
  db::Database m_db;
};
