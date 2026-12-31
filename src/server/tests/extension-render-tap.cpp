#include <catch2/catch_test_macros.hpp>
#include <QCoreApplication>
#include <QTemporaryDir>
#include <algorithm>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "extension/extension-render-tap.hpp"
#include "services/search-index/search-index-service.hpp"
#include "services/search-index/search-index-types.hpp"

namespace {

using namespace extension_render_tap;
using namespace search_index;

TapCommandContext makeCtx() {
  TapCommandContext ctx;
  ctx.entrypointId = "@owner/ext:cmd";
  ctx.commandTitle = "Search Bookmarks";
  ctx.icon = std::string("cmd-icon.png");
  return ctx;
}

DeclarativeActionModel declarative(std::string type, std::string target,
                                   std::optional<std::string> title = std::nullopt,
                                   std::optional<std::string> app = std::nullopt, bool concealed = false) {
  DeclarativeActionModel action;
  action.type = std::move(type);
  action.target = std::move(target);
  action.title = std::move(title);
  action.app = std::move(app);
  action.concealed = concealed;
  return action;
}

ImageLikeModel imageModel(const QString &source) { return ExtensionImageModel{.source = source}; }

ListItemPtr makeListItem(std::string id, std::string title, std::string subtitle = "",
                         std::vector<std::string> keywords = {},
                         std::optional<ImageLikeModel> icon = std::nullopt,
                         std::optional<DeclarativeActionModel> primaryAction = std::nullopt) {
  auto item = std::make_shared<ListItemViewModel>();
  item->id = std::move(id);
  item->title = std::move(title);
  item->subtitle = std::move(subtitle);
  item->keywords = std::move(keywords);
  item->icon = std::move(icon);
  item->primaryAction = std::move(primaryAction);
  return item;
}

GridItemPtr makeGridItem(std::string id, std::string title, std::string subtitle = "",
                         std::vector<std::string> keywords = {},
                         std::optional<DeclarativeActionModel> primaryAction = std::nullopt,
                         GridItemViewModel::Content content = GridItemViewModel::Content{}) {
  auto item = std::make_shared<GridItemViewModel>();
  item->id = std::move(id);
  item->title = std::move(title);
  item->subtitle = std::move(subtitle);
  item->keywords = std::move(keywords);
  item->primaryAction = std::move(primaryAction);
  item->content = std::move(content);
  return item;
}

ListSectionModel makeListSection(std::string title, std::vector<ListItemPtr> children) {
  ListSectionModel section;
  section.title = std::move(title);
  section.children = std::move(children);
  return section;
}

GridSectionModel makeGridSection(std::string title, std::vector<GridItemPtr> children) {
  GridSectionModel section;
  section.title = std::move(title);
  section.children = std::move(children);
  return section;
}

std::vector<std::string> itemIds(const UpsertRequest &req) {
  std::vector<std::string> ids;
  ids.reserve(req.items.size());
  for (const auto &item : req.items) {
    ids.emplace_back(item.id);
  }
  return ids;
}

struct Env {
  int argc = 0;
  QCoreApplication app{argc, nullptr};
  QTemporaryDir dir;

  std::filesystem::path dbPath() const { return dir.filePath("search-index.db").toStdString(); }
};

} // namespace

TEST_CASE("render tap source id is scoped to the extension entrypoint") {
  REQUIRE(sourceIdForEntrypoint("@owner/ext:cmd") == "ext:@owner/ext:cmd");
  REQUIRE(sourceIdForEntrypoint("") == "ext:");
}

TEST_CASE("render tap detects ephemeral React useId values") {
  REQUIRE(isEphemeralReactId(":r0:"));
  REQUIRE(isEphemeralReactId(":R1a:"));
  REQUIRE(isEphemeralReactId("_r_0_"));
  REQUIRE(isEphemeralReactId("«r0»"));

  REQUIRE_FALSE(isEphemeralReactId(""));
  REQUIRE_FALSE(isEphemeralReactId("bookmark-42"));
  REQUIRE_FALSE(isEphemeralReactId("r0"));
  REQUIRE_FALSE(isEphemeralReactId(":x0:"));
  REQUIRE_FALSE(isEphemeralReactId(":r:"));
  REQUIRE_FALSE(isEphemeralReactId("«x0»"));
}

TEST_CASE("render tap stable item ids preserve explicit ids and hash ephemeral ones") {
  REQUIRE(stableItemId("bookmark-42", "Title", "Subtitle", "https://example.com") == "bookmark-42");

  const auto first = stableItemId(":r0:", "Title", "Subtitle", "https://example.com");
  REQUIRE(first.starts_with("auto:"));
  REQUIRE(first.size() == 5 + 16);

  // The same ephemeral content under a different React id hashes identically,
  // so frecency survives across extension launches.
  REQUIRE(stableItemId(":r7:", "Title", "Subtitle", "https://example.com") == first);
  REQUIRE(stableItemId("", "Title", "Subtitle", "https://example.com") == first);
  REQUIRE(stableItemId("_r_0_", "Title", "Subtitle", "https://example.com") == first);

  REQUIRE(stableItemId(":r0:", "Other Title", "Subtitle", "https://example.com") != first);
  REQUIRE(stableItemId(":r0:", "Title", "Other Subtitle", "https://example.com") != first);
  REQUIRE(stableItemId(":r0:", "Title", "Subtitle", "https://other.example.com") != first);
}

TEST_CASE("render tap resolves declarative primary actions") {
  const auto ctx = makeCtx();

  {
    const auto action =
        resolveItemAction(declarative("open-url", "https://example.com/page", "Open Page"), ctx, "Row Title");
    REQUIRE(action.type == ActionType::OpenUrl);
    REQUIRE(action.target == "https://example.com/page");
    REQUIRE(action.title == std::optional<std::string>("Open Page"));
    REQUIRE_FALSE(action.app.has_value());
    REQUIRE_FALSE(action.fallbackText.has_value());
    REQUIRE_FALSE(action.concealed);
  }
  {
    const auto action = resolveItemAction(
        declarative("open-path", "/tmp/report.pdf", std::nullopt, "Preview"), ctx, "Report");
    REQUIRE(action.type == ActionType::OpenPath);
    REQUIRE(action.target == "/tmp/report.pdf");
    REQUIRE_FALSE(action.title.has_value());
    REQUIRE(action.app == std::optional<std::string>("Preview"));
  }
  {
    const auto action = resolveItemAction(declarative("copy-text", "plain-text", "Copy Text"), ctx, "Note");
    REQUIRE(action.type == ActionType::CopyText);
    REQUIRE(action.target == "plain-text");
    REQUIRE(action.title == std::optional<std::string>("Copy Text"));
    REQUIRE_FALSE(action.concealed);
  }
  {
    const auto action = resolveItemAction(declarative("paste-text", "pasted body"), ctx, "Snippet");
    REQUIRE(action.type == ActionType::PasteText);
    REQUIRE(action.target == "pasted body");
    REQUIRE_FALSE(action.concealed);
  }
  {
    const auto action = resolveItemAction(declarative("reveal-path", "/home/user/Documents"), ctx, "Docs");
    REQUIRE(action.type == ActionType::RevealPath);
    REQUIRE(action.target == "/home/user/Documents");
  }
  {
    const auto action = resolveItemAction(declarative("open-url", "mailto:user@example.com"), ctx, "Email");
    REQUIRE(action.type == ActionType::OpenUrl);
    REQUIRE(action.target == "mailto:user@example.com");
  }
}

TEST_CASE("render tap falls back to launching the command without a usable primary action") {
  const auto ctx = makeCtx();

  const auto checkFallback = [&](const auto &action) {
    REQUIRE(action.type == ActionType::LaunchCommand);
    REQUIRE(action.target == ctx.entrypointId);
    REQUIRE(action.title == std::optional<std::string>("Open in Search Bookmarks"));
    REQUIRE(action.fallbackText == std::optional<std::string>("Row Title"));
    REQUIRE_FALSE(action.concealed);
  };

  checkFallback(resolveItemAction(std::nullopt, ctx, "Row Title"));
  checkFallback(resolveItemAction(declarative("teleport", "https://example.com"), ctx, "Row Title"));
  checkFallback(resolveItemAction(declarative("open-url", ""), ctx, "Row Title"));
  checkFallback(resolveItemAction(declarative("", "https://example.com"), ctx, "Row Title"));
  // Non-declarative action types must not be injectable from extension wire JSON.
  checkFallback(resolveItemAction(declarative("deeplink", "vicinae://settings"), ctx, "Row Title"));
  checkFallback(resolveItemAction(declarative("launch-command", "@other/ext:cmd"), ctx, "Row Title"));
  // Concealed copy-text actions must never be persisted in cleartext.
  checkFallback(resolveItemAction(declarative("copy-text", "secret-token", std::nullopt, std::nullopt, true),
                                  ctx, "Row Title"));
  // Unsafe URL schemes must be rejected.
  checkFallback(resolveItemAction(declarative("open-url", "file:///etc/passwd"), ctx, "Row Title"));
  checkFallback(resolveItemAction(declarative("open-url", "smb://host/share"), ctx, "Row Title"));
  checkFallback(resolveItemAction(declarative("open-url", "ssh://user@host"), ctx, "Row Title"));
  checkFallback(resolveItemAction(declarative("open-url", "vicinae://extensions/a/b"), ctx, "Row Title"));
  checkFallback(resolveItemAction(declarative("open-url", "javascript:alert(1)"), ctx, "Row Title"));
}

TEST_CASE("render tap extracts image sources without crashing on complex variants") {
  REQUIRE_FALSE(extractImageSource(std::nullopt).has_value());
  REQUIRE_FALSE(extractImageSource(ImageLikeModel{InvalidImageModel{}}).has_value());

  REQUIRE(extractImageSource(ImageLikeModel{imageModel(QStringLiteral("https://example.com/icon.png"))}) ==
          std::optional<std::string>("https://example.com/icon.png"));
  REQUIRE_FALSE(extractImageSource(ImageLikeModel{imageModel(QString())}).has_value());

  const ImageLikeModel themed = ExtensionImageModel{
      .source = ThemedIconSource{QStringLiteral("light.png"), QStringLiteral("dark.png")}};
  REQUIRE(extractImageSource(themed) == std::optional<std::string>("light.png"));

  const ImageLikeModel themedOnly = ThemedIconSource{QString(), QStringLiteral("dark.png")};
  REQUIRE(extractImageSource(themedOnly) == std::optional<std::string>("dark.png"));

  const ImageLikeModel fileIcon = ExtensionFileIconModel{.file = std::filesystem::path("/tmp/app.png")};
  REQUIRE(extractImageSource(fileIcon) ==
          std::optional<std::string>(std::filesystem::path("/tmp/app.png").string()));
}

TEST_CASE("render tap gates reject loading, searched, nested and empty renders") {
  const auto ctx = makeCtx();

  ListModel list;
  list.items.emplace_back(makeListItem("one", "One"));

  REQUIRE_FALSE(buildListUpsertRequest(list, ctx, "", false).has_value());

  ListModel loading = list;
  loading.isLoading = true;
  REQUIRE_FALSE(buildListUpsertRequest(loading, ctx, "", true).has_value());

  REQUIRE_FALSE(buildListUpsertRequest(list, ctx, "query", true).has_value());

  const ListModel empty;
  REQUIRE_FALSE(buildListUpsertRequest(empty, ctx, "", true).has_value());

  ListModel titlesOnly;
  titlesOnly.items.emplace_back(makeListItem("blank", ""));
  REQUIRE_FALSE(buildListUpsertRequest(titlesOnly, ctx, "", true).has_value());

  GridModel grid;
  grid.items.emplace_back(makeGridItem("one", "One"));

  REQUIRE_FALSE(buildGridUpsertRequest(grid, ctx, "", false).has_value());

  GridModel gridLoading = grid;
  gridLoading.isLoading = true;
  REQUIRE_FALSE(buildGridUpsertRequest(gridLoading, ctx, "", true).has_value());

  REQUIRE_FALSE(buildGridUpsertRequest(grid, ctx, "query", true).has_value());

  const GridModel emptyGrid;
  REQUIRE_FALSE(buildGridUpsertRequest(emptyGrid, ctx, "", true).has_value());
}

TEST_CASE("render tap flattens list sections and direct items") {
  const auto ctx = makeCtx();

  ListModel model;
  model.items.emplace_back(makeListItem("direct", "Direct Item", "first", {"alpha"},
                                        imageModel(QStringLiteral("direct.png")),
                                        declarative("open-url", "https://example.com/direct")));
  model.items.emplace_back(
      makeListSection("Section", {makeListItem("nested-1", "Nested One"),
                                  makeListItem("nested-2", "Nested Two"), makeListItem("blank", "")}));
  model.items.emplace_back(makeListItem("tail", "Tail Item"));

  const auto req = buildListUpsertRequest(model, ctx, "", true);
  REQUIRE(req.has_value());
  REQUIRE(req->source == "ext:@owner/ext:cmd");
  REQUIRE(req->sourceName == std::optional<std::string>("Search Bookmarks"));
  REQUIRE(req->sourceIcon == std::optional<std::string>("cmd-icon.png"));
  REQUIRE(req->replace);

  REQUIRE(itemIds(*req) == std::vector<std::string>{"direct", "nested-1", "nested-2", "tail"});

  const auto &first = req->items[0];
  REQUIRE(first.title == "Direct Item");
  REQUIRE(first.subtitle == "first");
  REQUIRE(first.keywords == std::vector<std::string>{"alpha"});
  REQUIRE(first.icon == std::optional<std::string>("direct.png"));
  REQUIRE(first.action.type == ActionType::OpenUrl);
  REQUIRE(first.action.target == "https://example.com/direct");

  const auto &tail = req->items[3];
  REQUIRE(tail.action.type == ActionType::LaunchCommand);
  REQUIRE(tail.action.target == ctx.entrypointId);
  REQUIRE(tail.action.fallbackText == std::optional<std::string>("Tail Item"));
}

TEST_CASE("render tap disambiguates duplicate ids within one render") {
  const auto ctx = makeCtx();

  ListModel model;
  model.items.emplace_back(makeListItem("dup", "First"));
  model.items.emplace_back(makeListItem("dup", "Second"));
  model.items.emplace_back(makeListItem("dup", "Third"));
  model.items.emplace_back(makeListItem("dup#2", "Explicit Collision"));

  const auto req = buildListUpsertRequest(model, ctx, "", true);
  REQUIRE(req.has_value());
  REQUIRE(itemIds(*req) == std::vector<std::string>{"dup", "dup#2", "dup#3", "dup#2#2"});
}

TEST_CASE("render tap hashes ephemeral list item ids deterministically") {
  const auto ctx = makeCtx();

  ListModel model;
  model.items.emplace_back(makeListItem(":r0:", "Bookmark", "example.com", {}, std::nullopt,
                                        declarative("open-url", "https://example.com")));

  const auto req = buildListUpsertRequest(model, ctx, "", true);
  REQUIRE(req.has_value());
  REQUIRE(req->items.size() == 1);
  REQUIRE(req->items[0].id.starts_with("auto:"));
  REQUIRE(req->items[0].id == stableItemId(":r0:", "Bookmark", "example.com", "https://example.com"));
}

TEST_CASE("render tap flattens grid sections and reads declarative actions and icons") {
  const auto ctx = makeCtx();

  GridModel model;
  model.items.emplace_back(
      makeGridItem("direct", "Direct Tile", "first", {"beta"}, std::nullopt,
                   GridItemViewModel::Content{ImageLikeModel{imageModel(QStringLiteral("tile.png"))}}));
  model.items.emplace_back(makeGridSection(
      "Section", {makeGridItem("nested", "Nested Tile", "", {}, declarative("open-path", "/tmp/file.txt"),
                               GridItemViewModel::Content{ColorLike{QStringLiteral("#3366ff")}}),
                  makeGridItem("blank", "")}));

  const auto req = buildGridUpsertRequest(model, ctx, "", true);
  REQUIRE(req.has_value());
  REQUIRE(req->source == "ext:@owner/ext:cmd");
  REQUIRE(req->replace);
  REQUIRE(itemIds(*req) == std::vector<std::string>{"direct", "nested"});

  REQUIRE(req->items[0].icon == std::optional<std::string>("tile.png"));
  REQUIRE(req->items[0].action.type == ActionType::LaunchCommand);
  REQUIRE(req->items[0].action.fallbackText == std::optional<std::string>("Direct Tile"));

  REQUIRE_FALSE(req->items[1].icon.has_value());
  REQUIRE(req->items[1].action.type == ActionType::OpenPath);
  REQUIRE(req->items[1].action.target == "/tmp/file.txt");
}

TEST_CASE("render tap fingerprint is stable for identical renders and changes with content") {
  const auto ctx = makeCtx();

  auto buildRequest = [&](const std::string &title, const std::string &target) {
    ListModel model;
    model.items.emplace_back(
        makeListItem("same", title, "subtitle", {"kw"}, std::nullopt, declarative("open-url", target)));
    auto req = buildListUpsertRequest(model, ctx, "", true);
    REQUIRE(req.has_value());
    return *req;
  };

  const auto first = buildRequest("Title", "https://example.com/a");
  const auto second = buildRequest("Title", "https://example.com/a");
  REQUIRE(fingerprintUpsertRequest(first) == fingerprintUpsertRequest(second));

  REQUIRE(fingerprintUpsertRequest(buildRequest("Other Title", "https://example.com/a")) !=
          fingerprintUpsertRequest(first));
  REQUIRE(fingerprintUpsertRequest(buildRequest("Title", "https://example.com/b")) !=
          fingerprintUpsertRequest(first));

  auto renamedSource = first;
  renamedSource.sourceName = "Renamed Command";
  REQUIRE(fingerprintUpsertRequest(renamedSource) != fingerprintUpsertRequest(first));
}

TEST_CASE("render tap round-trips through the search index service and preserves visits on replace") {
  Env env;
  REQUIRE(env.dir.isValid());

  auto service = std::make_unique<SearchIndexService>(env.dbPath());
  REQUIRE(service->initialize());

  const auto ctx = makeCtx();

  ListModel first;
  first.items.emplace_back(makeListItem("keep", "Alpha Keep", "", {}, std::nullopt,
                                        declarative("open-url", "https://example.com/keep")));
  first.items.emplace_back(makeListItem("drop", "Alpha Drop"));

  const auto firstReq = buildListUpsertRequest(first, ctx, "", true);
  REQUIRE(firstReq.has_value());

  auto upserted = service->upsert(*firstReq);
  REQUIRE(upserted.has_value());
  REQUIRE(upserted->upserted == 2);
  REQUIRE(service->itemCount() == 2);

  service->recordVisit(firstReq->source, "keep");

  ListModel second;
  second.items.emplace_back(makeListItem("keep", "Alpha Keep Updated", "", {}, std::nullopt,
                                         declarative("open-url", "https://example.com/keep")));
  second.items.emplace_back(makeListItem("fresh", "Alpha Fresh"));

  const auto secondReq = buildListUpsertRequest(second, ctx, "", true);
  REQUIRE(secondReq.has_value());

  auto replaced = service->upsert(*secondReq);
  REQUIRE(replaced.has_value());
  REQUIRE(service->itemCount() == 2);

  const auto results = service->search("", QueryOptions{.source = firstReq->source, .limit = 25});
  REQUIRE(results.size() == 2);
  REQUIRE(std::none_of(results.begin(), results.end(),
                       [](const ScoredIndexItem &result) { return result.item.id == "drop"; }));
  REQUIRE(std::any_of(results.begin(), results.end(),
                      [](const ScoredIndexItem &result) { return result.item.id == "fresh"; }));

  const auto kept = std::find_if(results.begin(), results.end(),
                                 [](const ScoredIndexItem &result) { return result.item.id == "keep"; });
  REQUIRE(kept != results.end());
  REQUIRE(kept->item.title == "Alpha Keep Updated");
  REQUIRE(kept->item.visitCount == 1);
  REQUIRE(kept->item.action.type == ActionType::OpenUrl);
  REQUIRE(kept->item.action.target == "https://example.com/keep");
}

TEST_CASE("render tap rejects path traversal in relative asset icons") {
  QTemporaryDir dir;
  REQUIRE(dir.isValid());

  const std::filesystem::path root = dir.path().toStdString();
  const std::filesystem::path assetDir = root / "assets";
  std::filesystem::create_directories(assetDir);

  auto ctx = makeCtx();
  ctx.assetDir = assetDir;

  ListModel model;
  model.items.emplace_back(
      makeListItem("escape", "Escape Icon", "", {}, imageModel(QStringLiteral("../secret.png"))));

  const auto req = buildListUpsertRequest(model, ctx, "", true);
  REQUIRE(req.has_value());
  REQUIRE(req->items.size() == 1);
  REQUIRE_FALSE(req->items[0].icon.has_value());
}
