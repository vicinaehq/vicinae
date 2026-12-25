#include "extension/extension-render-tap.hpp"

#include <QUrl>
#include <array>
#include <system_error>
#include <unordered_set>
#include <utility>
#include <variant>

namespace extension_render_tap {
namespace {

constexpr std::uint64_t FNV_OFFSET = 14695981039346656037ULL;
constexpr std::uint64_t FNV_PRIME = 1099511628211ULL;

std::uint64_t fnv1a(std::uint64_t hash, std::string_view data) {
  for (unsigned char const c : data) {
    hash ^= c;
    hash *= FNV_PRIME;
  }
  return hash;
}

std::uint64_t fnvByte(std::uint64_t hash, unsigned char byte) {
  hash ^= byte;
  hash *= FNV_PRIME;
  return hash;
}

std::uint64_t fnvField(std::uint64_t hash, std::string_view data) {
  hash = fnv1a(hash, data);
  return fnvByte(hash, 0xff);
}

std::string toHex(std::uint64_t value) {
  static constexpr std::array<char, 16> DIGITS = {'0', '1', '2', '3', '4', '5', '6', '7',
                                                  '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};
  std::string out(16, '0');
  for (int i = 15; i >= 0; --i) {
    out[static_cast<std::size_t>(i)] = DIGITS[value & 0xf];
    value >>= 4;
  }
  return out;
}

bool isAlphanumeric(char c) {
  return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

std::string disambiguate(std::string id, std::unordered_set<std::string> &seen) {
  if (seen.insert(id).second) return id;

  for (int n = 2;; ++n) {
    std::string candidate = id + "#" + std::to_string(n);
    if (seen.insert(candidate).second) return candidate;
  }
}

std::optional<std::string> extractThemedSource(const ThemedIconSource &themed) {
  if (!themed.light.isEmpty()) return themed.light.toStdString();
  if (!themed.dark.isEmpty()) return themed.dark.toStdString();
  return std::nullopt;
}

bool isDeclarativeActionType(search_index::ActionType type) {
  switch (type) {
  case search_index::ActionType::OpenUrl:
  case search_index::ActionType::OpenPath:
  case search_index::ActionType::CopyText:
  case search_index::ActionType::PasteText:
  case search_index::ActionType::RevealPath:
    return true;
  case search_index::ActionType::LaunchCommand:
  case search_index::ActionType::Deeplink:
    return false;
  }
  return false;
}

bool isSafeTappedUrl(std::string_view target) {
  const QUrl url(QString::fromUtf8(target.data(), static_cast<qsizetype>(target.size())));
  if (!url.isValid()) return false;
  const QString scheme = url.scheme().toLower();
  return scheme == QLatin1String("http") || scheme == QLatin1String("https") ||
         scheme == QLatin1String("mailto");
}

bool isContainedWithin(const std::filesystem::path &base, const std::filesystem::path &candidate) {
  auto baseIt = base.begin();
  auto candIt = candidate.begin();
  for (; baseIt != base.end(); ++baseIt, ++candIt) {
    if (candIt == candidate.end() || *baseIt != *candIt) return false;
  }
  return true;
}

std::optional<std::string> resolveRelativeAsset(std::optional<std::string> icon,
                                                const std::optional<std::filesystem::path> &assetDir) {
  if (!icon || !assetDir || icon->empty()) return icon;

  const std::string_view sv = *icon;
  if (sv.starts_with("http://") || sv.starts_with("https://") || sv.starts_with("data:") ||
      sv.starts_with("icon://") || sv.starts_with("file://") || sv.starts_with("builtin:") ||
      sv.starts_with("favicon:")) {
    return icon;
  }

  std::filesystem::path rel(sv);
  if (rel.is_absolute()) return icon;
  for (const auto &part : rel) {
    if (part == "..") return std::nullopt;
  }

  std::error_code ec;
  const auto canonicalBase = std::filesystem::weakly_canonical(*assetDir, ec);
  if (ec) return icon;

  const auto candidate = std::filesystem::weakly_canonical(*assetDir / rel, ec);
  if (ec || !isContainedWithin(canonicalBase, candidate)) return std::nullopt;

  if (std::filesystem::exists(candidate, ec) && !ec) { return candidate.string(); }

  return icon;
}

} // namespace

bool isEphemeralReactId(std::string_view id) {
  if (id.size() < 3) return false;

  // React 18 useId: ":r0:", ":R1a:"
  if (id.front() == ':' && id.back() == ':') {
    if (id.size() < 4) return false;
    if (id[1] != 'r' && id[1] != 'R') return false;
    const std::string_view inner = id.substr(2, id.size() - 3);
    if (inner.empty()) return false;
    for (char const c : inner) {
      if (!isAlphanumeric(c)) return false;
    }
    return true;
  }

  // React 19 useId: "«r0»" (UTF-8 guillemets U+00AB / U+00BB)
  static constexpr std::string_view OPEN = "\xC2\xAB";
  static constexpr std::string_view CLOSE = "\xC2\xBB";
  if (id.starts_with(OPEN) && id.ends_with(CLOSE) && id.size() > OPEN.size() + CLOSE.size()) {
    const std::string_view inner = id.substr(OPEN.size(), id.size() - OPEN.size() - CLOSE.size());
    if (inner.size() < 2) return false;
    if (inner.front() != 'r' && inner.front() != 'R') return false;
    for (char const c : inner.substr(1)) {
      if (!isAlphanumeric(c)) return false;
    }
    return true;
  }

  // "_r_0_" style ids
  if (id.size() >= 5 && ((id.starts_with("_r_") || id.starts_with("_R_")) && id.back() == '_')) {
    const std::string_view inner = id.substr(3, id.size() - 4);
    if (inner.empty()) return false;
    for (char const c : inner) {
      if (!isAlphanumeric(c) && c != '_') return false;
    }
    return true;
  }

  return false;
}

std::string stableItemId(std::string_view rawId, std::string_view title, std::string_view subtitle,
                         std::string_view actionTarget) {
  if (!rawId.empty() && !isEphemeralReactId(rawId)) return std::string(rawId);

  std::uint64_t hash = FNV_OFFSET;
  hash = fnvField(hash, title);
  hash = fnvField(hash, subtitle);
  hash = fnvField(hash, actionTarget);
  return "auto:" + toHex(hash);
}

search_index::IndexAction resolveItemAction(const std::optional<DeclarativeActionModel> &primaryAction,
                                            const TapCommandContext &ctx, std::string_view itemTitle) {
  if (primaryAction && !primaryAction->target.empty() && !primaryAction->concealed) {
    if (auto parsed = search_index::actionTypeFromString(primaryAction->type);
        parsed && isDeclarativeActionType(*parsed)) {
      const bool validTarget =
          *parsed != search_index::ActionType::OpenUrl || isSafeTappedUrl(primaryAction->target);
      if (validTarget) {
        return search_index::IndexAction{.type = *parsed,
                                         .target = primaryAction->target,
                                         .title = primaryAction->title,
                                         .app = primaryAction->app,
                                         .concealed = false};
      }
    }
  }

  return search_index::IndexAction{.type = search_index::ActionType::LaunchCommand,
                                   .target = ctx.entrypointId,
                                   .title = std::string("Open in ") + ctx.commandTitle,
                                   .fallbackText = std::string(itemTitle)};
}

std::optional<std::string> extractImageSource(const std::optional<ImageLikeModel> &img) {
  if (!img) return std::nullopt;

  if (auto *model = std::get_if<ExtensionImageModel>(&*img)) {
    if (auto *source = std::get_if<QString>(&model->source)) {
      if (!source->isEmpty()) return source->toStdString();
      return std::nullopt;
    }
    if (auto *themed = std::get_if<ThemedIconSource>(&model->source)) { return extractThemedSource(*themed); }
    return std::nullopt;
  }

  if (auto *themed = std::get_if<ThemedIconSource>(&*img)) { return extractThemedSource(*themed); }

  if (auto *fileIcon = std::get_if<ExtensionFileIconModel>(&*img)) {
    auto path = fileIcon->file.string();
    if (!path.empty()) return path;
  }

  return std::nullopt;
}

std::optional<search_index::UpsertRequest> buildListUpsertRequest(const ListModel &model,
                                                                  const TapCommandContext &ctx,
                                                                  std::string_view currentSearchText,
                                                                  bool isRootView) {
  if (!isRootView || model.isLoading || !currentSearchText.empty()) return std::nullopt;

  search_index::UpsertRequest req;
  req.source = sourceIdForEntrypoint(ctx.entrypointId);
  req.sourceName = ctx.commandTitle;
  req.sourceIcon = ctx.icon;
  req.replace = true;

  std::unordered_set<std::string> seen;
  seen.reserve(model.items.size());

  auto consider = [&](const ListItemViewModel &item) {
    if (item.title.empty()) return;

    auto action = resolveItemAction(item.primaryAction, ctx, item.title);
    search_index::IndexItemInput input;
    input.id = disambiguate(stableItemId(item.id, item.title, item.subtitle, action.target), seen);
    input.title = item.title;
    input.subtitle = item.subtitle;
    input.keywords = item.keywords;
    input.icon = resolveRelativeAsset(extractImageSource(item.icon), ctx.assetDir);
    input.action = std::move(action);
    req.items.emplace_back(std::move(input));
  };

  for (const auto &child : model.items) {
    if (auto *item = std::get_if<ListItemPtr>(&child)) {
      if (*item) consider(**item);
    } else if (auto *section = std::get_if<ListSectionModel>(&child)) {
      for (const auto &item : section->children) {
        if (item) consider(*item);
      }
    }
  }

  if (req.items.empty()) return std::nullopt;
  return req;
}

std::optional<search_index::UpsertRequest> buildGridUpsertRequest(const GridModel &model,
                                                                  const TapCommandContext &ctx,
                                                                  std::string_view currentSearchText,
                                                                  bool isRootView) {
  if (!isRootView || model.isLoading || !currentSearchText.empty()) return std::nullopt;

  search_index::UpsertRequest req;
  req.source = sourceIdForEntrypoint(ctx.entrypointId);
  req.sourceName = ctx.commandTitle;
  req.sourceIcon = ctx.icon;
  req.replace = true;

  std::unordered_set<std::string> seen;
  seen.reserve(model.items.size());

  auto consider = [&](const GridItemViewModel &item) {
    if (item.title.empty()) return;

    auto action = resolveItemAction(item.primaryAction, ctx, item.title);
    search_index::IndexItemInput input;
    input.id = disambiguate(stableItemId(item.id, item.title, item.subtitle, action.target), seen);
    input.title = item.title;
    input.subtitle = item.subtitle;
    input.keywords = item.keywords;
    if (auto *img = std::get_if<ImageLikeModel>(&item.content)) {
      input.icon = resolveRelativeAsset(extractImageSource(*img), ctx.assetDir);
    }
    input.action = std::move(action);
    req.items.emplace_back(std::move(input));
  };

  for (const auto &child : model.items) {
    if (auto *item = std::get_if<GridItemPtr>(&child)) {
      if (*item) consider(**item);
    } else if (auto *section = std::get_if<GridSectionModel>(&child)) {
      for (const auto &item : section->children) {
        if (item) consider(*item);
      }
    }
  }

  if (req.items.empty()) return std::nullopt;
  return req;
}

std::uint64_t fingerprintUpsertRequest(const search_index::UpsertRequest &req) {
  std::uint64_t hash = FNV_OFFSET;

  hash = fnvField(hash, req.source);
  hash = fnvField(hash, req.sourceName.value_or(""));
  hash = fnvByte(hash, req.sourceName.has_value() ? 1 : 0);
  hash = fnvField(hash, req.sourceIcon.value_or(""));
  hash = fnvByte(hash, req.sourceIcon.has_value() ? 1 : 0);
  hash = fnvByte(hash, req.replace ? 1 : 0);
  hash = fnvField(hash, std::to_string(req.items.size()));

  for (const auto &item : req.items) {
    hash = fnvField(hash, item.id);
    hash = fnvField(hash, item.title);
    hash = fnvField(hash, item.subtitle);
    hash = fnvField(hash, item.icon.value_or(""));
    hash = fnvByte(hash, item.icon.has_value() ? 1 : 0);
    hash = fnvField(hash, std::to_string(item.keywords.size()));
    for (const auto &keyword : item.keywords) {
      hash = fnvField(hash, keyword);
    }
    hash = fnvField(hash, search_index::actionTypeToString(item.action.type));
    hash = fnvField(hash, item.action.target);
    hash = fnvField(hash, item.action.title.value_or(""));
    hash = fnvByte(hash, item.action.title.has_value() ? 1 : 0);
    hash = fnvField(hash, item.action.app.value_or(""));
    hash = fnvByte(hash, item.action.app.has_value() ? 1 : 0);
    hash = fnvField(hash, item.action.fallbackText.value_or(""));
    hash = fnvByte(hash, item.action.fallbackText.has_value() ? 1 : 0);
    hash = fnvByte(hash, item.action.concealed ? 1 : 0);
  }

  return hash;
}

} // namespace extension_render_tap
