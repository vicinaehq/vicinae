#pragma once
#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "db/database.hpp"
#include "search-index-types.hpp"

namespace search_index {

class SearchIndexDatabase {
public:
  explicit SearchIndexDatabase(std::filesystem::path dbPath);

  std::expected<void, std::string> open();
  std::expected<UpsertResult, std::string> upsert(const UpsertRequest &req);
  std::expected<std::uint32_t, std::string> removeItems(std::string_view source,
                                                        std::span<const std::string> ids);
  std::expected<std::uint32_t, std::string> clearSource(std::string_view source);
  std::expected<std::vector<IndexSourceInfo>, std::string> listSources() const;
  std::expected<std::vector<IndexedItem>, std::string> loadAll() const;
  std::expected<void, std::string> recordVisit(std::string_view source, std::string_view id,
                                               std::uint64_t nowEpoch);

private:
  std::filesystem::path m_dbPath;
  db::Database m_db;
  bool m_isOpen = false;
};

} // namespace search_index
