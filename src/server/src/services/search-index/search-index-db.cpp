#include <QDateTime>
#include <QLoggingCategory>
#include <algorithm>
#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#include <glaze/json.hpp>

#include "db/database.hpp"
#include "search-index-db.hpp"
#include "utils/migration-manager/migration-manager.hpp"

namespace search_index {
namespace {

std::optional<std::string> readOptional(const db::Statement &stmt, int column) {
  if (stmt.isNull(column)) return std::nullopt;
  return stmt.columnText(column);
}

std::int64_t nowEpoch() { return static_cast<std::int64_t>(QDateTime::currentSecsSinceEpoch()); }

constexpr std::size_t MAX_UPSERT_ITEMS = 50'000;
constexpr std::size_t MAX_FIELD_BYTES = 16'384;
constexpr std::size_t MAX_KEYWORDS_PER_ITEM = 128;

bool exceedsFieldLimit(const std::optional<std::string> &value) {
  return value && value->size() > MAX_FIELD_BYTES;
}

} // namespace

SearchIndexDatabase::SearchIndexDatabase(std::filesystem::path dbPath) : m_dbPath(std::move(dbPath)) {}

std::expected<void, std::string> SearchIndexDatabase::open() {
  if (m_isOpen) return {};

  if (m_dbPath.has_parent_path()) {
    std::error_code ec;
    std::filesystem::create_directories(m_dbPath.parent_path(), ec);
    if (ec) return std::unexpected(ec.message());
  }

  auto database = db::Database::open(m_dbPath);
  if (!database) return std::unexpected(database.error());

  m_db = std::move(*database);

  if (!m_db.exec("PRAGMA journal_mode = WAL; PRAGMA foreign_keys = ON;")) {
    return std::unexpected(m_db.lastError());
  }

  MigrationManager migrations(m_db, "search-index");
  migrations.runMigrations();

  m_isOpen = true;
  return {};
}

std::expected<UpsertResult, std::string> SearchIndexDatabase::upsert(const UpsertRequest &req) {
  if (!m_isOpen) return std::unexpected("search index database is not open");
  if (req.source.empty()) return std::unexpected("source must not be empty");
  if (req.source.size() > MAX_FIELD_BYTES) return std::unexpected("source exceeds maximum length");
  if (exceedsFieldLimit(req.sourceName)) return std::unexpected("sourceName exceeds maximum length");
  if (exceedsFieldLimit(req.sourceIcon)) return std::unexpected("sourceIcon exceeds maximum length");
  if (req.items.size() > MAX_UPSERT_ITEMS)
    return std::unexpected("upsert item count exceeds maximum limit (" + std::to_string(MAX_UPSERT_ITEMS) +
                           ")");

  for (const auto &item : req.items) {
    if (item.id.empty()) return std::unexpected("item id must not be empty");
    if (item.id.size() > MAX_FIELD_BYTES) return std::unexpected("item id exceeds maximum length");
    if (item.title.empty()) return std::unexpected(std::string("item title must not be empty: ") + item.id);
    if (item.title.size() > MAX_FIELD_BYTES)
      return std::unexpected(std::string("item title exceeds maximum length: ") + item.id);
    if (item.subtitle.size() > MAX_FIELD_BYTES)
      return std::unexpected(std::string("item subtitle exceeds maximum length: ") + item.id);
    if (item.keywords.size() > MAX_KEYWORDS_PER_ITEM)
      return std::unexpected(std::string("item keywords exceed maximum count: ") + item.id);
    for (const auto &keyword : item.keywords) {
      if (keyword.size() > MAX_FIELD_BYTES)
        return std::unexpected(std::string("item keyword exceeds maximum length: ") + item.id);
    }
    if (exceedsFieldLimit(item.icon))
      return std::unexpected(std::string("item icon exceeds maximum length: ") + item.id);
    if (item.action.target.empty())
      return std::unexpected(std::string("item action target must not be empty: ") + item.id);
    if (item.action.target.size() > MAX_FIELD_BYTES)
      return std::unexpected(std::string("item action target exceeds maximum length: ") + item.id);
    if (exceedsFieldLimit(item.action.title))
      return std::unexpected(std::string("item action title exceeds maximum length: ") + item.id);
    if (exceedsFieldLimit(item.action.app))
      return std::unexpected(std::string("item action app exceeds maximum length: ") + item.id);
    if (exceedsFieldLimit(item.action.fallbackText))
      return std::unexpected(std::string("item action fallbackText exceeds maximum length: ") + item.id);
  }

  const std::int64_t now = nowEpoch();
  std::int64_t sourceUpdatedAt = now;
  bool hasItemUpdatedAt = false;

  for (const auto &item : req.items) {
    if (item.updatedAt) {
      const auto candidate = static_cast<std::int64_t>(*item.updatedAt);
      if (!hasItemUpdatedAt || candidate > sourceUpdatedAt) sourceUpdatedAt = candidate;
      hasItemUpdatedAt = true;
    }
  }
  if (!hasItemUpdatedAt) sourceUpdatedAt = now;

  auto tx = m_db.transaction();

  std::optional<std::string> existingName;
  std::optional<std::string> existingIcon;
  std::uint64_t existingGen = 0;
  bool existing = false;

  {
    auto stmt = m_db.prepare("SELECT name, icon, sync_gen FROM index_source WHERE source = :source");
    if (!stmt) return std::unexpected(m_db.lastError());
    stmt.bind(":source", req.source);

    if (stmt.step()) {
      existing = true;
      existingName = readOptional(stmt, 0);
      existingIcon = readOptional(stmt, 1);
      existingGen = stmt.columnUInt64(2);
    }
  }

  const std::uint64_t nextGen = existing ? (req.replace ? existingGen + 1 : existingGen) : 1;
  const std::string name = req.sourceName.value_or(existingName.value_or(req.source));
  const std::optional<std::string> icon = req.sourceIcon.has_value() ? req.sourceIcon : existingIcon;

  {
    auto stmt = m_db.prepare(R"(
      INSERT INTO index_source (source, name, icon, sync_gen, updated_at)
      VALUES (:source, :name, :icon, :sync_gen, :updated_at)
      ON CONFLICT(source) DO UPDATE SET
        name = excluded.name,
        icon = excluded.icon,
        sync_gen = excluded.sync_gen,
        updated_at = excluded.updated_at
    )");
    if (!stmt) return std::unexpected(m_db.lastError());
    stmt.bind(":source", req.source);
    stmt.bind(":name", name);
    stmt.bind(":icon", icon);
    stmt.bind(":sync_gen", static_cast<std::int64_t>(nextGen));
    stmt.bind(":updated_at", sourceUpdatedAt);
    if (!stmt.exec()) return std::unexpected(m_db.lastError());
  }

  {
    auto stmt = m_db.prepare(R"(
      INSERT INTO index_item (
        source, id, title, subtitle, keywords_json, icon,
        action_type, action_target, action_title, action_app, action_fallback_text,
        action_concealed, visit_count, last_visited_at, sync_gen, updated_at
      ) VALUES (
        :source, :id, :title, :subtitle, :keywords_json, :icon,
        :action_type, :action_target, :action_title, :action_app, :action_fallback_text,
        :action_concealed, 0, 0, :sync_gen, :updated_at
      )
      ON CONFLICT(source, id) DO UPDATE SET
        title = excluded.title,
        subtitle = excluded.subtitle,
        keywords_json = excluded.keywords_json,
        icon = excluded.icon,
        action_type = excluded.action_type,
        action_target = excluded.action_target,
        action_title = excluded.action_title,
        action_app = excluded.action_app,
        action_fallback_text = excluded.action_fallback_text,
        action_concealed = excluded.action_concealed,
        sync_gen = excluded.sync_gen,
        updated_at = excluded.updated_at
    )");
    if (!stmt) return std::unexpected(m_db.lastError());

    for (const auto &item : req.items) {
      std::string keywordsJson;
      if (auto error = glz::write_json(item.keywords, keywordsJson)) {
        return std::unexpected(glz::format_error(error));
      }

      const std::int64_t itemUpdatedAt = item.updatedAt ? static_cast<std::int64_t>(*item.updatedAt) : now;

      stmt.bind(":source", req.source);
      stmt.bind(":id", item.id);
      stmt.bind(":title", item.title);
      stmt.bind(":subtitle", item.subtitle);
      stmt.bind(":keywords_json", keywordsJson);
      stmt.bind(":icon", item.icon);
      stmt.bind(":action_type", actionTypeToString(item.action.type));
      stmt.bind(":action_target", item.action.target);
      stmt.bind(":action_title", item.action.title);
      stmt.bind(":action_app", item.action.app);
      stmt.bind(":action_fallback_text", item.action.fallbackText);
      stmt.bind(":action_concealed", item.action.concealed ? 1 : 0);
      stmt.bind(":sync_gen", static_cast<std::int64_t>(nextGen));
      stmt.bind(":updated_at", itemUpdatedAt);

      if (!stmt.exec()) return std::unexpected(m_db.lastError());
    }
  }

  std::uint32_t removed = 0;

  if (req.replace) {
    auto stmt = m_db.prepare("DELETE FROM index_item WHERE source = :source AND sync_gen != :sync_gen");
    if (!stmt) return std::unexpected(m_db.lastError());
    stmt.bind(":source", req.source);
    stmt.bind(":sync_gen", static_cast<std::int64_t>(nextGen));
    if (!stmt.exec()) return std::unexpected(m_db.lastError());
    removed = static_cast<std::uint32_t>(std::max(0, m_db.changes()));
  }

  if (!tx.commit()) return std::unexpected(m_db.lastError());

  return UpsertResult{.upserted = static_cast<std::uint32_t>(req.items.size()), .removed = removed};
}

std::expected<std::uint32_t, std::string> SearchIndexDatabase::removeItems(std::string_view source,
                                                                           std::span<const std::string> ids) {
  if (!m_isOpen) return std::unexpected("search index database is not open");
  if (source.empty()) return std::unexpected("source must not be empty");
  if (ids.empty()) return std::uint32_t{0};

  auto tx = m_db.transaction();
  auto stmt = m_db.prepare("DELETE FROM index_item WHERE source = :source AND id = :id");
  if (!stmt) return std::unexpected(m_db.lastError());

  std::uint32_t deleted = 0;

  for (const auto &id : ids) {
    stmt.bind(":source", source);
    stmt.bind(":id", id);
    if (!stmt.exec()) return std::unexpected(m_db.lastError());
    deleted += static_cast<std::uint32_t>(std::max(0, m_db.changes()));
  }

  if (!tx.commit()) return std::unexpected(m_db.lastError());

  return deleted;
}

std::expected<std::uint32_t, std::string> SearchIndexDatabase::clearSource(std::string_view source) {
  if (!m_isOpen) return std::unexpected("search index database is not open");
  if (source.empty()) return std::unexpected("source must not be empty");

  auto tx = m_db.transaction();

  std::uint32_t count = 0;
  {
    auto stmt = m_db.prepare("SELECT COUNT(*) FROM index_item WHERE source = :source");
    if (!stmt) return std::unexpected(m_db.lastError());
    stmt.bind(":source", source);
    if (stmt.step()) count = static_cast<std::uint32_t>(std::max<std::int64_t>(0, stmt.columnInt64(0)));
  }

  {
    auto stmt = m_db.prepare("DELETE FROM index_source WHERE source = :source");
    if (!stmt) return std::unexpected(m_db.lastError());
    stmt.bind(":source", source);
    if (!stmt.exec()) return std::unexpected(m_db.lastError());
  }

  if (!tx.commit()) return std::unexpected(m_db.lastError());

  return count;
}

std::expected<std::vector<IndexSourceInfo>, std::string> SearchIndexDatabase::listSources() const {
  if (!m_isOpen) return std::unexpected("search index database is not open");

  auto stmt = m_db.prepare(R"(
    SELECT s.source, s.name, s.icon, COUNT(i.id), s.updated_at
    FROM index_source s
    LEFT JOIN index_item i ON i.source = s.source
    GROUP BY s.source, s.name, s.icon, s.updated_at
    ORDER BY s.name ASC, s.source ASC
  )");
  if (!stmt) return std::unexpected(m_db.lastError());

  std::vector<IndexSourceInfo> sources;

  while (stmt.step()) {
    IndexSourceInfo info;
    info.source = stmt.columnText(0);
    info.name = stmt.columnText(1);
    info.icon = readOptional(stmt, 2);
    info.itemCount = static_cast<std::uint32_t>(std::max<std::int64_t>(0, stmt.columnInt64(3)));
    info.updatedAt = stmt.columnUInt64(4);
    sources.emplace_back(std::move(info));
  }

  return sources;
}

std::expected<std::vector<IndexedItem>, std::string> SearchIndexDatabase::loadAll() const {
  if (!m_isOpen) return std::unexpected("search index database is not open");

  auto stmt = m_db.prepare(R"(
    SELECT
      i.source, s.name, s.icon, i.id, i.title, i.subtitle, i.keywords_json, i.icon,
      i.action_type, i.action_target, i.action_title, i.action_app, i.action_fallback_text,
      i.action_concealed, i.visit_count, i.last_visited_at, i.updated_at
    FROM index_item i
    JOIN index_source s ON s.source = i.source
    ORDER BY i.source ASC, i.id ASC
  )");
  if (!stmt) return std::unexpected(m_db.lastError());

  std::vector<IndexedItem> items;

  while (stmt.step()) {
    IndexedItem item;
    item.source = stmt.columnText(0);
    item.sourceName = stmt.columnText(1);
    item.sourceIcon = readOptional(stmt, 2);
    item.id = stmt.columnText(3);
    item.title = stmt.columnText(4);
    item.subtitle = stmt.columnText(5);

    const std::string keywordsJson = stmt.columnText(6);
    if (!keywordsJson.empty()) {
      if (auto error = glz::read_json(item.keywords, keywordsJson)) {
        qWarning() << "Skipping malformed keywords_json for search index item"
                   << QString::fromStdString(item.source) << QString::fromStdString(item.id)
                   << QString::fromStdString(glz::format_error(error, keywordsJson));
        item.keywords.clear();
      }
    }

    item.icon = readOptional(stmt, 7);
    item.action.type = actionTypeFromString(stmt.columnText(8)).value_or(ActionType::OpenUrl);
    item.action.target = stmt.columnText(9);
    item.action.title = readOptional(stmt, 10);
    item.action.app = readOptional(stmt, 11);
    item.action.fallbackText = readOptional(stmt, 12);
    item.action.concealed = stmt.columnInt(13) != 0;
    item.visitCount = static_cast<std::uint32_t>(std::max<std::int64_t>(0, stmt.columnInt64(14)));
    item.lastVisitedAt = stmt.columnUInt64(15);
    item.updatedAt = stmt.columnUInt64(16);

    items.emplace_back(std::move(item));
  }

  return items;
}

std::expected<void, std::string>
SearchIndexDatabase::recordVisit(std::string_view source, std::string_view id, std::uint64_t nowEpochValue) {
  if (!m_isOpen) return std::unexpected("search index database is not open");
  if (source.empty()) return std::unexpected("source must not be empty");
  if (id.empty()) return std::unexpected("id must not be empty");

  auto stmt = m_db.prepare(R"(
    UPDATE index_item
    SET visit_count = visit_count + 1, last_visited_at = :now
    WHERE source = :source AND id = :id
  )");
  if (!stmt) return std::unexpected(m_db.lastError());
  stmt.bind(":now", static_cast<std::int64_t>(nowEpochValue));
  stmt.bind(":source", source);
  stmt.bind(":id", id);
  if (!stmt.exec()) return std::unexpected(m_db.lastError());

  return {};
}

} // namespace search_index
