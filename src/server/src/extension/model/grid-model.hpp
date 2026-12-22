#pragma once
#include "extension/model/action-model.hpp"
#include "extension/model/empty-view-model.hpp"
#include "extension/model/event-counted.hpp"
#include "extension/model/image-model.hpp"
#include "extension/model/pagination-model.hpp"
#include "extension/model/dropdown-model.hpp"
#include "ui/image/url.hpp"
#include "services/clipboard/clipboard-content.hpp"
#include <memory>

enum GridFit { GridContain, GridFill };

enum class GridInset { None, Small, Medium, Large };

constexpr double insetRatio(GridInset inset) {
  switch (inset) {
  case GridInset::Small:
    return 0.10;
  case GridInset::Medium:
    return 0.15;
  case GridInset::Large:
    return 0.25;
  default:
    return 0.0;
  }
}

struct GridItemViewModel {
  using Content = std::variant<ImageLikeModel, ColorLike>;

  std::string id;
  std::string title;
  std::string subtitle;
  Content content;
  std::optional<std::string> tooltip;
  std::vector<std::string> keywords;
  std::optional<ActionPannelModel> actionPannel;
  std::optional<DeferredActions> deferredActions;
  std::optional<Clipboard::Content> dragContent;
  std::optional<DeclarativeActionModel> primaryAction;
};

// an item is parsed once and shared for as long as the extension does not change it
using GridItemPtr = std::shared_ptr<const GridItemViewModel>;

struct GridSectionModel {
  std::string title;
  std::string subtitle;

  std::optional<double> aspectRatio;
  std::optional<int> columns;
  std::optional<ObjectFit> fit;

  std::optional<GridInset> inset;
  std::vector<GridItemPtr> children;
};

using GridChild = std::variant<GridItemPtr, GridSectionModel>;

using GridSearchBarAccessory = std::variant<DropdownModel>;

struct GridModel {
  bool isLoading = false;
  bool filtering = false;
  bool throttle = false;
  double aspectRatio = 1.0;
  bool dirty = false;
  std::optional<int> columns;
  GridInset inset = GridInset::None;
  ObjectFit fit = ObjectFit::Contain;

  std::string navigationTitle;
  std::string searchPlaceholderText;
  std::optional<std::string> onSelectionChanged;
  std::optional<std::string> onSearchTextChange;
  std::optional<EventCounted<std::string>> searchText;
  std::vector<GridChild> items;
  std::optional<ActionPannelModel> actions;
  std::optional<EmptyViewModel> emptyView;
  std::optional<std::string> selectedItemId;
  std::optional<PaginationModel> pagination;
  std::optional<GridSearchBarAccessory> searchBarAccessory;
};
