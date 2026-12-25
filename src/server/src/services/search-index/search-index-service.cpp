#include <QDateTime>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <optional>
#include <ranges>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "fuzzy/fuzzy-searchable.hpp"
#include "fuzzy/fzf.hpp"
#include "search-index-service.hpp"

namespace search_index {
namespace {

std::int64_t currentEpoch() { return QDateTime::currentSecsSinceEpoch(); }

double frecencyOf(const IndexedItem &item, std::int64_t now) {
  std::optional<std::uint64_t> lastVisitedAt;

  if (item.lastVisitedAt != 0) lastVisitedAt = item.lastVisitedAt;

  return fuzzy::frecency(item.visitCount, lastVisitedAt, now);
}

struct Candidate {
  std::size_t index = 0;
  double score = 0.0;
};

} // namespace

SearchIndexService::SearchIndexService(std::filesystem::path dbPath, QObject *parent)
    : QObject(parent), m_db(std::move(dbPath)) {}

std::expected<void, std::string> SearchIndexService::initialize() {
  if (auto result = m_db.open(); !result) return result;

  auto items = m_db.loadAll();
  if (!items) return std::unexpected(items.error());

  m_items = std::move(*items);
  rebuildIndex();

  return refreshSources();
}

bool SearchIndexService::isEmpty() const noexcept { return m_items.empty(); }

std::size_t SearchIndexService::itemCount() const noexcept { return m_items.size(); }

SearchIndexService::ItemKey SearchIndexService::makeKey(std::string_view source, std::string_view id) {
  return ItemKey{.source = std::string{source}, .id = std::string{id}};
}

void SearchIndexService::rebuildIndex() {
  m_itemIndex.clear();
  m_itemIndex.reserve(m_items.size());

  for (std::size_t i = 0; i < m_items.size(); ++i) {
    m_itemIndex.emplace(makeKey(m_items[i].source, m_items[i].id), i);
  }
}

bool SearchIndexService::removeItemAt(std::size_t index) {
  if (index >= m_items.size()) return false;

  const ItemKey removedKey = makeKey(m_items[index].source, m_items[index].id);
  const std::size_t lastIndex = m_items.size() - 1;

  m_itemIndex.erase(removedKey);

  if (index != lastIndex) {
    m_items[index] = std::move(m_items[lastIndex]);
    m_itemIndex[makeKey(m_items[index].source, m_items[index].id)] = index;
  }

  m_items.pop_back();
  return true;
}

bool SearchIndexService::removeByKey(const ItemKey &key) {
  auto it = m_itemIndex.find(key);
  if (it == m_itemIndex.end()) return false;
  return removeItemAt(it->second);
}

std::expected<void, std::string> SearchIndexService::refreshSources() {
  auto sources = m_db.listSources();
  if (!sources) return std::unexpected(sources.error());

  m_sources.clear();
  m_sources.reserve(sources->size());

  for (auto &source : *sources) {
    m_sources.emplace(source.source, std::move(source));
  }

  return {};
}

std::expected<UpsertResult, std::string> SearchIndexService::upsert(const UpsertRequest &req) {
  auto result = m_db.upsert(req);
  if (!result) return result;

  if (req.replace) {
    std::unordered_set<std::string> keepIds;
    keepIds.reserve(req.items.size());

    for (const auto &item : req.items) {
      keepIds.emplace(item.id);
    }

    std::vector<ItemKey> staleKeys;

    for (const auto &item : m_items) {
      if (item.source == req.source && !keepIds.contains(item.id)) {
        staleKeys.emplace_back(makeKey(item.source, item.id));
      }
    }

    for (const auto &key : staleKeys) {
      removeByKey(key);
    }
  }

  const std::int64_t now = currentEpoch();
  const auto existingSourceIt = m_sources.find(req.source);
  const std::string sourceName = req.sourceName.value_or(
      existingSourceIt != m_sources.end() ? existingSourceIt->second.name : req.source);
  const std::optional<std::string> sourceIcon =
      req.sourceIcon.has_value()
          ? req.sourceIcon
          : (existingSourceIt != m_sources.end() ? existingSourceIt->second.icon : std::nullopt);

  if (req.sourceName.has_value() || req.sourceIcon.has_value()) {
    for (auto &existing : m_items) {
      if (existing.source == req.source) {
        existing.sourceName = sourceName;
        existing.sourceIcon = sourceIcon;
      }
    }
  }

  m_items.reserve(m_items.size() + req.items.size());

  for (const auto &input : req.items) {
    const ItemKey key = makeKey(req.source, input.id);
    auto existingIt = m_itemIndex.find(key);

    IndexedItem item;
    item.source = req.source;
    item.sourceName = sourceName;
    item.sourceIcon = sourceIcon;
    item.id = input.id;
    item.title = input.title;
    item.subtitle = input.subtitle;
    item.keywords = input.keywords;
    item.icon = input.icon;
    item.action = input.action;
    item.updatedAt = input.updatedAt.value_or(static_cast<std::uint64_t>(now));

    if (existingIt != m_itemIndex.end()) {
      const IndexedItem &stored = m_items[existingIt->second];
      item.visitCount = stored.visitCount;
      item.lastVisitedAt = stored.lastVisitedAt;
      m_items[existingIt->second] = std::move(item);
    } else {
      m_itemIndex.emplace(key, m_items.size());
      m_items.emplace_back(std::move(item));
    }
  }

  if (auto refreshed = refreshSources(); !refreshed) {
    std::uint32_t count = 0;
    std::uint64_t maxUpdated = static_cast<std::uint64_t>(now);
    for (const auto &item : m_items) {
      if (item.source == req.source) {
        ++count;
        if (item.updatedAt > maxUpdated) maxUpdated = item.updatedAt;
      }
    }
    m_sources[req.source] = IndexSourceInfo{.source = req.source,
                                            .name = sourceName,
                                            .icon = sourceIcon,
                                            .itemCount = count,
                                            .updatedAt = maxUpdated};
  }

  emit itemsChanged();
  emit sourcesChanged();

  return result;
}

std::expected<std::uint32_t, std::string> SearchIndexService::removeItems(std::string_view source,
                                                                          std::span<const std::string> ids) {
  auto result = m_db.removeItems(source, ids);
  if (!result) return result;

  if (*result > 0) {
    for (const auto &id : ids) {
      removeByKey(makeKey(source, id));
    }

    if (auto refreshed = refreshSources(); !refreshed) {
      if (auto it = m_sources.find(std::string{source}); it != m_sources.end()) {
        std::uint32_t count = 0;
        for (const auto &item : m_items) {
          if (item.source == source) ++count;
        }
        it->second.itemCount = count;
      }
    }

    emit itemsChanged();
    emit sourcesChanged();
  }

  return result;
}

std::expected<std::uint32_t, std::string> SearchIndexService::clearSource(std::string_view source) {
  const bool existed = m_sources.contains(std::string{source});

  auto result = m_db.clearSource(source);
  if (!result) return result;

  if (existed) {
    std::vector<ItemKey> keys;

    for (const auto &item : m_items) {
      if (item.source == source) keys.emplace_back(makeKey(item.source, item.id));
    }

    for (const auto &key : keys) {
      removeByKey(key);
    }

    m_sources.erase(std::string{source});

    emit itemsChanged();
    emit sourcesChanged();
  }

  return result;
}

std::expected<std::uint32_t, std::string>
SearchIndexService::clearSourcesWithPrefix(std::string_view prefix) {
  std::vector<std::string> matching;
  for (const auto &[sourceId, info] : m_sources) {
    (void)info;
    if (sourceId.starts_with(prefix)) matching.emplace_back(sourceId);
  }

  std::uint32_t totalDeleted = 0;
  for (const auto &sourceId : matching) {
    auto res = clearSource(sourceId);
    if (!res) return std::unexpected(res.error());
    totalDeleted += *res;
  }

  return totalDeleted;
}

std::vector<IndexSourceInfo> SearchIndexService::listSources() const {
  std::vector<IndexSourceInfo> sources;
  sources.reserve(m_sources.size());

  for (const auto &[id, source] : m_sources) {
    (void)id;
    sources.emplace_back(source);
  }

  std::ranges::sort(sources, [](const IndexSourceInfo &a, const IndexSourceInfo &b) {
    if (a.name != b.name) return a.name < b.name;
    return a.source < b.source;
  });

  return sources;
}

void SearchIndexService::recordVisit(std::string_view source, std::string_view id) {
  const std::uint64_t now = static_cast<std::uint64_t>(currentEpoch());

  if (auto result = m_db.recordVisit(source, id, now); !result) return;

  auto it = m_itemIndex.find(makeKey(source, id));
  if (it == m_itemIndex.end()) return;

  IndexedItem &item = m_items[it->second];
  ++item.visitCount;
  item.lastVisitedAt = now;
}

std::vector<ScoredIndexItem> SearchIndexService::search(std::string_view query,
                                                        const QueryOptions &opts) const {
  std::vector<ScoredIndexItem> results;
  if (opts.limit == 0) return results;

  const std::int64_t now = currentEpoch();
  const fuzzy::Query fuzzyQuery{query};
  const bool emptyQuery = fuzzyQuery.empty();

  std::vector<Candidate> candidates;
  candidates.reserve(m_items.size());

  for (std::size_t i = 0; i < m_items.size(); ++i) {
    const IndexedItem &item = m_items[i];

    if (opts.source && item.source != *opts.source) continue;

    double score = 0.0;

    if (emptyQuery) {
      score = 100.0 - fuzzy::FRECENCY_WEIGHT + fuzzy::FRECENCY_WEIGHT * frecencyOf(item, now);
    } else {
      using WS = fzf::WeightedString;
      std::initializer_list<WS> fields = {{item.title, 1.0f}, {item.subtitle, 0.5f}, {item.sourceName, 0.4f}};
      auto keywords =
          item.keywords | std::views::transform([](const std::string &kw) { return WS{kw, 0.6f}; });
      const auto match = fzf::threadLocalMatcher().score_query(fields, keywords, fuzzyQuery);

      if (match.quality < fuzzy::MIN_QUALITY) continue;

      score = match.score + fuzzy::FRECENCY_WEIGHT * frecencyOf(item, now);
    }

    candidates.emplace_back(Candidate{.index = i, .score = score});
  }

  auto comesBefore = [this](const Candidate &a, const Candidate &b) {
    const IndexedItem &left = m_items[a.index];
    const IndexedItem &right = m_items[b.index];

    if (a.score != b.score) return a.score > b.score;
    if (left.updatedAt != right.updatedAt) return left.updatedAt > right.updatedAt;
    if (left.title != right.title) return left.title < right.title;
    if (left.source != right.source) return left.source < right.source;
    return left.id < right.id;
  };

  if (candidates.size() > opts.limit) {
    std::partial_sort(candidates.begin(), candidates.begin() + static_cast<std::ptrdiff_t>(opts.limit),
                      candidates.end(), comesBefore);
    candidates.resize(opts.limit);
  } else {
    std::ranges::sort(candidates, comesBefore);
  }

  results.reserve(candidates.size());

  for (const auto &candidate : candidates) {
    results.emplace_back(ScoredIndexItem{.item = m_items[candidate.index], .score = candidate.score});
  }

  return results;
}

} // namespace search_index
