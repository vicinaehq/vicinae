#include <chrono>
#include <filesystem>
#include <format>
#include <ranges>
#include <string_view>
#include <utility>
#include <QDateTime>
#include <QLoggingCategory>
#include <QScopeGuard>
#include "clipboard-db.hpp"
#include "utils/migration-manager/migration-manager.hpp"

extern "C" int vicinaeFuzzyTrigramInit(sqlite3 *, char **, const void *);

static constexpr qsizetype MAX_INDEXED_CONTENT_SIZE = 1 << 16;

// a selection the user neither pinned nor gave keywords to: the only kind that gets evicted or mass deleted
// when tagged selections are preserved
static constexpr std::string_view UNTAGGED_SELECTION =
    "pinned_at IS NULL AND (keywords == '' OR keywords_generated = 1)";

// fuzzy_trigram strips separators: a term without a 3+ run of word chars ("->>", "a!b")
// yields no trigrams, so MATCH would find nothing and the instr scan must be used instead
static bool hasTrigramRun(const QString &word) {
  int run = 0;

  for (QChar const c : word) {
    bool const wordChar = c.unicode() >= 0x80 || c.isLetterOrNumber();
    run = wordChar ? run + 1 : 0;
    if (run >= 3) return true;
  }

  return false;
}

static constexpr const char *CLIPBOARD_PRAGMAS[] = {
    "PRAGMA journal_mode = WAL", "PRAGMA synchronous = normal", "PRAGMA journal_size_limit = 6144000",
    "PRAGMA foreign_keys = ON"};

static constexpr std::string_view SELECTION_COLUMNS = R"(
    SELECT s.source, o.id, o.mime_type, o.encryption_type, s.kind, s.offer_count, o.size,
           o.content_hash_md5, s.preferred_mime_type, s.created_at, s.updated_at, s.pinned_at,
           s.keywords, s.keywords_generated, o.text_preview, s.id
)";

static ClipboardSelectionRecord selectionFromRow(const db::Statement &stmt, QString id) {
  ClipboardSelectionRecord selection{
      .id = std::move(id),
      .kind = static_cast<ClipboardOfferKind>(stmt.columnInt(4)),
      .preferredMimeType = stmt.columnQString(8),
      .createdAt = stmt.columnInt64(9),
      .updatedAt = stmt.columnInt64(10),
      .keywords = stmt.columnQString(12),
      .keywordsGenerated = stmt.columnInt(13) != 0,
  };
  if (!stmt.isNull(0)) selection.source = stmt.columnQString(0);
  if (!stmt.isNull(5)) selection.offerCount = stmt.columnUInt64(5);
  if (!stmt.isNull(11)) selection.pinnedAt = stmt.columnInt64(11);
  selection.offers.reserve(4);
  return selection;
}

static void appendSelectionOffer(ClipboardSelectionRecord &selection, const db::Statement &stmt) {
  if (stmt.isNull(1)) return;
  auto mimeType = stmt.columnQString(2);
  if (mimeType == selection.preferredMimeType) selection.textPreview = stmt.columnQString(14);
  selection.offers.emplace_back(ClipboardSelectionOfferRecord{
      .id = stmt.columnQString(1),
      .mimeType = std::move(mimeType),
      .encryption = static_cast<ClipboardEncryptionType>(stmt.columnInt(3)),
      .size = stmt.columnUInt64(6),
      .md5sum = stmt.columnQString(7),
  });
}

std::optional<ClipboardSelectionRecord> ClipboardDatabase::findSelection(const QString &id) {
  auto result = readSelectionRecord(id);
  return result ? std::move(*result) : std::nullopt;
}

std::expected<std::optional<ClipboardSelectionRecord>, QString>
ClipboardDatabase::readSelectionRecord(const QString &id) {
  auto stmt = m_db.prepare(std::format("{}{}", SELECTION_COLUMNS, R"(
    FROM selection s
    LEFT JOIN data_offer o ON o.selection_id = s.id
    WHERE s.id = :id
  )"));
  if (!stmt) return std::unexpected(QString::fromStdString(m_db.lastError()));
  stmt.bind(":id", id);

  std::optional<ClipboardSelectionRecord> selection;

  while (stmt.step()) {
    if (!selection) selection.emplace(selectionFromRow(stmt, id));
    appendSelectionOffer(*selection, stmt);
  }

  if (sqlite3_errcode(m_db.handle()) != SQLITE_DONE) {
    return std::unexpected(QString::fromStdString(m_db.lastError()));
  }
  return selection;
}

std::expected<std::vector<ClipboardSelectionRecord>, QString>
ClipboardDatabase::listSelectionRecords(const QString &afterId, int limit) {
  auto stmt = m_db.prepare(std::format(R"(
    WITH page AS (
      SELECT * FROM selection WHERE id > :after_id ORDER BY id LIMIT :limit
    )
    {}
    FROM page s
    LEFT JOIN data_offer o ON o.selection_id = s.id
    ORDER BY s.id
  )",
                                       SELECTION_COLUMNS));
  if (!stmt) return std::unexpected(QString::fromStdString(m_db.lastError()));
  stmt.bind(":after_id", afterId);
  stmt.bind(":limit", limit);

  std::vector<ClipboardSelectionRecord> selections;
  selections.reserve(limit);
  while (stmt.step()) {
    auto id = stmt.columnQString(15);
    if (selections.empty() || selections.back().id != id) {
      selections.emplace_back(selectionFromRow(stmt, std::move(id)));
    }
    appendSelectionOffer(selections.back(), stmt);
  }
  if (sqlite3_errcode(m_db.handle()) != SQLITE_DONE) {
    return std::unexpected(QString::fromStdString(m_db.lastError()));
  }
  return selections;
}

std::expected<std::vector<QString>, QString>
ClipboardDatabase::findSelectionIdsByOfferHash(const QString &hash, const std::optional<QString> &mimeType,
                                               int limit) {
  auto stmt = m_db.prepare(R"(
    SELECT s.id FROM selection s
    WHERE EXISTS (
      SELECT 1 FROM data_offer o
      WHERE o.selection_id = s.id AND o.mime_type = coalesce(:mime_type, s.preferred_mime_type)
        AND o.content_hash_md5 = :hash
    )
    ORDER BY s.updated_at DESC, s.id LIMIT :limit
  )");
  if (!stmt) return std::unexpected(QString::fromStdString(m_db.lastError()));
  stmt.bind(":hash", hash);
  stmt.bind(":mime_type", mimeType);
  stmt.bind(":limit", limit);

  std::vector<QString> ids;
  while (stmt.step())
    ids.emplace_back(stmt.columnQString(0));
  if (sqlite3_errcode(m_db.handle()) != SQLITE_DONE) {
    return std::unexpected(QString::fromStdString(m_db.lastError()));
  }
  return ids;
}

PaginatedResponse<ClipboardHistoryEntry> ClipboardDatabase::query(int limit, int offset,
                                                                  const ClipboardListSettings &opts) const {

  PaginatedResponse<ClipboardHistoryEntry> response;
  response.data.reserve(limit);

  QString queryString;
  QStringList matchPhrases;
  QStringList shortTerms;

  for (const QString &word : searchTerms(opts.query)) {
    if (hasTrigramRun(word)) {
      matchPhrases << '"' + QString(word).replace('"', "\"\"") + '"';
    } else {
      shortTerms << word;
    }
  }

  bool const hasQuery = !matchPhrases.isEmpty() || !shortTerms.isEmpty();
  bool const hasFilters = hasQuery || opts.kind.has_value();

  if (!hasFilters) {
    queryString = QString(R"(
      SELECT
        s.id,
        o.mime_type,
        o.text_preview,
        s.pinned_at,
        o.content_hash_md5,
        s.updated_at,
        o.size,
        s.kind,
        o.url_host,
        o.encryption_type,
        s.total_count,
        s.keywords,
        s.keywords_generated,
        (SELECT group_concat(mime_type, char(10)) FROM data_offer WHERE selection_id = s.id)
      FROM (
        SELECT id, pinned_at, updated_at, kind, preferred_mime_type, keywords, keywords_generated,
               COUNT(*) OVER() as total_count
        FROM selection
        ORDER BY pinned_at DESC, updated_at DESC
        LIMIT %1 OFFSET %2
      ) s
      JOIN data_offer o
        ON o.selection_id = s.id
        AND o.mime_type = s.preferred_mime_type
    )")
                      .arg(limit)
                      .arg(offset);
  } else {
    queryString = R"(
      SELECT
        selection.id,
        o.mime_type,
        o.text_preview,
        pinned_at,
        o.content_hash_md5,
        updated_at,
        o.size,
        selection.kind,
        o.url_host,
        o.encryption_type,
        COUNT(*) OVER() as count,
        selection.keywords,
        selection.keywords_generated,
        (SELECT group_concat(mime_type, char(10)) FROM data_offer WHERE selection_id = selection.id)
      FROM selection
      JOIN data_offer o
        ON o.selection_id = selection.id
        AND o.mime_type = selection.preferred_mime_type
    )";

    if (hasQuery) { queryString += " JOIN selection_fts ON selection_fts.selection_id = selection.id "; }

    QStringList conditions;

    if (!matchPhrases.isEmpty()) { conditions << "selection_fts MATCH :fts_query"; }
    for (int i = 0; i != shortTerms.size(); ++i) {
      conditions << QString("instr(lower(selection_fts.content), lower(:term%1)) > 0").arg(i);
    }
    if (opts.kind) { conditions << "selection.kind = :kind"; }

    if (!conditions.isEmpty()) { queryString += " WHERE " + conditions.join(" AND "); }

    queryString += " GROUP BY selection.id ";
    queryString += " ORDER BY pinned_at DESC, updated_at DESC";
    queryString = QString("SELECT * FROM (%1) LIMIT %2 OFFSET %3").arg(queryString).arg(limit).arg(offset);
  }

  auto stmt = m_db.prepare(queryString.toStdString());

  if (opts.kind) { stmt.bind(":kind", static_cast<int>(*opts.kind)); }
  if (!matchPhrases.isEmpty()) { stmt.bind(":fts_query", matchPhrases.join(" AND ")); }
  for (int i = 0; i != shortTerms.size(); ++i) {
    stmt.bind(QString(":term%1").arg(i).toUtf8().constData(), shortTerms.at(i));
  }

  while (stmt.step()) {
    ClipboardHistoryEntry dto{.id = stmt.columnQString(0),
                              .mimeType = stmt.columnQString(1),
                              .textPreview = stmt.columnQString(2),
                              .pinnedAt = stmt.isNull(3) ? std::nullopt : std::optional(stmt.columnInt64(3)),
                              .keywords = stmt.columnQString(11),
                              .keywordsGenerated = stmt.columnInt(12) != 0,
                              .md5sum = stmt.columnQString(4),
                              .updatedAt = stmt.columnInt64(5),
                              .size = stmt.columnUInt64(6),
                              .kind = static_cast<ClipboardOfferKind>(stmt.columnInt(7)),
                              .encryption = static_cast<ClipboardEncryptionType>(stmt.columnInt(9))};

    if (!stmt.isNull(8)) { dto.urlHost = stmt.columnQString(8); }

    dto.offerMimeTypes =
        stmt.columnQString(13).split('\n', Qt::SkipEmptyParts) | std::ranges::to<std::vector>();

    response.totalCount = stmt.columnInt(10);
    response.data.push_back(dto);
  }

  response.totalPages = ceil(static_cast<double>(response.totalCount) / limit);
  response.currentPage = ceil(static_cast<double>(offset) / limit);

  return response;
}

QStringList ClipboardDatabase::searchTerms(const QString &query) {
  return query.simplified().split(' ', Qt::SkipEmptyParts);
}

std::optional<QString> ClipboardDatabase::retrieveKeywords(const QString &id) {
  auto stmt = m_db.prepare("SELECT keywords FROM selection WHERE id = :id");
  stmt.bind(":id", id);

  if (!stmt.step()) return std::nullopt;

  return stmt.columnQString(0);
}

bool ClipboardDatabase::setKeywords(const QString &id, const QString &keywords) {
  auto stmt =
      m_db.prepare("UPDATE selection SET keywords = :keywords, keywords_generated = 0 WHERE id = :id");
  stmt.bind(":id", id);
  stmt.bind(":keywords", keywords);

  if (!stmt.exec()) {
    qWarning() << "Failed to set keywords for id" << id << m_db.lastError().c_str();
    return false;
  }

  return m_db.changes() == 1;
}

std::optional<bool> ClipboardDatabase::applyGeneratedMetadata(const QString &id, const QString &title,
                                                              const QString &keywords) {
  bool keywordsUpdated = false;
  const bool committed = transaction([&](auto *) {
    auto offer = m_db.prepare(R"(
      SELECT o.id, o.text_preview
      FROM data_offer o
      JOIN selection s ON s.id = o.selection_id
      WHERE s.id = :id AND o.mime_type = s.preferred_mime_type
    )");
    offer.bind(":id", id);

    if (!offer.step()) return false;

    const auto offerId = offer.columnQString(0);
    const auto previousTitle = offer.columnQString(1);

    auto unindex = m_db.prepare("DELETE FROM selection_fts WHERE selection_id = :id AND content = :content");
    unindex.bind(":id", id);
    unindex.bind(":content", previousTitle);

    auto rename = m_db.prepare("UPDATE data_offer SET text_preview = :title WHERE id = :id");
    rename.bind(":id", offerId);
    rename.bind(":title", title);

    // keywords the user typed while the model was running are left alone
    auto tag = m_db.prepare(R"(
      UPDATE selection SET keywords = :keywords, keywords_generated = 1
      WHERE id = :id AND (keywords == '' OR keywords_generated = 1)
    )");
    tag.bind(":id", id);
    tag.bind(":keywords", keywords);

    if (!unindex.exec() || !rename.exec() || !indexSelectionContent(id, title) || !tag.exec()) {
      qWarning() << "Failed to apply generated metadata for id" << id << m_db.lastError().c_str();
      return false;
    }

    keywordsUpdated = m_db.changes() == 1;
    return true;
  });
  if (!committed) return std::nullopt;
  return keywordsUpdated;
}

std::optional<RemovedSelections> ClipboardDatabase::removeAll(bool preserveTagged) {
  return removeSelections(preserveTagged, std::nullopt);
}

std::optional<RemovedSelections>
ClipboardDatabase::removeSelections(bool preserveTagged, std::optional<std::chrono::seconds> maxAge) {
  RemovedSelections removed;
  removed.selections.reserve(16);
  removed.offers.reserve(16);

  const bool committed = transaction([&](auto *) {
    std::string condition;
    if (maxAge) {
      condition =
          std::format(" WHERE {} - updated_at > {}", QDateTime::currentSecsSinceEpoch(), maxAge->count());
    }
    if (preserveTagged) {
      condition += condition.empty() ? " WHERE " : " AND ";
      condition += UNTAGGED_SELECTION;
    }

    const bool clearEntireHistory = condition.empty();
    const auto candidates = clearEntireHistory
                                ? std::string{"SELECT id, NULL FROM selection"}
                                : std::format("SELECT s.id, o.id FROM selection s LEFT JOIN data_offer o "
                                              "ON o.selection_id = s.id{} ORDER BY s.id",
                                              condition);
    {
      auto stmt = m_db.prepare(candidates);
      if (!stmt) return false;
      while (stmt.step()) {
        auto id = stmt.columnQString(0);
        if (removed.selections.empty() || removed.selections.back() != id) {
          removed.selections.emplace_back(std::move(id));
        }
        if (!stmt.isNull(1)) removed.offers.emplace_back(stmt.columnQString(1));
      }
      if (sqlite3_errcode(m_db.handle()) != SQLITE_DONE) return false;
    }

    if (clearEntireHistory) {
      if (!m_db.exec("DELETE FROM selection_fts") || !m_db.exec("DELETE FROM data_offer")) return false;
    } else if (!maxAge && !m_db.exec(std::format("DELETE FROM selection_fts WHERE selection_id IN "
                                                 "(SELECT id FROM selection{})",
                                                 condition))) {
      return false;
    }

    if (!m_db.exec("DELETE FROM selection" + condition) ||
        !std::cmp_equal(m_db.changes(), removed.selections.size())) {
      return false;
    }
    return !maxAge || removed.selections.empty() ||
           m_db.exec("DELETE FROM selection_fts WHERE selection_id NOT IN (SELECT id FROM selection)");
  });
  if (!committed) return std::nullopt;
  return removed;
}

std::expected<std::vector<QString>, ClipboardRemovalError>
ClipboardDatabase::removeSelection(const QString &selectionId) {
  bool found = false;
  std::vector<QString> deletedOffers;
  deletedOffers.reserve(1);

  const bool committed = transaction([&](ClipboardDatabase *) {
    auto offers = m_db.prepare(R"(
      SELECT o.id FROM selection s
      LEFT JOIN data_offer o ON o.selection_id = s.id
      WHERE s.id = :id
    )");
    if (!offers) return false;
    offers.bind(":id", selectionId);

    while (offers.step()) {
      found = true;
      if (!offers.isNull(0)) deletedOffers.emplace_back(offers.columnQString(0));
    }
    if (sqlite3_errcode(m_db.handle()) != SQLITE_DONE) return false;
    if (!found) return true;

    auto selection = m_db.prepare("DELETE FROM selection WHERE id = :id");
    selection.bind(":id", selectionId);
    if (!selection.exec() || m_db.changes() != 1) return false;

    auto index = m_db.prepare("DELETE FROM selection_fts WHERE selection_id = :id");
    index.bind(":id", selectionId);
    return index.exec();
  });

  if (!committed) return std::unexpected(ClipboardRemovalError::DatabaseError);
  if (!found) return std::unexpected(ClipboardRemovalError::SelectionNotFound);
  return deletedOffers;
}

std::optional<PreferredClipboardOfferRecord>
ClipboardDatabase::findPreferredOffer(const QString &selectionId) {
  auto stmt = m_db.prepare(R"(
    SELECT o.id, o.encryption_type, o.mime_type FROM data_offer o
    JOIN selection s ON s.id = o.selection_id
    WHERE o.mime_type = s.preferred_mime_type
    AND selection_id = :selection
  )");
  stmt.bind(":selection", selectionId);

  if (!stmt.step()) {
    qCritical() << "No match for default mime type";
    return {};
  }

  return PreferredClipboardOfferRecord{.id = stmt.columnQString(0),
                                       .mimeType = stmt.columnQString(2),
                                       .encryption = static_cast<ClipboardEncryptionType>(stmt.columnInt(1))};
}

std::optional<std::vector<QString>> ClipboardDatabase::clearSelectionOffers(const QString &selectionId) {
  auto offerStmt = m_db.prepare("DELETE FROM data_offer WHERE selection_id = :selection_id RETURNING id");
  if (!offerStmt) return std::nullopt;
  offerStmt.bind(":selection_id", selectionId);

  std::vector<QString> deletedOffers;

  while (offerStmt.step()) {
    deletedOffers.emplace_back(offerStmt.columnQString(0));
  }
  if (sqlite3_errcode(m_db.handle()) != SQLITE_DONE) return std::nullopt;

  auto unindex = m_db.prepare("DELETE FROM selection_fts WHERE selection_id = :id");
  unindex.bind(":id", selectionId);
  auto reindexKeywords = m_db.prepare(R"(
    INSERT INTO selection_fts (selection_id, content)
    SELECT id, keywords FROM selection WHERE id = :id AND keywords != ''
  )");
  reindexKeywords.bind(":id", selectionId);

  if (!unindex.exec() || !reindexKeywords.exec()) {
    qWarning() << "Failed to clear indexed content for selection" << selectionId << m_db.lastError().c_str();
    return std::nullopt;
  }

  return deletedOffers;
}

bool ClipboardDatabase::setSelectionHash(const QString &selectionId, const QString &hash, int offerCount) {
  auto stmt =
      m_db.prepare("UPDATE selection SET hash_md5 = :hash, offer_count = :offer_count WHERE id = :id");
  stmt.bind(":id", selectionId);
  stmt.bind(":hash", hash);
  stmt.bind(":offer_count", offerCount);

  return stmt.exec();
}

bool ClipboardDatabase::setSelectionOfferMetadata(const QString &id, const QString &hash, int offerCount,
                                                  const QString &preferredMimeType, ClipboardOfferKind kind) {
  auto stmt = m_db.prepare(R"(
    UPDATE selection SET hash_md5 = :hash, offer_count = :offer_count,
      preferred_mime_type = :mime_type, kind = :kind,
      keywords = CASE WHEN keywords_generated THEN '' ELSE keywords END, keywords_generated = 0
    WHERE id = :id
  )");
  stmt.bind(":id", id);
  stmt.bind(":hash", hash);
  stmt.bind(":offer_count", offerCount);
  stmt.bind(":mime_type", preferredMimeType);
  stmt.bind(":kind", static_cast<int>(kind));
  return stmt.exec() && m_db.changes() == 1;
}

bool ClipboardDatabase::setPinned(const QString &id, bool pinned) {
  std::optional<std::int64_t> pinnedAt;
  if (pinned) pinnedAt = QDateTime::currentSecsSinceEpoch();
  return updateSelectionTimestamps(id, std::nullopt,
                                   std::optional<std::optional<std::int64_t>>{std::in_place, pinnedAt});
}

bool ClipboardDatabase::insertSelection(const InsertSelectionPayload &payload) {
  auto stmt = m_db.prepare(R"(
    INSERT INTO selection (id, kind, offer_count, hash_md5, preferred_mime_type, source,
                           created_at, updated_at, pinned_at)
    VALUES (:id, :kind, :offer_count, :hash_md5, :preferred_mime_type, :source,
            :created_at, :updated_at, :pinned_at)
  )");
  stmt.bind(":id", payload.id);
  stmt.bind(":kind", static_cast<int>(payload.kind));
  stmt.bind(":offer_count", payload.offerCount);
  stmt.bind(":hash_md5", payload.hash);
  stmt.bind(":preferred_mime_type", payload.preferredMimeType);
  stmt.bind(":source", payload.source);
  stmt.bind(":created_at", payload.createdAt);
  stmt.bind(":updated_at", payload.updatedAt);
  stmt.bind(":pinned_at", payload.pinnedAt);

  if (!stmt.exec()) {
    qCritical() << "Failed to insert selection" << m_db.lastError().c_str();
    return false;
  }

  return true;
}

bool ClipboardDatabase::transaction(const TxHandle &handle) {
  if (!m_db.exec("BEGIN IMMEDIATE")) return false;
  auto rollback = qScopeGuard([this] { m_db.exec("ROLLBACK"); });

  if (!handle(this) || !m_db.exec("COMMIT")) return false;
  rollback.dismiss();
  return true;
}

bool ClipboardDatabase::tryBubbleUpSelection(const QString &idLike) {
  auto stmt = m_db.prepare("UPDATE selection SET updated_at = :updated_at WHERE id = :id");
  stmt.bind(":id", idLike);
  stmt.bind(":updated_at", static_cast<int64_t>(QDateTime::currentSecsSinceEpoch()));

  if (!stmt.exec()) {
    qCritical() << "Failed to execute clipboard update";
    return false;
  }

  return m_db.changes() > 0;
}

bool ClipboardDatabase::updateSelectionTimestamps(
    const QString &id, std::optional<std::int64_t> updatedAt,
    const std::optional<std::optional<std::int64_t>> &pinnedAt) {
  auto stmt = m_db.prepare(R"(
    UPDATE selection SET updated_at = COALESCE(:updated_at, updated_at),
        pinned_at = CASE WHEN :set_pin THEN :pinned_at ELSE pinned_at END
    WHERE id = :id
  )");
  stmt.bind(":id", id);
  stmt.bind(":updated_at", updatedAt);
  stmt.bind(":set_pin", pinnedAt.has_value());
  stmt.bind(":pinned_at", pinnedAt.value_or(std::nullopt));
  return stmt.exec() && m_db.changes() == 1;
}

bool ClipboardDatabase::indexSelectionContent(const QString &selectionId, const QString &content) {
  auto stmt = m_db.prepare(R"(
    INSERT INTO selection_fts (selection_id, content) VALUES (:selection_id, :content);
  )");
  stmt.bind(":selection_id", selectionId);
  stmt.bind(":content", content.left(MAX_INDEXED_CONTENT_SIZE));

  if (!stmt.exec()) {
    qCritical() << "failed to index text" << stmt.lastError().c_str();
    return false;
  }

  return true;
}

void ClipboardDatabase::runMigrations() {
  MigrationManager manager(m_db, "clipboard");

  manager.runMigrations();
}

std::optional<RemovedSelections> ClipboardDatabase::evictOlderThan(std::chrono::seconds secs,
                                                                   bool preserveTagged) {
  return removeSelections(preserveTagged, secs);
}

std::optional<int64_t> ClipboardDatabase::oldestEvictableTimestamp(bool preserveTagged) {
  std::string query = "SELECT MIN(updated_at) FROM selection";

  if (preserveTagged) { query += std::format(" WHERE {}", UNTAGGED_SELECTION); }

  auto stmt = m_db.prepare(query);

  if (!stmt.step() || stmt.isNull(0)) return std::nullopt;

  return stmt.columnInt64(0);
}

bool ClipboardDatabase::insertOffer(const InsertClipboardOfferPayload &payload) {
  auto stmt = m_db.prepare(R"(
    INSERT INTO data_offer (id, selection_id, mime_type, text_preview, content_hash_md5, encryption_type, size, kind, url_host)
    VALUES (:id, :selection_id, :mime_type, :text_preview, :content_hash_md5, :encryption, :size, :kind, :url_host)
  )");
  stmt.bind(":id", payload.id);
  stmt.bind(":selection_id", payload.selectionId);
  stmt.bind(":mime_type", payload.mimeType);
  stmt.bind(":text_preview", payload.textPreview);
  stmt.bind(":content_hash_md5", payload.md5sum);
  stmt.bind(":encryption", static_cast<int>(payload.encryption));
  stmt.bind(":size", static_cast<int64_t>(payload.size));
  stmt.bind(":kind", static_cast<int>(payload.kind));
  stmt.bind(":url_host", payload.urlHost);

  if (!stmt.exec()) {
    qCritical() << "Failed to insert offer" << stmt.lastError().c_str();
    return false;
  }

  return true;
}

ClipboardDatabase::ClipboardDatabase(const std::filesystem::path &path,
                                     std::optional<db::EncryptionKey> key) {
  auto result = db::Database::open(path);

  if (!result) {
    qCritical() << "Failed to open clipboard database:" << result.error().c_str();
    return;
  }

  m_db = std::move(*result);

  if (key) {
    if (auto keyed = m_db.setKey(*key); !keyed) {
      qFatal("Failed to unlock clipboard database: %s", keyed.error().c_str());
    }
  }

  if (int rc = vicinaeFuzzyTrigramInit(m_db.handle(), nullptr, nullptr); rc != SQLITE_OK) {
    qCritical() << "Failed to register fuzzy_trigram tokenizer:" << sqlite3_errstr(rc);
  }

  for (const auto &pragma : CLIPBOARD_PRAGMAS) {
    if (!m_db.exec(pragma)) { qCritical() << "Failed to execute pragma" << pragma; }
  }
}

ClipboardDatabase::ClipboardDatabase(ClipboardDatabase &&other) noexcept : m_db(std::move(other.m_db)) {}
