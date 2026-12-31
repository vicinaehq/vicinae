#pragma once
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

#include "extension/model/action-model.hpp"
#include "extension/model/grid-model.hpp"
#include "extension/model/image-model.hpp"
#include "extension/model/list-model.hpp"
#include "services/search-index/search-index-types.hpp"

namespace extension_render_tap {

struct TapCommandContext {
  std::string entrypointId;
  std::string commandTitle;
  std::optional<std::string> icon;
  std::optional<std::filesystem::path> assetDir;
};

inline std::string sourceIdForEntrypoint(std::string_view entrypointId) {
  return "ext:" + std::string(entrypointId);
}

bool isEphemeralReactId(std::string_view id);

std::string stableItemId(std::string_view rawId, std::string_view title, std::string_view subtitle,
                         std::string_view actionTarget);

search_index::IndexAction resolveItemAction(const std::optional<DeclarativeActionModel> &primaryAction,
                                            const TapCommandContext &ctx, std::string_view itemTitle);

std::optional<std::string> extractImageSource(const std::optional<ImageLikeModel> &img);

std::optional<search_index::UpsertRequest> buildListUpsertRequest(const ListModel &model,
                                                                  const TapCommandContext &ctx,
                                                                  std::string_view currentSearchText,
                                                                  bool isRootView);

std::optional<search_index::UpsertRequest> buildGridUpsertRequest(const GridModel &model,
                                                                  const TapCommandContext &ctx,
                                                                  std::string_view currentSearchText,
                                                                  bool isRootView);

std::uint64_t fingerprintUpsertRequest(const search_index::UpsertRequest &req);

} // namespace extension_render_tap
