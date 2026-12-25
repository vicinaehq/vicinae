#pragma once
#include <QObject>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "search-index-db.hpp"
#include "search-index-types.hpp"

namespace search_index {

class SearchIndexService : public QObject {
  Q_OBJECT

signals:
  void itemsChanged();
  void sourcesChanged();

public:
  explicit SearchIndexService(std::filesystem::path dbPath, QObject *parent = nullptr);

  std::expected<void, std::string> initialize();
  bool isEmpty() const noexcept;
  std::size_t itemCount() const noexcept;

  std::expected<UpsertResult, std::string> upsert(const UpsertRequest &req);
  std::expected<std::uint32_t, std::string> removeItems(std::string_view source,
                                                        std::span<const std::string> ids);
  std::expected<std::uint32_t, std::string> clearSource(std::string_view source);
  std::expected<std::uint32_t, std::string> clearSourcesWithPrefix(std::string_view prefix);
  std::vector<IndexSourceInfo> listSources() const;
  void recordVisit(std::string_view source, std::string_view id);
  std::vector<ScoredIndexItem> search(std::string_view query, const QueryOptions &opts = {}) const;

private:
  struct ItemKey {
    std::string source;
    std::string id;
    bool operator==(const ItemKey &) const = default;
  };

  struct ItemKeyHash {
    std::size_t operator()(const ItemKey &key) const noexcept {
      const std::size_t h1 = std::hash<std::string>{}(key.source);
      const std::size_t h2 = std::hash<std::string>{}(key.id);
      return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
  };

  static ItemKey makeKey(std::string_view source, std::string_view id);
  void rebuildIndex();
  bool removeByKey(const ItemKey &key);
  bool removeItemAt(std::size_t index);
  std::expected<void, std::string> refreshSources();

  SearchIndexDatabase m_db;
  std::vector<IndexedItem> m_items;
  std::unordered_map<ItemKey, std::size_t, ItemKeyHash> m_itemIndex;
  std::unordered_map<std::string, IndexSourceInfo> m_sources;
};

} // namespace search_index
