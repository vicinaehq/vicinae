#include <catch2/catch_test_macros.hpp>
#include <QCoreApplication>
#include <QTemporaryDir>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "db/database.hpp"
#include "services/search-index/search-index-db.hpp"
#include "services/search-index/search-index-service.hpp"
#include "services/search-index/search-index-types.hpp"

namespace {

using namespace search_index;

struct Env {
  int argc = 0;
  QCoreApplication app{argc, nullptr};
  QTemporaryDir dir;

  std::filesystem::path dbPath() const { return dir.filePath("search-index.db").toStdString(); }
};

std::unique_ptr<SearchIndexService> makeService(const std::filesystem::path &path) {
  auto service = std::make_unique<SearchIndexService>(path);
  REQUIRE(service->initialize());
  return service;
}

IndexItemInput makeItem(std::string id, std::string title, std::string subtitle = "",
                        std::vector<std::string> keywords = {},
                        std::optional<std::uint64_t> updatedAt = std::nullopt) {
  IndexItemInput item;
  item.id = std::move(id);
  item.title = std::move(title);
  item.subtitle = std::move(subtitle);
  item.keywords = std::move(keywords);
  item.action = IndexAction{.type = ActionType::OpenUrl,
                            .target = "https://example.com/" + item.id,
                            .title = std::nullopt,
                            .app = std::nullopt,
                            .fallbackText = std::nullopt,
                            .concealed = false};
  item.updatedAt = updatedAt;
  return item;
}

UpsertRequest makeRequest(std::string source, std::vector<IndexItemInput> items, bool replace = false,
                          std::optional<std::string> sourceName = std::nullopt,
                          std::optional<std::string> sourceIcon = std::nullopt) {
  UpsertRequest req;
  req.source = std::move(source);
  req.sourceName = std::move(sourceName);
  req.sourceIcon = std::move(sourceIcon);
  req.items = std::move(items);
  req.replace = replace;
  return req;
}

std::vector<std::string> resultIds(const std::vector<ScoredIndexItem> &results) {
  std::vector<std::string> ids;
  ids.reserve(results.size());
  for (const auto &result : results) {
    ids.emplace_back(result.item.id);
  }
  return ids;
}

std::optional<ScoredIndexItem> findById(const std::vector<ScoredIndexItem> &results, const std::string &id) {
  for (const auto &result : results) {
    if (result.item.id == id) return result;
  }
  return std::nullopt;
}

} // namespace

TEST_CASE("search index action type strings round-trip and accept aliases") {
  REQUIRE(actionTypeToString(ActionType::OpenUrl) == "open-url");
  REQUIRE(actionTypeToString(ActionType::OpenPath) == "open-path");
  REQUIRE(actionTypeToString(ActionType::CopyText) == "copy-text");
  REQUIRE(actionTypeToString(ActionType::PasteText) == "paste-text");
  REQUIRE(actionTypeToString(ActionType::RevealPath) == "reveal-path");
  REQUIRE(actionTypeToString(ActionType::LaunchCommand) == "launch-command");
  REQUIRE(actionTypeToString(ActionType::Deeplink) == "deeplink");

  for (auto type : {ActionType::OpenUrl, ActionType::OpenPath, ActionType::CopyText, ActionType::PasteText,
                    ActionType::RevealPath, ActionType::LaunchCommand, ActionType::Deeplink}) {
    REQUIRE(actionTypeFromString(actionTypeToString(type)) == type);
  }

  REQUIRE(actionTypeFromString("OpenUrl") == ActionType::OpenUrl);
  REQUIRE(actionTypeFromString("OpenPath") == ActionType::OpenPath);
  REQUIRE(actionTypeFromString("CopyText") == ActionType::CopyText);
  REQUIRE(actionTypeFromString("PasteText") == ActionType::PasteText);
  REQUIRE(actionTypeFromString("RevealPath") == ActionType::RevealPath);
  REQUIRE(actionTypeFromString("LaunchCommand") == ActionType::LaunchCommand);
  REQUIRE(actionTypeFromString("Deeplink") == ActionType::Deeplink);

  REQUIRE(actionTypeFromString("url") == ActionType::OpenUrl);
  REQUIRE(actionTypeFromString("path") == ActionType::OpenPath);
  REQUIRE(actionTypeFromString("copy") == ActionType::CopyText);
  REQUIRE(actionTypeFromString("paste") == ActionType::PasteText);
  REQUIRE(actionTypeFromString("reveal") == ActionType::RevealPath);

  REQUIRE(actionTypeFromString("OPEN-URL") == ActionType::OpenUrl);
  REQUIRE(actionTypeFromString("Copy") == ActionType::CopyText);
  REQUIRE(actionTypeFromString("oPeN_pAtH") == ActionType::OpenPath);

  REQUIRE_FALSE(actionTypeFromString("").has_value());
  REQUIRE_FALSE(actionTypeFromString("unknown").has_value());
  REQUIRE_FALSE(actionTypeFromString("open").has_value());
}

TEST_CASE("search index database opens and applies migrations idempotently") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();

  {
    SearchIndexDatabase db{path};
    REQUIRE(db.open());
    REQUIRE(db.open());
    auto sources = db.listSources();
    REQUIRE(sources);
    REQUIRE(sources->empty());
    auto items = db.loadAll();
    REQUIRE(items);
    REQUIRE(items->empty());
  }

  {
    SearchIndexDatabase db{path};
    REQUIRE(db.open());
    auto sources = db.listSources();
    REQUIRE(sources);
    REQUIRE(sources->empty());
  }

  {
    auto service = makeService(path);
    REQUIRE(service->isEmpty());
    REQUIRE(service->itemCount() == 0);
    REQUIRE(service->initialize());
    REQUIRE(service->isEmpty());
  }
}

TEST_CASE("search index upsert creates, updates and persists across reopen") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();

  {
    auto service = makeService(path);

    auto first = makeItem("one", "First Item", "first subtitle", {"alpha", "beta"}, 1000);
    first.icon = "one.svg";
    first.action = IndexAction{.type = ActionType::CopyText,
                               .target = "copied text",
                               .title = "Copy it",
                               .app = std::nullopt,
                               .fallbackText = "fallback",
                               .concealed = true};
    auto second = makeItem("two", "Second Item", "second subtitle", {}, 2000);

    auto result = service->upsert(makeRequest("notes", {first, second}, false, "Notes", "notes.svg"));
    REQUIRE(result);
    REQUIRE(result->upserted == 2);
    REQUIRE(result->removed == 0);
    REQUIRE(service->itemCount() == 2);
    REQUIRE_FALSE(service->isEmpty());

    auto sources = service->listSources();
    REQUIRE(sources.size() == 1);
    REQUIRE(sources[0].source == "notes");
    REQUIRE(sources[0].name == "Notes");
    REQUIRE(sources[0].icon == std::optional<std::string>("notes.svg"));
    REQUIRE(sources[0].itemCount == 2);

    auto updated = makeItem("one", "First Item Renamed", "new subtitle", {"gamma"}, 3000);
    updated.action.target = "https://example.com/renamed";
    auto updateResult = service->upsert(makeRequest("notes", {updated}));
    REQUIRE(updateResult);
    REQUIRE(updateResult->upserted == 1);
    REQUIRE(service->itemCount() == 2);
  }

  {
    auto service = makeService(path);
    REQUIRE(service->itemCount() == 2);

    auto results = service->search("renamed");
    REQUIRE(results.size() == 1);
    const auto &item = results[0].item;
    REQUIRE(item.source == "notes");
    REQUIRE(item.sourceName == "Notes");
    REQUIRE(item.sourceIcon == std::optional<std::string>("notes.svg"));
    REQUIRE(item.id == "one");
    REQUIRE(item.title == "First Item Renamed");
    REQUIRE(item.subtitle == "new subtitle");
    REQUIRE(item.keywords == std::vector<std::string>{"gamma"});
    REQUIRE(item.action.type == ActionType::OpenUrl);
    REQUIRE(item.action.target == "https://example.com/renamed");
    REQUIRE(item.updatedAt == 3000);
    REQUIRE(item.visitCount == 0);
    REQUIRE(item.lastVisitedAt == 0);

    auto sources = service->listSources();
    REQUIRE(sources.size() == 1);
    REQUIRE(sources[0].itemCount == 2);
  }
}

TEST_CASE("search index replace preserves visits and leaves other sources untouched") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();

  std::uint32_t visitsBefore = 0;
  std::uint64_t lastVisitedBefore = 0;

  {
    auto service = makeService(path);

    REQUIRE(service->upsert(
        makeRequest("a",
                    {makeItem("a1", "Alpha One", "", {}, 1000), makeItem("a2", "Alpha Two", "", {}, 1000),
                     makeItem("a3", "Alpha Three", "", {}, 1000)},
                    false, "Source A")));
    REQUIRE(
        service->upsert(makeRequest("b", {makeItem("b1", "Alpha Bee", "", {}, 1000)}, false, "Source B")));

    service->recordVisit("a", "a1");
    service->recordVisit("a", "a1");
    service->recordVisit("a", "a1");
    service->recordVisit("a", "a2");

    auto before = service->search("", QueryOptions{.source = std::string("a"), .limit = 25});
    auto a1 = findById(before, "a1");
    REQUIRE(a1.has_value());
    visitsBefore = a1->item.visitCount;
    lastVisitedBefore = a1->item.lastVisitedAt;
    REQUIRE(visitsBefore == 3);
    REQUIRE(lastVisitedBefore != 0);

    auto result = service->upsert(makeRequest(
        "a", {makeItem("a1", "Alpha One Updated", "", {}, 4000), makeItem("a4", "Alpha Four", "", {}, 4000)},
        true, "Source A"));
    REQUIRE(result);
    REQUIRE(result->upserted == 2);
    REQUIRE(result->removed == 2);
    REQUIRE(service->itemCount() == 3);

    auto after = service->search("", QueryOptions{.source = std::string("a"), .limit = 25});
    REQUIRE(resultIds(after).size() == 2);
    REQUIRE_FALSE(findById(after, "a2").has_value());
    REQUIRE_FALSE(findById(after, "a3").has_value());

    auto kept = findById(after, "a1");
    REQUIRE(kept.has_value());
    REQUIRE(kept->item.title == "Alpha One Updated");
    REQUIRE(kept->item.visitCount == visitsBefore);
    REQUIRE(kept->item.lastVisitedAt == lastVisitedBefore);

    auto other = service->search("bee");
    REQUIRE(other.size() == 1);
    REQUIRE(other[0].item.source == "b");
    REQUIRE(other[0].item.id == "b1");
  }

  {
    auto service = makeService(path);
    REQUIRE(service->itemCount() == 3);

    auto results = service->search("alpha one updated");
    REQUIRE(results.size() == 1);
    REQUIRE(results[0].item.visitCount == visitsBefore);
    REQUIRE(results[0].item.lastVisitedAt == lastVisitedBefore);
    REQUIRE_FALSE(findById(service->search("alpha two"), "a2").has_value());
    REQUIRE(service->search("", QueryOptions{.source = std::string("b"), .limit = 25}).size() == 1);
  }
}

TEST_CASE("search index removeItems and clearSource update sources") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();

  {
    auto service = makeService(path);
    REQUIRE(service->upsert(makeRequest(
        "zeta", {makeItem("z1", "Zeta One"), makeItem("z2", "Zeta Two"), makeItem("z3", "Zeta Three")}, false,
        "Zeta")));
    REQUIRE(service->upsert(makeRequest(
        "alpha-src", {makeItem("a1", "Alpha One"), makeItem("a2", "Alpha Two")}, false, "Alpha Name")));

    auto sources = service->listSources();
    REQUIRE(sources.size() == 2);
    REQUIRE(sources[0].name == "Alpha Name");
    REQUIRE(sources[0].itemCount == 2);
    REQUIRE(sources[1].name == "Zeta");
    REQUIRE(sources[1].itemCount == 3);

    const std::vector<std::string> toRemove = {"z2", "missing"};
    auto removed = service->removeItems("zeta", toRemove);
    REQUIRE(removed);
    REQUIRE(*removed == 1);
    REQUIRE(service->itemCount() == 4);

    auto emptyRemoved = service->removeItems("zeta", {});
    REQUIRE(emptyRemoved);
    REQUIRE(*emptyRemoved == 0);
    REQUIRE(service->itemCount() == 4);

    auto sourcesAfterRemove = service->listSources();
    REQUIRE(sourcesAfterRemove.size() == 2);
    REQUIRE(sourcesAfterRemove[1].itemCount == 2);

    auto cleared = service->clearSource("alpha-src");
    REQUIRE(cleared);
    REQUIRE(*cleared == 2);
    REQUIRE(service->itemCount() == 2);

    auto clearedMissing = service->clearSource("alpha-src");
    REQUIRE(clearedMissing);
    REQUIRE(*clearedMissing == 0);

    sources = service->listSources();
    REQUIRE(sources.size() == 1);
    REQUIRE(sources[0].source == "zeta");
    REQUIRE(sources[0].itemCount == 2);
    REQUIRE(service->search("alpha").empty());

    auto clearedZeta = service->clearSource("zeta");
    REQUIRE(clearedZeta);
    REQUIRE(*clearedZeta == 2);
    REQUIRE(service->isEmpty());
    REQUIRE(service->listSources().empty());
  }

  {
    auto service = makeService(path);
    REQUIRE(service->isEmpty());
    REQUIRE(service->listSources().empty());
  }
}

TEST_CASE("search index upsert validates input") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();
  auto service = makeService(path);

  {
    auto req = makeRequest("", {makeItem("x", "Valid")});
    REQUIRE_FALSE(service->upsert(req).has_value());
  }
  {
    auto item = makeItem("", "Valid Title");
    REQUIRE_FALSE(service->upsert(makeRequest("src", {item})).has_value());
  }
  {
    auto item = makeItem("x", "");
    REQUIRE_FALSE(service->upsert(makeRequest("src", {item})).has_value());
  }
  {
    auto item = makeItem("x", "Valid Title");
    item.action.target.clear();
    REQUIRE_FALSE(service->upsert(makeRequest("src", {item})).has_value());
  }
  {
    auto valid = makeItem("good", "Good Item");
    auto invalid = makeItem("bad", "");
    REQUIRE_FALSE(service->upsert(makeRequest("src", {valid, invalid})).has_value());
  }

  REQUIRE(service->isEmpty());
  REQUIRE(service->listSources().empty());
}

TEST_CASE("search index fuzzy search ranks fields, filters by source and caps limit") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();
  auto service = makeService(path);

  REQUIRE(service->upsert(
      makeRequest("mail", {makeItem("title", "Alpha", "unrelated words", {}, 1000)}, false, "Mail")));
  REQUIRE(service->upsert(makeRequest("docs",
                                      {makeItem("subtitle", "Beta", "Alpha guide", {}, 1000),
                                       makeItem("keyword", "Gamma", "unrelated words", {"alpha"}, 1000)},
                                      false, "Docs")));
  REQUIRE(service->upsert(makeRequest(
      "other", {makeItem("source-name", "Delta", "unrelated words", {}, 1000)}, false, "Alpha Source")));

  auto results = service->search("alpha", QueryOptions{.source = std::nullopt, .limit = 25});
  REQUIRE(results.size() == 4);

  for (std::size_t i = 1; i < results.size(); ++i) {
    REQUIRE(results[i - 1].score >= results[i].score);
  }

  REQUIRE(results[0].item.id == "title");
  REQUIRE(results[results.size() - 1].item.id == "source-name");
  REQUIRE(resultIds(results) == std::vector<std::string>{"title", "keyword", "subtitle", "source-name"});

  auto filtered = service->search("alpha", QueryOptions{.source = std::string("docs"), .limit = 25});
  REQUIRE(resultIds(filtered) == std::vector<std::string>{"keyword", "subtitle"});

  auto limited = service->search("alpha", QueryOptions{.source = std::nullopt, .limit = 2});
  REQUIRE(resultIds(limited) == std::vector<std::string>{"title", "keyword"});

  auto none = service->search("alpha", QueryOptions{.source = std::nullopt, .limit = 0});
  REQUIRE(none.empty());

  auto noMatch = service->search("qqqqzzzz");
  REQUIRE(noMatch.empty());
}

TEST_CASE("search index empty query and frecency break ties by visits") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();
  auto service = makeService(path);

  REQUIRE(service->upsert(makeRequest("src", {makeItem("one", "Alpha One", "", {}, 1000),
                                              makeItem("two", "Alpha Two", "", {}, 1000),
                                              makeItem("three", "Gamma Three", "", {}, 3000)})));

  auto emptyBefore = service->search("");
  REQUIRE(emptyBefore.size() == 3);
  REQUIRE(emptyBefore[0].item.id == "three");
  REQUIRE(emptyBefore[1].item.id == "one");
  REQUIRE(emptyBefore[2].item.id == "two");

  auto fuzzyBefore = service->search("alpha");
  REQUIRE(fuzzyBefore.size() == 2);
  REQUIRE(fuzzyBefore[0].item.id == "one");
  REQUIRE(fuzzyBefore[1].item.id == "two");

  for (int i = 0; i < 10; ++i) {
    service->recordVisit("src", "two");
  }

  auto emptyAfter = service->search("");
  REQUIRE(emptyAfter[0].item.id == "two");
  REQUIRE(emptyAfter[0].item.visitCount == 10);
  REQUIRE(emptyAfter[0].item.lastVisitedAt != 0);

  auto fuzzyAfter = service->search("alpha");
  REQUIRE(fuzzyAfter.size() == 2);
  REQUIRE(fuzzyAfter[0].item.id == "two");
}

TEST_CASE("search index scales to ten thousand items with fast top results") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();
  auto service = makeService(path);

  std::vector<IndexItemInput> items;
  items.reserve(10000);

  for (int i = 0; i < 9900; ++i) {
    items.emplace_back(makeItem("filler-" + std::to_string(i), "Zebra filler item " + std::to_string(i),
                                "filler", {}, 1000));
  }
  for (int i = 0; i < 100; ++i) {
    items.emplace_back(
        makeItem("target-" + std::to_string(i), "Alpha target " + std::to_string(i), "", {}, 1000));
  }

  auto result = service->upsert(makeRequest("scale", std::move(items), false, "Scale"));
  REQUIRE(result);
  REQUIRE(result->upserted == 10000);
  REQUIRE(service->itemCount() == 10000);

  auto all = service->search("alpha", QueryOptions{.source = std::nullopt, .limit = 100});
  REQUIRE(all.size() == 100);
  for (const auto &entry : all) {
    REQUIRE(entry.item.source == "scale");
    REQUIRE(entry.item.title.starts_with("Alpha target "));
  }
  for (std::size_t i = 1; i < all.size(); ++i) {
    REQUIRE(all[i - 1].score >= all[i].score);
  }

  const std::vector<std::string> allIds = resultIds(all);
  const std::vector<std::string> expectedTop25(allIds.begin(), allIds.begin() + 25);

  REQUIRE(service->search("alpha").size() == 25);

  const auto started = std::chrono::steady_clock::now();
  auto top = service->search("alpha", QueryOptions{.source = std::nullopt, .limit = 25});
  const auto elapsed = std::chrono::steady_clock::now() - started;

  REQUIRE(top.size() == 25);
  REQUIRE(resultIds(top) == expectedTop25);
  REQUIRE(elapsed < std::chrono::milliseconds(50));
}

TEST_CASE("search index handles embedded NUL bytes without key collision") {
  Env env;
  REQUIRE(env.dir.isValid());
  auto service = makeService(env.dbPath());

  const std::string srcA("a\0b", 3);
  const std::string idA("c");
  const std::string srcB("a");
  const std::string idB("b\0c", 3);

  REQUIRE(service->upsert(makeRequest(srcA, {makeItem(idA, "First NUL Item")}, false, "SrcA")));
  REQUIRE(service->upsert(makeRequest(srcB, {makeItem(idB, "Second NUL Item")}, false, "SrcB")));
  REQUIRE(service->itemCount() == 2);

  const std::vector<std::string> removeA = {idA};
  auto removed = service->removeItems(srcA, removeA);
  REQUIRE(removed);
  REQUIRE(*removed == 1);
  REQUIRE(service->itemCount() == 1);

  auto remaining = service->search("Second NUL");
  REQUIRE(remaining.size() == 1);
  REQUIRE(remaining[0].item.source == srcB);
  REQUIRE(remaining[0].item.id == idB);
}

TEST_CASE("search index enforces keyword count and optional field length caps") {
  Env env;
  REQUIRE(env.dir.isValid());
  auto service = makeService(env.dbPath());

  const std::string oversized(16'385, 'a');

  {
    auto req = makeRequest("bounds", {makeItem("ok", "Valid")});
    req.sourceName = oversized;
    REQUIRE_FALSE(service->upsert(req).has_value());
  }
  {
    auto req = makeRequest("bounds", {makeItem("ok", "Valid")});
    req.sourceIcon = oversized;
    REQUIRE_FALSE(service->upsert(req).has_value());
  }
  {
    std::vector<std::string> tooManyKeywords(129, "kw");
    auto req = makeRequest("bounds", {makeItem("kw-count", "Valid", "", std::move(tooManyKeywords))});
    REQUIRE_FALSE(service->upsert(req).has_value());
  }
  {
    auto req = makeRequest("bounds", {makeItem("kw-len", "Valid", "", {oversized})});
    REQUIRE_FALSE(service->upsert(req).has_value());
  }
  {
    auto item = makeItem("icon-len", "Valid");
    item.icon = oversized;
    REQUIRE_FALSE(service->upsert(makeRequest("bounds", {std::move(item)})).has_value());
  }
  {
    auto item = makeItem("action-title", "Valid");
    item.action.title = oversized;
    REQUIRE_FALSE(service->upsert(makeRequest("bounds", {std::move(item)})).has_value());
  }
  {
    auto item = makeItem("action-app", "Valid");
    item.action.app = oversized;
    REQUIRE_FALSE(service->upsert(makeRequest("bounds", {std::move(item)})).has_value());
  }
  {
    auto item = makeItem("action-fallback", "Valid");
    item.action.fallbackText = oversized;
    REQUIRE_FALSE(service->upsert(makeRequest("bounds", {std::move(item)})).has_value());
  }
  {
    std::vector<std::string> maxKeywords(128, "kw");
    auto item = makeItem("at-limit", "Valid", "", std::move(maxKeywords));
    item.icon = std::string(16'384, 'i');
    item.action.title = std::string(16'384, 't');
    item.action.app = std::string(16'384, 'p');
    item.action.fallbackText = std::string(16'384, 'f');
    REQUIRE(service->upsert(makeRequest("bounds", {std::move(item)})).has_value());
  }
}

TEST_CASE("search index loadAll survives a single malformed keywords_json row") {
  Env env;
  REQUIRE(env.dir.isValid());
  const auto path = env.dbPath();

  {
    auto service = makeService(path);
    REQUIRE(service->upsert(
        makeRequest("notes", {makeItem("good", "Good Note", "", {"ok"}), makeItem("bad", "Bad Note")})));
  }

  {
    auto db = db::Database::open(path);
    REQUIRE(db.has_value());
    REQUIRE(db->exec("UPDATE index_item SET keywords_json = '{not-valid-json' WHERE id = 'bad'"));
  }

  auto reloaded = makeService(path);
  REQUIRE(reloaded->itemCount() == 2);
  auto good = reloaded->search("Good Note");
  REQUIRE(good.size() == 1);
  REQUIRE(good[0].item.keywords == std::vector<std::string>{"ok"});
  auto bad = reloaded->search("Bad Note");
  REQUIRE(bad.size() == 1);
  REQUIRE(bad[0].item.keywords.empty());
}
