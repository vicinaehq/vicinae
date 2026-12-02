#include "clipboard-db.hpp"
#include "utils/migration-manager/migration-manager.hpp"
#include "vicinae.hpp"
#include <chrono>
#include <filesystem>
#include <format>
#include <qlogging.h>
#include <sstream>
#include <string_view>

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

std::optional<ClipboardSelectionRecord> ClipboardDatabase::findSelection(const QString &id) {
  auto stmt = m_db.prepare(R"(
    SELECT s.source, o.id, o.mime_type, o.encryption_type, s.kind
    FROM selection s
    LEFT JOIN data_offer o ON o.selection_id = s.id
    WHERE s.id = :id
  )");
  stmt.bind(":id", id);

  std::optional<ClipboardSelectionRecord> selection;

  while (stmt.step()) {
    if (!selection) {
      selection.emplace();
      if (!stmt.isNull(0)) { selection->source = stmt.columnQString(0); }
      selection->kind = static_cast<ClipboardOfferKind>(stmt.columnInt(4));
    }
    if (stmt.isNull(1)) continue;

    ClipboardSelectionOfferRecord record;
    record.id = stmt.columnQString(1);
    record.mimeType = stmt.columnQString(2);
    record.encryption = static_cast<ClipboardEncryptionType>(stmt.columnInt(3));
    selection->offers.emplace_back(record);
  }

  return selection;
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
        s.link_title,
        s.link_description,
        s.link_image
      FROM (
        SELECT id, pinned_at, updated_at, kind, preferred_mime_type, keywords, keywords_generated,
               link_title, link_description, link_image,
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
        selection.link_title,
        selection.link_description,
        selection.link_image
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
                              .pinnedAt = stmt.columnUInt64(3),
                              .keywords = stmt.columnQString(11),
                              .keywordsGenerated = stmt.columnInt(12) != 0,
                              .md5sum = stmt.columnQString(4),
                              .updatedAt = stmt.columnUInt64(5),
                              .size = stmt.columnUInt64(6),
                              .kind = static_cast<ClipboardOfferKind>(stmt.columnInt(7)),
                              .encryption = static_cast<ClipboardEncryptionType>(stmt.columnInt(9))};

    if (!stmt.isNull(8)) { dto.urlHost = stmt.columnQString(8); }
    if (!stmt.isNull(13)) { dto.linkTitle = stmt.columnQString(13); }
    if (!stmt.isNull(14)) { dto.linkDescription = stmt.columnQString(14); }
    if (!stmt.isNull(15)) { dto.linkImage = stmt.columnQString(15); }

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
  return transaction([&](auto *) {
    auto stmt =
        m_db.prepare("UPDATE selection SET keywords = :keywords, keywords_generated = 0 WHERE id = :id");
    stmt.bind(":id", id);
    stmt.bind(":keywords", keywords);

    if (!stmt.exec()) {
      qWarning() << "Failed to set keywords for id" << id << stmt.lastError().c_str();
      return false;
    }

    return true;
  });
}

bool ClipboardDatabase::applyGeneratedMetadata(const QString &id, const QString &title,
                                               const QString &keywords) {
  return transaction([&](auto *) {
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

    return true;
  });
}

bool ClipboardDatabase::setLinkMetadata(const QString &id, const LinkMetadata::Metadata &metadata) {
  return transaction([&](auto *) {
    auto stmt = m_db.prepare(R"(
      UPDATE selection SET link_title = :title, link_description = :description, link_image = :image
      WHERE id = :id
    )");
    stmt.bind(":id", id);
    stmt.bind(":title", metadata.title);
    stmt.bind(":description", metadata.description);

    if (metadata.image) {
      stmt.bind(":image", metadata.image->toString(QUrl::FullyEncoded));
    } else {
      stmt.bindNull(":image");
    }

    if (!stmt.exec()) {
      qWarning() << "Failed to set link metadata for id" << id << stmt.lastError().c_str();
      return false;
    }

    if (m_db.changes() == 0) return false;

    for (const auto &text : {metadata.title, metadata.description}) {
      if (text && !indexSelectionContent(id, *text)) return false;
    }

    return true;
  });
}

std::optional<RemovedSelections> ClipboardDatabase::removeAll(bool preserveTagged) {
  auto tx = m_db.transaction();

  if (!preserveTagged) {
    const bool ok = m_db.exec("DELETE FROM selection_fts") && m_db.exec("DELETE FROM data_offer") &&
                    m_db.exec("DELETE FROM selection");

    if (!ok) return std::nullopt;

    tx.commit();

    return RemovedSelections{};
  }

  RemovedSelections removed;

  auto stmt = m_db.prepare(std::format(R"(
    SELECT o.selection_id, o.id
    FROM data_offer o
    JOIN selection s ON s.id = o.selection_id
    WHERE {}
    ORDER BY o.selection_id
  )",
                                       UNTAGGED_SELECTION));

  while (stmt.step()) {
    removed.add(stmt.columnQString(0), stmt.columnQString(1));
  }

  if (!m_db.exec(std::format("DELETE FROM selection WHERE {}", UNTAGGED_SELECTION))) return std::nullopt;

  tx.commit();

  return removed;
}

std::vector<QString> ClipboardDatabase::removeSelection(const QString &selectionId) {
  auto tx = m_db.transaction();

  auto offerStmt = m_db.prepare(R"(
    DELETE FROM
      data_offer
    WHERE
      selection_id = :selection_id
    RETURNING id
  )");
  offerStmt.bind(":selection_id", selectionId);

  std::vector<QString> deletedOffers;

  while (offerStmt.step()) {
    deletedOffers.emplace_back(offerStmt.columnQString(0));
  }

  auto selStmt = m_db.prepare("DELETE FROM selection WHERE id = :selection_id");
  selStmt.bind(":selection_id", selectionId);

  if (!selStmt.exec()) {
    qDebug() << "failed to execute selection deletion" << selStmt.lastError().c_str();
    tx.rollback();
    return {};
  }

  tx.commit();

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
  offerStmt.bind(":selection_id", selectionId);

  std::vector<QString> deletedOffers;

  while (offerStmt.step()) {
    deletedOffers.emplace_back(offerStmt.columnQString(0));
  }

  auto ftsStmt = m_db.prepare(R"(
    DELETE FROM selection_fts
    WHERE selection_id = :selection_id
    AND content != (SELECT keywords FROM selection WHERE id = :selection_id)
  )");
  ftsStmt.bind(":selection_id", selectionId);

  if (!ftsStmt.exec()) {
    qWarning() << "Failed to clear indexed content for selection" << selectionId
               << ftsStmt.lastError().c_str();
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

bool ClipboardDatabase::setPinned(const QString &id, bool pinned) {
  if (pinned) {
    auto stmt = m_db.prepare("UPDATE selection SET pinned_at = :epoch WHERE id = :id");
    stmt.bind(":id", id);
    stmt.bind(":epoch", static_cast<int64_t>(QDateTime::currentSecsSinceEpoch()));
    return stmt.exec();
  }

  auto stmt = m_db.prepare("UPDATE selection SET pinned_at = NULL WHERE id = :id");
  stmt.bind(":id", id);
  return stmt.exec();
}

bool ClipboardDatabase::insertSelection(const InsertSelectionPayload &payload) {
  auto stmt = m_db.prepare(R"(
    INSERT INTO selection (id, kind, offer_count, hash_md5, preferred_mime_type, source, created_at, updated_at)
    VALUES (:id, :kind, :offer_count, :hash_md5, :preferred_mime_type, :source, :epoch, :epoch)
    RETURNING id, created_at;
  )");
  stmt.bind(":id", payload.id);
  stmt.bind(":kind", static_cast<int>(payload.kind));
  stmt.bind(":offer_count", payload.offerCount);
  stmt.bind(":hash_md5", payload.hash);
  stmt.bind(":preferred_mime_type", payload.preferredMimeType);
  stmt.bind(":epoch", static_cast<int64_t>(QDateTime::currentSecsSinceEpoch()));
  stmt.bind(":source", payload.source);

  if (!stmt.exec()) {
    qCritical() << "Failed to insert selection" << stmt.lastError().c_str();
    return false;
  }

  return true;
}

bool ClipboardDatabase::transaction(const TxHandle &handle) {
  auto tx = m_db.transaction();

  if (handle(this)) { return tx.commit(); }

  tx.rollback();
  return false;
}

bool ClipboardDatabase::tryBubbleUpSelection(const QString &idLike) {
  auto stmt = m_db.prepare("UPDATE selection SET updated_at = :updated_at WHERE hash_md5 = :id OR id = :id");
  stmt.bind(":id", idLike);
  stmt.bind(":updated_at", static_cast<int64_t>(QDateTime::currentSecsSinceEpoch()));

  if (!stmt.exec()) { qCritical() << "Failed to execute clipboard update"; }

  return m_db.changes() > 0;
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

RemovedSelections ClipboardDatabase::evictOlderThan(std::chrono::seconds secs, bool preserveTagged) {
  RemovedSelections evicted{};

  evicted.offers.reserve(0xF);

  auto tx = m_db.transaction();

  {
    std::ostringstream oss{};
    oss << R"(
  	SELECT o.selection_id, o.id
	FROM data_offer o
	JOIN selection s ON s.id = o.selection_id
	WHERE unixepoch() - s.updated_at > :threshold
  )";

    if (preserveTagged) { oss << " AND " << UNTAGGED_SELECTION; }

    oss << " ORDER BY o.selection_id";

    auto stmt = m_db.prepare(oss.str());

    stmt.bind(":threshold", secs.count());

    while (stmt.step()) {
      evicted.add(stmt.columnQString(0), stmt.columnQString(1));
    }
  }

  if (evicted.offers.empty()) return evicted;

  {
    std::ostringstream oss{};

    oss << "DELETE FROM selection WHERE unixepoch() - updated_at > :threshold";

    if (preserveTagged) { oss << " AND " << UNTAGGED_SELECTION; }

    auto stmt = m_db.prepare(oss.str());

    stmt.bind(":threshold", secs.count());

    if (!stmt.exec()) {
      qCritical() << "Failed to evict older selections" << stmt.lastError().c_str();
      return {};
    }
  }

  tx.commit();

  return evicted;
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

ClipboardDatabase::ClipboardDatabase(std::optional<db::EncryptionKey> key) {
  auto result = db::Database::open(Omnicast::dataDir() / "clipboard.db");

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
