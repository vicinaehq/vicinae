#include "extension/model/model-deser.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <expected>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include <QJsonDocument>
#include <glaze/json.hpp>

#include "common/types.hpp"
#include "extension/model/action-model.hpp"
#include "extension/model/detail-model.hpp"
#include "extension/model/dropdown-model.hpp"
#include "extension/model/empty-view-model.hpp"
#include "extension/model/event-counted.hpp"
#include "extension/model/form-model.hpp"
#include "extension/model/grid-model.hpp"
#include "extension/model/image-model.hpp"
#include "extension/model/list-model.hpp"
#include "extension/model/metadata-model.hpp"
#include "extension/model/model-parser.hpp"
#include "extension/model/model.hpp"
#include "extension/model/pagination-model.hpp"
#include "extension/model/root-detail-model.hpp"
#include "extension/model/tag-model.hpp"
#include "extension/model/widget-model.hpp"
#include "glaze-qt.hpp"
#include "internal/keyboard/keyboard.hpp"
#include "theme/theme.hpp"
#include "ui/image/url.hpp"
#include "ui/image/omni-painter.hpp"

static constexpr std::string_view TAG = "$t";
static constexpr glz::opts PARSE_OPTS{.error_on_unknown_keys = false, .minified = true};

static inline QString toQStr(const std::string &s) {
  return QString::fromUtf8(s.data(), static_cast<qsizetype>(s.size()));
}

struct DynColorRaw {
  std::string light;
  std::string dark;
  bool adjustContrast = true;
};

struct ColorLikeWire {
  std::optional<std::string> raw;
  std::optional<DynColorRaw> dynamic;
};

struct ThemedIconSourceWire {
  std::string light;
  std::string dark;
};

struct ImageSourceWire {
  std::optional<std::string> raw;
  std::optional<ThemedIconSourceWire> themed;
  std::optional<std::string> light;
  std::optional<std::string> dark;
};

using ImageSourceVariant = std::variant<std::string, ImageSourceWire>;

struct ImageObjectWire {
  std::optional<ImageSourceVariant> source;
  std::optional<ImageSourceVariant> fallback;
  std::optional<ColorLikeWire> tintColor;
  std::optional<OmniPainter::ImageMaskType> mask;
  std::optional<std::string> fileIcon;
};

using ImageLikeWire = std::variant<std::string, ImageObjectWire>;

struct FlexTextObj {
  std::string value;
  std::optional<ColorLikeWire> color;
};

using FlexText = std::variant<std::string, FlexTextObj>;

struct FlexStringObj {
  std::string value;
};

using FlexString = std::variant<std::string, FlexStringObj>;

struct AccessoryWire {
  std::optional<ImageLikeWire> icon;
  std::optional<std::string> tooltip;
  std::optional<FlexText> tag;
  std::optional<FlexText> text;
};

struct GridContentObjWire {
  std::optional<std::string> tooltip;
  std::optional<ColorLikeWire> color;
  std::optional<ImageLikeWire> value;
  std::optional<ImageSourceVariant> source;
  std::optional<ImageSourceVariant> fallback;
  std::optional<ColorLikeWire> tintColor;
  std::optional<OmniPainter::ImageMaskType> mask;
  std::optional<std::string> fileIcon;
};

using GridContentWire = std::variant<std::string, GridContentObjWire>;

struct ImageWrappedObjWire {
  std::optional<ImageLikeWire> value;
  std::optional<ImageSourceVariant> source;
  std::optional<ImageSourceVariant> fallback;
  std::optional<ColorLikeWire> tintColor;
  std::optional<OmniPainter::ImageMaskType> mask;
  std::optional<std::string> fileIcon;
};

using ImageWrappedWire = std::variant<std::string, ImageWrappedObjWire>;

template <> struct glz::meta<ObjectFit> {
  using enum ObjectFit;
  static constexpr auto value = glz::enumerate("contain", Contain, "fill", Fill, "stretch", Stretch);
};

template <> struct glz::meta<GridInset> {
  using enum GridInset;
  static constexpr auto value =
      glz::enumerate("zero", None, "small", Small, "medium", Medium, "large", Large);
};

template <> struct glz::meta<OmniPainter::ImageMaskType> {
  using enum OmniPainter::ImageMaskType;
  static constexpr auto value =
      glz::enumerate("None", NoMask, "Circle", CircleMask, "RoundedRectangle", RoundedRectangleMask);
};

struct ShortcutObjWire {
  std::string key;
  std::vector<std::string> modifiers;
};

using ShortcutWire = std::variant<std::string, ShortcutObjWire>;

struct ActionModelWire {
  std::string title;
  std::string onAction;
  std::optional<std::string> onSubmit;
  std::optional<ImageLikeWire> icon;
  std::optional<ShortcutWire> shortcut;
  std::string type = "callback";
  glz::raw_json quicklink;
  std::optional<std::string> stableId;
};

struct ActionPannelItemWire;

struct ActionPannelSectionModelWire {
  std::string title;
  std::vector<std::unique_ptr<ActionPannelItemWire>> children;
};

struct ActionPannelSubmenuModelWire {
  std::string title;
  std::optional<ImageLikeWire> icon;
  std::optional<ShortcutWire> shortcut;
  std::optional<bool> autoFocus;
  std::optional<std::variant<bool, ActionPannelSubmenuFiltering>> filtering;
  std::optional<bool> isLoading;
  std::optional<bool> throttle;
  std::string onOpen;
  std::string onSearchTextChange;
  std::vector<std::unique_ptr<ActionPannelItemWire>> children;
  std::optional<std::string> stableId;
};

using ActionPannelItemVariant =
    std::variant<ActionModelWire, ActionPannelSectionModelWire, ActionPannelSubmenuModelWire>;

template <> struct glz::meta<ActionPannelItemVariant> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"action", "action-panel-section", "action-panel-submenu"};
};

struct ActionPannelItemWire {
  ActionPannelItemVariant v;
};

namespace glz {
template <> struct from<JSON, ActionPannelItemWire> {
  template <auto Opts, auto... Extra>
  static void op(ActionPannelItemWire &value, is_context auto &&ctx, auto &&it, auto &&end) {
    parse<JSON>::op<Opts>(value.v, ctx, it, end);
  }
};
} // namespace glz

struct ActionPannelModelWire {
  std::string title;
  std::vector<ActionPannelItemWire> children;
  std::optional<std::string> stableId;
};

struct DropdownItemWire {
  std::string title;
  std::string value;
  std::optional<ImageLikeWire> icon;
  std::vector<std::string> keywords;
};

struct DropdownSectionWire {
  std::string title;
  std::vector<DropdownItemWire> children;
};

using DropdownChildWire = std::variant<DropdownItemWire, DropdownSectionWire>;

template <> struct glz::meta<DropdownChildWire> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"dropdown-item", "dropdown-section"};
};

struct DropdownModelWire {
  std::optional<std::string> tooltip;
  std::optional<std::string> defaultValue;
  std::optional<std::string> id;
  std::optional<std::string> onChange;
  std::optional<std::string> onSearchTextChange;
  std::optional<std::string> placeholder;
  std::optional<std::string> value;
  std::vector<DropdownChildWire> children;
  bool storeValue = true;
  bool throttle = false;
  std::optional<bool> filtering;
  bool isLoading = false;
};

struct TagItemWire {
  std::string text;
  std::string onAction;
  std::optional<ImageLikeWire> icon;
  std::optional<ColorLikeWire> color;
};

struct TagListWire {
  std::string title;
  std::vector<TagItemWire> children;
};

struct MetadataLabelWire {
  std::string title;
  FlexText text;
  std::optional<ImageLikeWire> icon;
};

using MetadataChild = std::variant<MetadataLabelWire, MetadataLink, MetadataSeparator, TagListWire>;

template <> struct glz::meta<MetadataChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"metadata-label", "metadata-link", "metadata-separator", "tag-list"};
};

struct MetadataModelWire {
  std::vector<MetadataChild> children;
};

using DetailChild = std::variant<MetadataModelWire>;

template <> struct glz::meta<DetailChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"metadata"};
};

struct DetailModelWire {
  std::optional<std::string> markdown;
  std::vector<DetailChild> children;
};

using SingleAPChild = std::variant<ActionPannelModelWire>;

template <> struct glz::meta<SingleAPChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"action-panel"};
};

struct EmptyViewModelWire {
  std::string title;
  std::string description;
  std::optional<ImageLikeWire> icon;
  std::vector<SingleAPChild> children;
};

struct DeferredWire {
  bool mounted = false;
  std::string onMount;
  std::vector<SingleAPChild> children;
};

using ItemActionsChild = std::variant<ActionPannelModelWire, DeferredWire>;

template <> struct glz::meta<ItemActionsChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"action-panel", "deferred"};
};

using ListItemChild = std::variant<ActionPannelModelWire, DetailModelWire, DeferredWire>;

template <> struct glz::meta<ListItemChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"action-panel", "list-item-detail", "deferred"};
};

struct ClipboardContentWire {
  std::optional<std::string> text;
  std::optional<std::string> html;
  std::vector<std::string> urls;
};

struct ListItemViewModelWire {
  std::string id;
  FlexString title;
  FlexString subtitle;
  std::optional<ImageWrappedWire> icon;
  std::vector<AccessoryWire> accessories;
  std::vector<std::string> keywords;
  std::optional<ClipboardContentWire> dragContent;
  std::optional<bool> active;
  std::vector<ListItemChild> children;
};

struct ListSectionModelWire {
  std::string title;
  std::string subtitle;
  std::vector<ListItemViewModelWire> children;
};

using ListWireChild = std::variant<ListItemViewModelWire, ListSectionModelWire, ActionPannelModelWire,
                                   EmptyViewModelWire, DropdownModelWire>;

template <> struct glz::meta<ListWireChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids =
      std::array{"list-item", "list-section", "action-panel", "empty-view", "dropdown"};
};

// Raycast types `filtering` as `boolean | { keepSectionOrder: boolean }`. The
// object form enables filtering; keepSectionOrder is not honored yet.
struct FilteringOptionsWire {
  bool keepSectionOrder = false;
};

static bool resolveFiltering(const std::optional<std::variant<bool, FilteringOptionsWire>> &filtering,
                             bool fallback) {
  if (!filtering) return fallback;
  if (auto *enabled = std::get_if<bool>(&*filtering)) return *enabled;
  return true;
}

struct ListModelWire {
  bool isLoading = false;
  std::optional<std::variant<bool, FilteringOptionsWire>> filtering;
  bool throttle = false;
  bool isShowingDetail = false;
  std::string navigationTitle;
  std::string searchBarPlaceholder;
  std::optional<std::string> onSelectionChange;
  std::optional<std::string> onSearchTextChange;
  std::optional<EventCounted<std::string>> searchText;
  bool paginationHasMore = false;
  std::optional<EventHandler> paginationOnLoadMore;
  std::vector<ListWireChild> children;
};

struct GridItemViewModelWire {
  std::string id;
  std::string title;
  std::string subtitle;
  GridContentWire content;
  std::optional<std::string> tooltip;
  std::vector<std::string> keywords;
  std::optional<ClipboardContentWire> dragContent;
  std::vector<ItemActionsChild> children;
};

struct GridSectionModelWire {
  std::string title;
  std::string subtitle;
  std::optional<double> aspectRatio;
  std::optional<int> columns;
  std::optional<ObjectFit> fit;
  std::optional<GridInset> inset;
  std::vector<GridItemViewModelWire> children;
};

using GridWireChild = std::variant<GridItemViewModelWire, GridSectionModelWire, ActionPannelModelWire,
                                   EmptyViewModelWire, DropdownModelWire>;

template <> struct glz::meta<GridWireChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids =
      std::array{"grid-item", "grid-section", "action-panel", "empty-view", "dropdown"};
};

struct GridModelWire {
  bool isLoading = false;
  std::optional<std::variant<bool, FilteringOptionsWire>> filtering;
  bool throttle = false;
  double aspectRatio = 1.0;
  std::optional<int> columns;
  GridInset inset = GridInset::None;
  ObjectFit fit = ObjectFit::Contain;
  std::string navigationTitle;
  std::string searchBarPlaceholder;
  std::optional<std::string> onSelectionChange;
  std::optional<std::string> onSearchTextChange;
  std::optional<std::string> selectedItemId;
  std::optional<EventCounted<std::string>> searchText;
  bool paginationHasMore = false;
  std::optional<EventHandler> paginationOnLoadMore;
  std::vector<GridWireChild> children;
};

using RootDetailChild = std::variant<MetadataModelWire, ActionPannelModelWire>;

template <> struct glz::meta<RootDetailChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"metadata", "action-panel"};
};

struct RootDetailModelWire {
  bool isLoading = false;
  std::string markdown;
  std::optional<std::string> navigationTitle;
  std::vector<RootDetailChild> children;
};

static std::string takeString(FlexString v) {
  return match(
      v, [](std::string &s) { return std::move(s); }, [](FlexStringObj &o) { return std::move(o.value); });
}

static ColorLike toColorLike(ColorLikeWire w) {
  if (w.raw) {
    auto qs = toQStr(*w.raw);
    if (auto tint = ImageURL::tintForName(qs); tint != SemanticColor::InvalidTint) return tint;
    return qs;
  }
  if (w.dynamic) {
    return DynamicColor{.light = toQStr(w.dynamic->light),
                        .dark = toQStr(w.dynamic->dark),
                        .adjustContrast = w.dynamic->adjustContrast};
  }
  return {};
}

static std::optional<ColorLike> toOptColorLike(std::optional<ColorLikeWire> w) {
  return w ? std::optional(toColorLike(std::move(*w))) : std::nullopt;
}

static std::variant<QString, ThemedIconSource> toImageSource(ImageSourceVariant v) {
  return match(
      v, [](std::string &s) -> std::variant<QString, ThemedIconSource> { return toQStr(s); },
      [](ImageSourceWire &w) -> std::variant<QString, ThemedIconSource> {
        if (w.raw) return toQStr(*w.raw);
        if (w.themed)
          return ThemedIconSource{.light = toQStr(w.themed->light), .dark = toQStr(w.themed->dark)};
        if (w.light)
          return ThemedIconSource{.light = toQStr(*w.light), .dark = w.dark ? toQStr(*w.dark) : QString()};
        return QString();
      });
}

static ImageLikeModel toImageLike(ImageLikeWire v) {
  return match(
      v, [](std::string &s) -> ImageLikeModel { return ExtensionImageModel{.source = toQStr(s)}; },
      [](ImageObjectWire &w) -> ImageLikeModel {
        if (w.source) {
          ExtensionImageModel model;
          model.source = toImageSource(std::move(*w.source));
          if (w.fallback) model.fallback = toImageSource(std::move(*w.fallback));
          if (w.tintColor) model.tintColor = toColorLike(std::move(*w.tintColor));
          if (w.mask) model.mask = *w.mask;
          return model;
        }
        if (w.fileIcon) return ExtensionFileIconModel{.file = *w.fileIcon};
        return InvalidImageModel{};
      });
}

static std::optional<ImageLikeModel> toOptImageLike(std::optional<ImageLikeWire> w) {
  return w ? std::optional(toImageLike(std::move(*w))) : std::nullopt;
}

static ImageURL toImageURL(ImageLikeWire v) { return ImageURL(toImageLike(std::move(v))); }

static std::optional<ImageURL> toOptImageURL(std::optional<ImageLikeWire> w) {
  return w ? std::optional(toImageURL(std::move(*w))) : std::nullopt;
}

static ImageLikeModel toImageWrapped(ImageWrappedWire v) {
  return match(
      v, [](std::string &s) -> ImageLikeModel { return ExtensionImageModel{.source = toQStr(s)}; },
      [](ImageWrappedObjWire &w) -> ImageLikeModel {
        if (w.value && !w.source && !w.fileIcon) return toImageLike(std::move(*w.value));
        if (w.source) {
          ExtensionImageModel model;
          model.source = toImageSource(std::move(*w.source));
          if (w.fallback) model.fallback = toImageSource(std::move(*w.fallback));
          if (w.tintColor) model.tintColor = toColorLike(std::move(*w.tintColor));
          if (w.mask) model.mask = *w.mask;
          return model;
        }
        if (w.fileIcon) return ExtensionFileIconModel{.file = *w.fileIcon};
        return InvalidImageModel{};
      });
}

static GridItemViewModel::Content toGridContent(GridContentWire v, std::optional<std::string> &tooltip) {
  return match(
      v,
      [](std::string &s) -> GridItemViewModel::Content { return ExtensionImageModel{.source = toQStr(s)}; },
      [&tooltip](GridContentObjWire &w) -> GridItemViewModel::Content {
        if (w.tooltip) tooltip = std::move(*w.tooltip);
        if (w.color) return toColorLike(std::move(*w.color));
        if (w.value) return toImageLike(std::move(*w.value));
        if (w.source) {
          ExtensionImageModel model;
          model.source = toImageSource(std::move(*w.source));
          if (w.fallback) model.fallback = toImageSource(std::move(*w.fallback));
          if (w.tintColor) model.tintColor = toColorLike(std::move(*w.tintColor));
          if (w.mask) model.mask = *w.mask;
          return model;
        }
        if (w.fileIcon) return ExtensionFileIconModel{.file = *w.fileIcon};
        return InvalidImageModel{};
      });
}

static AccessoryModel toAccessoryModel(AccessoryWire w) {
  AccessoryModel m;
  m.icon = toOptImageLike(std::move(w.icon));
  if (w.tooltip) m.tooltip = std::move(*w.tooltip);

  auto unpackFlexText = [](FlexText &ft) -> std::pair<std::string, std::optional<ColorLike>> {
    return match(
        ft,
        [](std::string &s) -> std::pair<std::string, std::optional<ColorLike>> {
          return {std::move(s), std::nullopt};
        },
        [](FlexTextObj &o) -> std::pair<std::string, std::optional<ColorLike>> {
          return {std::move(o.value), toOptColorLike(std::move(o.color))};
        });
  };

  if (w.tag) {
    auto [val, color] = unpackFlexText(*w.tag);
    m.data = AccessoryModel::Tag{.color = std::move(color), .value = std::move(val)};
  } else if (w.text) {
    auto [val, color] = unpackFlexText(*w.text);
    m.data = AccessoryModel::Text{.color = std::move(color), .value = std::move(val)};
  }
  return m;
}

static const std::unordered_map<std::string, Keybind> NAMED_SHORTCUTS = {
    {"copy", Keybind::CopyAction},
    {"copy-deeplink", Keybind::CopyAction},
    {"copy-name", Keybind::CopyNameAction},
    {"copy-path", Keybind::CopyPathAction},
    {"save", Keybind::SaveAction},
    {"duplicate", Keybind::DuplicateAction},
    {"edit", Keybind::EditAction},
    {"move-down", Keybind::MoveDownAction},
    {"move-up", Keybind::MoveUpAction},
    {"new", Keybind::NewAction},
    {"open", Keybind::OpenAction},
    {"open-with", Keybind::OpenAction},
    {"pin", Keybind::PinAction},
    {"refresh", Keybind::RefreshAction},
    {"remove", Keybind::RemoveAction},
    {"remove-all", Keybind::DangerousRemoveAction},
};

static Keyboard::Shortcut toShortcut(ShortcutWire w) {
  return match(
      w,
      [](std::string &s) -> Keyboard::Shortcut {
        if (auto found = NAMED_SHORTCUTS.find(s); found != NAMED_SHORTCUTS.end()) return found->second;
        return Keyboard::Shortcut::fromString(toQStr(s));
      },
      [](ShortcutObjWire &o) -> Keyboard::Shortcut {
        auto k = Keyboard::keyFromString(toQStr(o.key));
        if (!k) return {};
        Qt::KeyboardModifiers mods{};
        for (const auto &m : o.modifiers) {
          auto mod = Keyboard::modifierFromString(toQStr(m));
          if (mod) mods.setFlag(*mod);
        }
        return Keyboard::Shortcut(*k, mods);
      });
}

static std::optional<Keyboard::Shortcut> toOptShortcut(std::optional<ShortcutWire> w) {
  return w ? std::optional(toShortcut(std::move(*w))) : std::nullopt;
}

static ActionModel toActionModel(ActionModelWire w) {
  ActionModel m;
  m.title = std::move(w.title);
  m.onAction = std::move(w.onAction);
  m.onSubmit = std::move(w.onSubmit);
  m.icon = toOptImageLike(std::move(w.icon));
  m.shortcut = toOptShortcut(std::move(w.shortcut));
  m.type = std::move(w.type);
  if (!w.quicklink.str.empty()) {
    auto doc =
        QJsonDocument::fromJson(QByteArray::fromRawData(w.quicklink.str.data(), w.quicklink.str.size()));
    m.quicklink = doc.object();
  }
  m.stableId = std::move(w.stableId);
  return m;
}

static ActionPannelSectionModel toActionPannelSection(ActionPannelSectionModelWire w);
static ActionPannelSubmenuModel toActionPannelSubmenu(ActionPannelSubmenuModelWire w);

static ActionPannelSectionModel toActionPannelSection(ActionPannelSectionModelWire w) {
  ActionPannelSectionModel m;
  m.title = std::move(w.title);
  m.items.reserve(w.children.size());
  for (auto &child : w.children) {
    if (!child) continue;
    match(
        std::move(child->v), [&](ActionModelWire c) { m.items.emplace_back(toActionModel(std::move(c))); },
        [&](ActionPannelSubmenuModelWire c) {
          m.items.emplace_back(
              std::make_shared<ActionPannelSubmenuModel>(toActionPannelSubmenu(std::move(c))));
        },
        [&](ActionPannelSectionModelWire) {});
  }
  return m;
}

static ActionPannelSubmenuModel toActionPannelSubmenu(ActionPannelSubmenuModelWire w) {
  ActionPannelSubmenuModel m;
  m.title = std::move(w.title);
  m.icon = toOptImageLike(std::move(w.icon));
  m.shortcut = toOptShortcut(std::move(w.shortcut));
  m.autoFocus = w.autoFocus;
  m.filtering = std::move(w.filtering);
  m.isLoading = w.isLoading;
  m.throttle = w.throttle;
  m.onOpen = std::move(w.onOpen);
  m.onSearchTextChange = std::move(w.onSearchTextChange);
  m.stableId = std::move(w.stableId);
  m.children.reserve(w.children.size());
  for (auto &child : w.children) {
    if (!child) continue;
    match(
        std::move(child->v),
        [&](ActionPannelSectionModelWire c) {
          m.children.emplace_back(
              std::make_shared<ActionPannelSectionModel>(toActionPannelSection(std::move(c))));
        },
        [&](ActionModelWire c) { m.children.emplace_back(toActionModel(std::move(c))); },
        [&](ActionPannelSubmenuModelWire c) {
          m.children.emplace_back(
              std::make_shared<ActionPannelSubmenuModel>(toActionPannelSubmenu(std::move(c))));
        });
  }
  return m;
}

static ActionPannelModel toActionPannelModel(ActionPannelModelWire w) {
  ActionPannelModel m;
  m.title = std::move(w.title);
  m.stableId = std::move(w.stableId);
  m.children.reserve(w.children.size());
  for (auto &child : w.children) {
    match(
        std::move(child.v), [&](ActionModelWire c) { m.children.emplace_back(toActionModel(std::move(c))); },
        [&](ActionPannelSectionModelWire c) {
          m.children.emplace_back(
              std::make_shared<ActionPannelSectionModel>(toActionPannelSection(std::move(c))));
        },
        [&](ActionPannelSubmenuModelWire c) {
          m.children.emplace_back(
              std::make_shared<ActionPannelSubmenuModel>(toActionPannelSubmenu(std::move(c))));
        });
  }
  return m;
}

static DropdownModel::Item toDropdownItem(DropdownItemWire w) {
  return {.title = std::move(w.title),
          .value = std::move(w.value),
          .icon = toOptImageLike(std::move(w.icon)),
          .keywords = std::move(w.keywords)};
}

static DropdownModel::Section toDropdownSection(DropdownSectionWire w) {
  DropdownModel::Section m;
  m.title = std::move(w.title);
  m.items.reserve(w.children.size());
  for (auto &c : w.children)
    m.items.emplace_back(toDropdownItem(std::move(c)));
  return m;
}

static DropdownModel toDropdownModel(DropdownModelWire w) {
  DropdownModel m;
  m.tooltip = std::move(w.tooltip);
  m.defaultValue = std::move(w.defaultValue);
  m.id = std::move(w.id);
  m.onChange = std::move(w.onChange);
  m.onSearchTextChange = std::move(w.onSearchTextChange);
  m.placeholder = std::move(w.placeholder);
  m.value = std::move(w.value);
  m.storeValue = w.storeValue;
  m.throttle = w.throttle;
  m.filtering.enabled = w.filtering.value_or(true);
  m.isLoading = w.isLoading;
  m.children.reserve(w.children.size());
  for (auto &child : w.children) {
    match(
        child, [&](DropdownItemWire &c) { m.children.emplace_back(toDropdownItem(std::move(c))); },
        [&](DropdownSectionWire &c) { m.children.emplace_back(toDropdownSection(std::move(c))); });
  }
  return m;
}

static TagItemModel toTagItem(TagItemWire w) {
  return {.text = std::move(w.text),
          .icon = toOptImageLike(std::move(w.icon)),
          .color = toOptColorLike(std::move(w.color)),
          .onAction = std::move(w.onAction)};
}

static TagListModel toTagList(TagListWire w) {
  TagListModel m;
  m.title = std::move(w.title);
  m.items.reserve(w.children.size());
  for (auto &c : w.children)
    m.items.emplace_back(toTagItem(std::move(c)));
  return m;
}

static MetadataLabel toMetadataLabel(MetadataLabelWire w) {
  MetadataLabel m;
  m.title = std::move(w.title);
  m.icon = toOptImageURL(std::move(w.icon));
  match(
      w.text, [&](std::string &s) { m.text = std::move(s); },
      [&](FlexTextObj &o) {
        m.text = std::move(o.value);
        m.color = toOptColorLike(std::move(o.color));
      });
  return m;
}

static MetadataModel toMetadataModel(MetadataModelWire w) {
  MetadataModel m;
  m.children.reserve(w.children.size());
  for (auto &child : w.children) {
    match(
        child, [&](MetadataLabelWire &c) { m.children.emplace_back(toMetadataLabel(std::move(c))); },
        [&](TagListWire &c) { m.children.emplace_back(toTagList(std::move(c))); },
        [&](auto &c) { m.children.emplace_back(std::move(c)); });
  }
  return m;
}

static DetailModel toDetailModel(DetailModelWire w) {
  DetailModel m;
  m.markdown = std::move(w.markdown);
  for (auto &child : w.children) {
    if (auto *mw = std::get_if<MetadataModelWire>(&child)) m.metadata = toMetadataModel(std::move(*mw));
  }
  return m;
}

static EmptyViewModel toEmptyViewModel(EmptyViewModelWire w) {
  EmptyViewModel m;
  m.title = std::move(w.title);
  m.description = std::move(w.description);
  m.icon = toOptImageLike(std::move(w.icon));
  for (auto &child : w.children) {
    if (auto *ap = std::get_if<ActionPannelModelWire>(&child))
      m.actions = toActionPannelModel(std::move(*ap));
  }
  return m;
}

static std::optional<Clipboard::Content> toClipboardContent(std::optional<ClipboardContentWire> wire) {
  if (!wire) return std::nullopt;
  if (wire->html) {
    return Clipboard::Html{QString::fromStdString(std::move(*wire->html)),
                           wire->text ? std::optional(QString::fromStdString(std::move(*wire->text)))
                                      : std::nullopt};
  }
  if (!wire->urls.empty()) {
    std::vector<QUrl> urls;
    urls.reserve(wire->urls.size());
    for (auto &url : wire->urls)
      urls.emplace_back(QString::fromStdString(std::move(url)));
    return Clipboard::Urls{std::move(urls)};
  }
  if (wire->text) return Clipboard::Text{QString::fromStdString(std::move(*wire->text))};
  return std::nullopt;
}

static void takeDeferredActions(DeferredWire &w, std::optional<DeferredActions> &deferred,
                                std::optional<ActionPannelModel> &panel) {
  deferred = DeferredActions{.handler = std::move(w.onMount), .mounted = w.mounted};
  for (auto &child : w.children) {
    panel = toActionPannelModel(std::move(std::get<ActionPannelModelWire>(child)));
  }
}

static ListItemViewModel toListItemViewModel(ListItemViewModelWire w) {
  ListItemViewModel m;
  m.changed = true;
  m.id = std::move(w.id);
  m.title = takeString(std::move(w.title));
  m.subtitle = takeString(std::move(w.subtitle));
  m.active = w.active.value_or(false);
  m.icon = w.icon ? std::optional(toImageWrapped(std::move(*w.icon))) : std::nullopt;
  m.accessories.reserve(w.accessories.size());
  for (auto &a : w.accessories)
    m.accessories.emplace_back(toAccessoryModel(std::move(a)));
  m.keywords = std::move(w.keywords);
  m.dragContent = toClipboardContent(std::move(w.dragContent));
  for (auto &child : w.children) {
    match(
        child, [&](ActionPannelModelWire &c) { m.actionPannel = toActionPannelModel(std::move(c)); },
        [&](DetailModelWire &c) { m.detail = toDetailModel(std::move(c)); },
        [&](DeferredWire &c) { takeDeferredActions(c, m.deferredActions, m.actionPannel); });
  }
  return m;
}

static ListSectionModel toListSectionModel(ListSectionModelWire w) {
  ListSectionModel m;
  m.title = std::move(w.title);
  m.subtitle = std::move(w.subtitle);
  m.children.reserve(w.children.size());
  for (auto &child : w.children) {
    m.children.emplace_back(std::make_shared<const ListItemViewModel>(toListItemViewModel(std::move(child))));
  }
  return m;
}

static void addListChild(ListModel &m, ListWireChild &child) {
  match(
      child,
      [&](ListItemViewModelWire &c) {
        m.items.emplace_back(std::make_shared<const ListItemViewModel>(toListItemViewModel(std::move(c))));
      },
      [&](ListSectionModelWire &c) { m.items.emplace_back(toListSectionModel(std::move(c))); },
      [&](ActionPannelModelWire &c) { m.actions = toActionPannelModel(std::move(c)); },
      [&](EmptyViewModelWire &c) { m.emptyView = toEmptyViewModel(std::move(c)); },
      [&](DropdownModelWire &c) { m.searchBarAccessory = toDropdownModel(std::move(c)); });
}

static ListModel toListModel(ListModelWire &w) {
  ListModel m;
  m.dirty = true;
  m.isLoading = w.isLoading;
  m.filtering = resolveFiltering(w.filtering, !w.onSearchTextChange.has_value());
  m.throttle = w.throttle;
  m.isShowingDetail = w.isShowingDetail;
  m.navigationTitle = std::move(w.navigationTitle);
  m.searchPlaceholderText = std::move(w.searchBarPlaceholder);
  m.onSelectionChanged = std::move(w.onSelectionChange);
  m.onSearchTextChange = std::move(w.onSearchTextChange);
  m.searchText = std::move(w.searchText);

  if (auto handler = w.paginationOnLoadMore) {
    m.pagination = PaginationModel{.onLoadMore = handler.value(), .hasMore = w.paginationHasMore};
  }

  m.items.reserve(w.children.size());
  for (auto &child : w.children) {
    addListChild(m, child);
  }

  return m;
}

static GridItemViewModel toGridItemViewModel(GridItemViewModelWire w) {
  GridItemViewModel m;
  m.id = std::move(w.id);
  m.title = std::move(w.title);
  m.subtitle = std::move(w.subtitle);
  m.tooltip = std::move(w.tooltip);
  m.content = toGridContent(std::move(w.content), m.tooltip);
  m.keywords = std::move(w.keywords);
  m.dragContent = toClipboardContent(std::move(w.dragContent));
  for (auto &child : w.children) {
    match(
        child, [&](ActionPannelModelWire &c) { m.actionPannel = toActionPannelModel(std::move(c)); },
        [&](DeferredWire &c) { takeDeferredActions(c, m.deferredActions, m.actionPannel); });
  }
  return m;
}

static GridSectionModel toGridSectionModel(GridSectionModelWire w) {
  GridSectionModel m;
  m.title = std::move(w.title);
  m.subtitle = std::move(w.subtitle);
  m.aspectRatio = w.aspectRatio;
  m.columns = w.columns;
  m.fit = w.fit;
  m.inset = w.inset;
  m.children.reserve(w.children.size());
  for (auto &child : w.children) {
    m.children.emplace_back(std::make_shared<const GridItemViewModel>(toGridItemViewModel(std::move(child))));
  }
  return m;
}

static void addGridChild(GridModel &m, GridWireChild &child) {
  match(
      child,
      [&](GridItemViewModelWire &c) {
        m.items.emplace_back(std::make_shared<const GridItemViewModel>(toGridItemViewModel(std::move(c))));
      },
      [&](GridSectionModelWire &c) { m.items.emplace_back(toGridSectionModel(std::move(c))); },
      [&](ActionPannelModelWire &c) { m.actions = toActionPannelModel(std::move(c)); },
      [&](EmptyViewModelWire &c) { m.emptyView = toEmptyViewModel(std::move(c)); },
      [&](DropdownModelWire &c) { m.searchBarAccessory = toDropdownModel(std::move(c)); });
}

static GridModel toGridModel(GridModelWire &w) {
  GridModel m;
  m.dirty = true;
  m.isLoading = w.isLoading;
  m.filtering = resolveFiltering(w.filtering, !w.onSearchTextChange.has_value());
  m.throttle = w.throttle;
  m.aspectRatio = w.aspectRatio;
  m.columns = w.columns;
  m.inset = w.inset;
  m.fit = w.fit;
  m.navigationTitle = std::move(w.navigationTitle);
  m.searchPlaceholderText = std::move(w.searchBarPlaceholder);
  m.onSelectionChanged = std::move(w.onSelectionChange);
  m.onSearchTextChange = std::move(w.onSearchTextChange);
  m.selectedItemId = std::move(w.selectedItemId);
  m.searchText = std::move(w.searchText);

  if (auto handler = w.paginationOnLoadMore) {
    m.pagination = PaginationModel{.onLoadMore = handler.value(), .hasMore = w.paginationHasMore};
  }

  m.items.reserve(w.children.size());
  for (auto &child : w.children) {
    addGridChild(m, child);
  }

  return m;
}

static RootDetailModel toRootDetailModel(RootDetailModelWire &w) {
  RootDetailModel m;
  m.isLoading = w.isLoading;
  m.markdown = std::move(w.markdown);
  m.navigationTitle = std::move(w.navigationTitle);

  for (auto &child : w.children) {
    match(
        child, [&](MetadataModelWire &c) { m.metadata = toMetadataModel(std::move(c)); },
        [&](ActionPannelModelWire &c) { m.actions = toActionPannelModel(std::move(c)); });
  }

  return m;
}

struct FormFieldValue {
  std::optional<EventCounted<QJsonValue>> val;
};

namespace glz {
template <> struct from<JSON, FormFieldValue> {
  template <auto Opts, auto... Extra>
  static void op(FormFieldValue &value, is_context auto &&ctx, auto &&it, auto &&end) {
    generic g;
    parse<JSON>::op<Opts>(g, ctx, it, end);
    if (bool(ctx.error)) [[unlikely]]
      return;
    if (g.is_object()) {
      auto &obj = g.get_object();
      if (auto ecIt = obj.find("eventCount"); ecIt != obj.end() && ecIt->second.is_number()) {
        QJsonValue inner;
        if (auto vIt = obj.find("value"); vIt != obj.end()) inner = glazeToQJsonValue(vIt->second);
        value.val = EventCounted<QJsonValue>{inner, static_cast<uint32_t>(ecIt->second.get_number())};
        return;
      }
    }
    value.val = EventCounted<QJsonValue>{glazeToQJsonValue(g), EVENT_COUNT_UNTRACKED};
  }
};
} // namespace glz

// clang-format off
#define FIELD_BASE_WIRE_MEMBERS                     \
  std::string id;                                   \
  bool autoFocus = false;                           \
  std::optional<std::string> error;                 \
  std::optional<std::string> info;                  \
  std::optional<std::string> onBlur;                \
  std::optional<std::string> onChange;               \
  std::optional<std::string> onFocus;               \
  std::optional<std::string> title;                 \
  bool storeValue = true;                           \
  FormFieldValue value;                             \
  std::optional<glz::generic> defaultValue;

// clang-format on

template <typename T> static FormModel::FieldBase toFieldBase(T &w) {
  FormModel::FieldBase b;
  b.id = std::move(w.id);
  b.autoFocus = w.autoFocus;
  b.error = std::move(w.error);
  b.info = std::move(w.info);
  b.onBlur = std::move(w.onBlur);
  b.onChange = std::move(w.onChange);
  b.onFocus = std::move(w.onFocus);
  b.title = std::move(w.title);
  b.storeValue = w.storeValue;
  b.value = std::move(w.value.val);
  if (w.defaultValue) b.defaultValue = glazeToQJsonValue(*w.defaultValue);
  return b;
}

struct FormTextFieldWire {
  FIELD_BASE_WIRE_MEMBERS
  std::optional<std::string> placeholder;
};

struct FormPasswordFieldWire {
  FIELD_BASE_WIRE_MEMBERS
  std::optional<std::string> placeholder;
};

struct FormCheckboxFieldWire {
  FIELD_BASE_WIRE_MEMBERS
  std::optional<std::string> label;
};

struct FormDropdownFieldWire {
  FIELD_BASE_WIRE_MEMBERS
  std::optional<std::string> onSearchTextChange;
  std::optional<std::string> placeholder;
  std::optional<std::string> tooltip;
  bool isLoading = false;
  bool throttle = false;
  std::optional<bool> filtering;
  std::vector<DropdownChildWire> children;
};

struct FormTextAreaFieldWire {
  FIELD_BASE_WIRE_MEMBERS
  std::optional<std::string> placeholder;
};

struct FormFilePickerFieldWire {
  FIELD_BASE_WIRE_MEMBERS
  bool allowMultipleSelection = false;
  bool canChooseDirectories = false;
  bool canChooseFiles = true;
  bool showHiddenFiles = false;
};

struct FormDatePickerFieldWire {
  FIELD_BASE_WIRE_MEMBERS
  std::optional<std::string> min;
  std::optional<std::string> max;
  std::optional<std::string> type;
};

struct FormSeparatorWire {};

struct FormDescriptionWire {
  std::string text;
  std::optional<std::string> title;
};

struct FormLinkAccessoryWire {
  std::string text;
  std::string target;
};

struct FormTagPickerFieldWire {
  FIELD_BASE_WIRE_MEMBERS
};

using FormChild =
    std::variant<FormTextFieldWire, FormPasswordFieldWire, FormCheckboxFieldWire, FormDropdownFieldWire,
                 FormTextAreaFieldWire, FormFilePickerFieldWire, FormDatePickerFieldWire, FormSeparatorWire,
                 FormDescriptionWire, FormLinkAccessoryWire, ActionPannelModelWire, FormTagPickerFieldWire>;

template <> struct glz::meta<FormChild> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids =
      std::array{"text-field",       "password-field",    "checkbox-field",    "dropdown-field",
                 "text-area-field",  "file-picker-field", "date-picker-field", "separator",
                 "form-description", "link-accessory",    "action-panel",      "tag-picker-field"};
};

struct FormModelWire {
  bool isLoading = false;
  bool enableDrafts = false;
  std::optional<std::string> navigationTitle;
  std::vector<FormChild> children;
};

static FormModel toFormModel(FormModelWire &w) {
  FormModel m;
  m.isLoading = w.isLoading;
  m.enableDrafts = w.enableDrafts;
  m.navigationTitle = std::move(w.navigationTitle);
  m.items.reserve(w.children.size());

  for (auto &child : w.children) {
    match(
        child,
        [&](FormTextFieldWire &c) {
          m.items.emplace_back(
              FormModel::Field{FormModel::TextField{toFieldBase(c), std::move(c.placeholder)}});
        },
        [&](FormPasswordFieldWire &c) {
          m.items.emplace_back(
              FormModel::Field{FormModel::PasswordField{toFieldBase(c), std::move(c.placeholder)}});
        },
        [&](FormCheckboxFieldWire &c) {
          m.items.emplace_back(
              FormModel::Field{FormModel::CheckboxField{toFieldBase(c), std::move(c.label)}});
        },
        [&](FormDropdownFieldWire &c) {
          FormModel::DropdownField f;
          f.base = toFieldBase(c);
          f.onSearchTextChange = std::move(c.onSearchTextChange);
          f.placeholder = std::move(c.placeholder);
          f.tooltip = std::move(c.tooltip);
          f.isLoading = c.isLoading;
          f.throttle = c.throttle;
          f.filtering = c.filtering.value_or(!f.onSearchTextChange.has_value());
          f.items.reserve(c.children.size());
          for (auto &dc : c.children) {
            match(
                dc, [&](DropdownItemWire &v) { f.items.emplace_back(toDropdownItem(std::move(v))); },
                [&](DropdownSectionWire &v) { f.items.emplace_back(toDropdownSection(std::move(v))); });
          }
          m.items.emplace_back(FormModel::Field{std::move(f)});
        },
        [&](FormTextAreaFieldWire &c) {
          m.items.emplace_back(
              FormModel::Field{FormModel::TextAreaField{toFieldBase(c), std::move(c.placeholder)}});
        },
        [&](FormFilePickerFieldWire &c) {
          FormModel::FilePickerField f;
          f.base = toFieldBase(c);
          f.allowMultipleSelection = c.allowMultipleSelection;
          f.canChooseDirectories = c.canChooseDirectories;
          f.canChooseFiles = c.canChooseFiles;
          f.showHiddenFiles = c.showHiddenFiles;
          m.items.emplace_back(FormModel::Field{std::move(f)});
        },
        [&](FormDatePickerFieldWire &c) {
          FormModel::DatePickerField f;
          f.base = toFieldBase(c);
          f.min = std::move(c.min);
          f.max = std::move(c.max);
          f.type = std::move(c.type);
          m.items.emplace_back(FormModel::Field{std::move(f)});
        },
        [&](FormSeparatorWire &) { m.items.emplace_back(FormModel::Separator{}); },
        [&](FormDescriptionWire &c) {
          FormModel::Description desc;
          desc.text = std::move(c.text);
          desc.title = std::move(c.title);
          m.items.emplace_back(std::move(desc));
        },
        [&](FormLinkAccessoryWire &c) {
          FormModel::LinkAccessoryModel link;
          link.text = std::move(c.text);
          link.target = std::move(c.target);
          m.searchBarAccessory = std::move(link);
        },
        [&](ActionPannelModelWire &c) { m.actions = toActionPannelModel(std::move(c)); },
        [&](FormTagPickerFieldWire &) {});
  }

  return m;
}

struct WidgetTextObjWire {
  std::string value;
  std::optional<ColorLikeWire> color;
};

using WidgetTextWire = std::variant<std::string, WidgetTextObjWire>;

struct WidgetAccessoryWire {
  std::optional<WidgetTextObjWire> text;
  std::optional<ImageLikeWire> icon;
  std::optional<std::string> tooltip;
};

struct WidgetItemWire {
  std::optional<std::string> id;
  std::optional<std::string> title;
  std::optional<WidgetTextWire> subtitle;
  std::optional<ImageLikeWire> icon;
  std::optional<std::string> iconTooltip;
  std::vector<WidgetAccessoryWire> accessories;
  std::optional<std::vector<std::optional<double>>> points;
  std::optional<std::vector<std::tuple<double, std::optional<double>>>> timedPoints;
  std::optional<double> min;
  std::optional<double> max;
  std::optional<double> referenceLine;
  std::optional<double> start;
  std::optional<double> end;
  std::optional<double> fraction;
  std::optional<std::string> value;
  bool isStale = false;
  std::optional<std::string> tooltip;
  std::optional<ColorLikeWire> color;
  std::vector<SingleAPChild> children;
};

struct WidgetEmptyStateWire {
  std::optional<std::string> title;
  std::optional<std::string> subtitle;
};

struct WidgetMediaWire {
  std::optional<std::string> title;
  std::optional<double> position;
  std::optional<double> observedAt;
  std::optional<bool> isPlaying;
  std::optional<std::string> artist;
  std::optional<ImageLikeWire> artwork;
  std::optional<double> duration;
  std::optional<ImageLikeWire> appIcon;
};

struct WidgetWire {
  std::string kind;
  std::optional<bool> isLoading;
  std::optional<std::string> variant;
  std::optional<std::string> layout;
  std::optional<std::string> title;
  std::optional<std::string> subtitle;
  std::optional<WidgetMediaWire> media;
  std::optional<double> endsAt;
  std::optional<double> startedAt;
  std::optional<double> duration;
  std::optional<double> pausedAt;
  std::optional<ColorLikeWire> color;
  std::optional<std::string> onTogglePlayback;
  std::optional<std::string> onNext;
  std::optional<std::string> onPrevious;
};

// NOLINTBEGIN(readability-identifier-naming)
template <> struct glz::meta<WidgetWire> {
  static constexpr std::string_view rename_key(std::string_view key) {
    return key == "kind" ? "template" : key;
  }
};
// NOLINTEND(readability-identifier-naming)

namespace widget_parsing {

constexpr auto TEMPLATES = std::to_array<std::pair<std::string_view, WidgetTemplate>>({
    {"charts", WidgetTemplate::Charts},
    {"gauges", WidgetTemplate::Gauges},
    {"list", WidgetTemplate::List},
    {"media", WidgetTemplate::Media},
    {"stats", WidgetTemplate::Stats},
    {"status", WidgetTemplate::Status},
    {"timer", WidgetTemplate::Timer},
});

constexpr std::string_view templateName(WidgetTemplate kind) {
  for (const auto &[name, value] : TEMPLATES) {
    if (value == kind) return name;
  }
  return {};
}

QString componentName(WidgetTemplate kind) {
  auto name = QString::fromLatin1(templateName(kind));
  if (!name.isEmpty()) name.front() = name.front().toUpper();
  return QStringLiteral("Widget.%1").arg(name);
}

std::optional<WidgetTextModel> toText(std::optional<WidgetTextWire> wire) {
  if (!wire) return std::nullopt;
  return match(
      *wire, [](std::string &s) { return WidgetTextModel{.value = toQStr(s)}; },
      [](WidgetTextObjWire &o) {
        return WidgetTextModel{.value = toQStr(o.value), .color = toOptColorLike(std::move(o.color))};
      });
}

WidgetAccessoryModel toAccessory(WidgetAccessoryWire wire) {
  WidgetAccessoryModel m;
  if (wire.text)
    m.text = WidgetTextModel{
        .value = toQStr(wire.text->value),
        .color = toOptColorLike(std::move(wire.text->color)),
    };
  m.icon = toOptImageLike(std::move(wire.icon));
  m.tooltip = wire.tooltip.transform(toQStr);
  return m;
}

std::expected<WidgetItemModel, QString> toItem(WidgetItemWire wire, WidgetTemplate kind) {
  const auto item = QStringLiteral("%1.Item").arg(componentName(kind));
  if (!wire.title) return std::unexpected(QStringLiteral("%1 is missing the required title prop").arg(item));
  if (kind == WidgetTemplate::Stats && !wire.value)
    return std::unexpected(QStringLiteral("%1 is missing the required value prop").arg(item));
  if (kind == WidgetTemplate::Charts && !wire.points && !wire.timedPoints)
    return std::unexpected(QStringLiteral("%1 is missing the required points prop").arg(item));

  WidgetItemModel m;
  m.id = wire.id.transform(toQStr);
  m.title = toQStr(*wire.title);
  m.subtitle = toText(std::move(wire.subtitle));
  m.icon = toOptImageLike(std::move(wire.icon));
  m.iconTooltip = wire.iconTooltip.transform(toQStr);
  m.accessories.reserve(wire.accessories.size());
  for (auto &accessory : wire.accessories)
    m.accessories.emplace_back(toAccessory(std::move(accessory)));
  if (wire.points) m.points = std::move(*wire.points);
  if (wire.timedPoints) {
    m.timedPoints.reserve(wire.timedPoints->size());
    for (const auto &[time, value] : *wire.timedPoints)
      m.timedPoints.emplace_back(time, value);
  }
  m.min = wire.min;
  m.max = wire.max;
  m.referenceLine = wire.referenceLine;
  m.start = wire.start;
  m.end = wire.end;
  m.fraction = wire.fraction;
  m.value = wire.value.transform(toQStr);
  m.isStale = wire.isStale;
  m.tooltip = wire.tooltip.transform(toQStr);
  m.color = toOptColorLike(std::move(wire.color));

  for (auto &child : wire.children) {
    match(child, [&](ActionPannelModelWire &panel) { m.actions = toActionPannelModel(std::move(panel)); });
  }

  if (m.actions && !m.id) {
    return std::unexpected(QStringLiteral("%1 \"%2\" has actions but no id").arg(item, m.title));
  }

  return m;
}

template <typename Children> std::optional<QString> findUnsupportedAction(const Children &children) {
  for (const auto &child : children) {
    auto found = std::visit(
        [](const auto &item) -> std::optional<QString> {
          using T = std::decay_t<decltype(item)>;
          if constexpr (std::is_same_v<T, ActionModel>) {
            if (item.onSubmit) return QStringLiteral("Action.SubmitForm");
            return std::nullopt;
          } else if constexpr (std::is_same_v<T, ActionPannelSectionPtr>) {
            return findUnsupportedAction(item->items);
          } else {
            return findUnsupportedAction(item->children);
          }
        },
        child);
    if (found) return found;
  }
  return std::nullopt;
}

std::optional<QString> unsupportedAction(const ActionPannelModel &panel) {
  return findUnsupportedAction(panel.children);
}

std::expected<WidgetModel, QString> toWidget(WidgetWire wire) {
  const auto kind =
      std::ranges::find(TEMPLATES, std::string_view{wire.kind}, [](const auto &p) { return p.first; });
  if (kind == TEMPLATES.end())
    return std::unexpected(QStringLiteral("Unknown widget template \"%1\"").arg(toQStr(wire.kind)));

  WidgetModel m;
  m.kind = kind->second;
  const auto name = componentName(m.kind);

  if (!wire.isLoading)
    return std::unexpected(QStringLiteral("%1 is missing the required isLoading prop").arg(name));
  m.isLoading = *wire.isLoading;

  if ((m.kind == WidgetTemplate::Status || m.kind == WidgetTemplate::Timer) && !wire.title)
    return std::unexpected(QStringLiteral("%1 is missing the required title prop").arg(name));

  if (m.kind == WidgetTemplate::Gauges) m.variant = toQStr(wire.variant.value_or("ring"));
  if (m.kind == WidgetTemplate::List) m.variant = toQStr(wire.layout.value_or("tiles"));
  m.title = toQStr(wire.title.value_or(""));
  m.subtitle = wire.subtitle.transform(toQStr);
  m.endsAt = wire.endsAt;
  m.startedAt = wire.startedAt;
  m.duration = wire.duration;
  m.pausedAt = wire.pausedAt;
  m.color = toOptColorLike(std::move(wire.color));
  m.onTogglePlayback = wire.onTogglePlayback.transform(toQStr);
  m.onNext = wire.onNext.transform(toQStr);
  m.onPrevious = wire.onPrevious.transform(toQStr);

  if (wire.media) {
    auto &media = *wire.media;
    if (!media.title || !media.position || !media.observedAt || !media.isPlaying)
      return std::unexpected(
          QStringLiteral("%1 media is missing one of its required title, position, observedAt and isPlaying")
              .arg(name));
    m.media = WidgetMediaModel{
        .title = toQStr(*media.title),
        .position = std::max(0.0, *media.position),
        .observedAt = *media.observedAt,
        .isPlaying = *media.isPlaying,
        .artist = media.artist.transform(toQStr),
        .artwork = toOptImageLike(std::move(media.artwork)),
        .duration = media.duration,
        .appIcon = toOptImageLike(std::move(media.appIcon)),
    };
  }

  return m;
}

} // namespace widget_parsing

using RootWireModel = std::variant<ListModelWire, GridModelWire, RootDetailModelWire, FormModelWire>;

template <> struct glz::meta<RootWireModel> {
  static constexpr std::string_view tag = TAG;
  static constexpr auto ids = std::array{"list", "grid", "detail", "form"};
};

namespace {

/**
 * Builds the model of a view from the node table. An item is only parsed when nothing was made of its
 * subtree yet: the result stays on its node until the extension changes something below it.
 */
class ViewParser {
public:
  explicit ViewParser(RenderTree &tree) : m_tree(tree) {}

  bool failed() const { return m_failed; }

  RenderModel view(const RenderTree::Node &root) {
    const auto type = nodeType(root);

    if (type == "list") return list(root);
    if (type == "widget") return widget(root);
    if (type == "grid") return grid(root);

    auto wire = read<RootWireModel>(root, Extent::Whole);
    return match(
        wire, [](ListModelWire &w) -> RenderModel { return toListModel(w); },
        [](GridModelWire &w) -> RenderModel { return toGridModel(w); },
        [](RootDetailModelWire &w) -> RenderModel { return toRootDetailModel(w); },
        [](FormModelWire &w) -> RenderModel { return toFormModel(w); });
  }

private:
  enum class Extent : std::uint8_t { Own, Whole };

  // nodes are serialized with their type first
  static std::string_view nodeType(const RenderTree::Node &node) {
    static constexpr std::string_view PREFIX = R"({"$t":")";
    const std::string_view props = node.props;
    if (!props.starts_with(PREFIX)) return {};

    const auto end = props.find('"', PREFIX.size());
    return end == std::string_view::npos ? std::string_view{}
                                         : props.substr(PREFIX.size(), end - PREFIX.size());
  }

  // reads either the props of the node alone, or the node with everything below it
  template <typename Wire> Wire read(const RenderTree::Node &node, Extent extent) {
    Wire wire{};
    std::string_view json = node.props;

    if (extent == Extent::Whole) {
      m_buffer.clear();
      m_tree.write(m_buffer, node);
      json = m_buffer;
    }

    if (const auto err = glz::read<PARSE_OPTS>(wire, json)) {
      qWarning() << "parseRenderViews: failed:" << QString::fromStdString(glz::format_error(err, json));
      m_failed = true;
    }

    return wire;
  }

  template <typename Item, typename Wire, typename Convert>
  std::shared_ptr<const Item> item(RenderTree::Node &node, Convert convert) {
    if (!node.parsed) {
      auto wire = read<Wire>(node, Extent::Whole);
      if (m_failed) return std::make_shared<const Item>();
      node.parsed = std::make_shared<const Item>(convert(std::move(wire)));
    }

    return std::static_pointer_cast<const Item>(node.parsed);
  }

  ListItemPtr listItem(RenderTree::Node &node) {
    return item<ListItemViewModel, ListItemViewModelWire>(node, toListItemViewModel);
  }

  GridItemPtr gridItem(RenderTree::Node &node) {
    return item<GridItemViewModel, GridItemViewModelWire>(node, toGridItemViewModel);
  }

  template <typename Fn> void forEachChild(const RenderTree::Node &node, Fn fn) {
    for (const auto id : node.children) {
      if (auto *child = m_tree.find(id)) fn(*child);
    }
  }

  template <typename Wire> std::expected<Wire, QString> tryRead(const RenderTree::Node &node, Extent extent) {
    Wire wire{};
    std::string_view json = node.props;

    if (extent == Extent::Whole) {
      m_buffer.clear();
      m_tree.write(m_buffer, node);
      json = m_buffer;
    }

    if (const auto err = glz::read<PARSE_OPTS>(wire, json)) {
      return std::unexpected(QString::fromStdString(glz::format_error(err, json)));
    }

    return wire;
  }

  // a widget that can't be shown fails its render instead of keeping the last one, so the card can say why
  RenderModel widget(const RenderTree::Node &root) {
    using namespace widget_parsing;

    auto wire = tryRead<WidgetWire>(root, Extent::Own);
    if (!wire) return InvalidModel{wire.error()};

    auto model = toWidget(std::move(*wire));
    if (!model) return InvalidModel{model.error()};

    std::optional<QString> error;
    std::vector<QString> ids;
    const auto takesItems = model->kind != WidgetTemplate::Status && model->kind != WidgetTemplate::Media &&
                            model->kind != WidgetTemplate::Timer;

    model->items.reserve(std::min(root.children.size(), WidgetModel::MAX_ITEMS));

    forEachChild(root, [&](RenderTree::Node &child) {
      if (error) return;
      const auto type = nodeType(child);

      if (type == "action-panel") {
        auto panel = tryRead<ActionPannelModelWire>(child, Extent::Whole);
        if (!panel) {
          error = panel.error();
          return;
        }
        model->actions = toActionPannelModel(std::move(*panel));
      } else if (type == "widget-empty-state" && model->kind != WidgetTemplate::Status) {
        auto empty = tryRead<WidgetEmptyStateWire>(child, Extent::Own);
        if (!empty || !empty->title) {
          error = QStringLiteral("Widget.EmptyState is missing the required title prop");
          return;
        }
        model->emptyState = WidgetEmptyStateModel{
            .title = toQStr(*empty->title),
            .subtitle = empty->subtitle.transform(toQStr),
        };
      } else if (type == "widget-item" && takesItems) {
        auto wireItem = tryRead<WidgetItemWire>(child, Extent::Whole);
        if (!wireItem) {
          error = wireItem.error();
          return;
        }
        auto item = toItem(std::move(*wireItem), model->kind);
        if (!item) {
          error = item.error();
          return;
        }
        if (item->id) {
          if (std::ranges::contains(ids, *item->id)) {
            error = QStringLiteral("Two items of %1 have the same id \"%2\"")
                        .arg(componentName(model->kind), *item->id);
            return;
          }
          ids.emplace_back(*item->id);
        }
        if (model->items.size() == WidgetModel::MAX_ITEMS) {
          if (model->warnings.empty())
            model->warnings.emplace_back(QStringLiteral("%1 has more than %2 items: the first %2 are shown")
                                             .arg(componentName(model->kind))
                                             .arg(WidgetModel::MAX_ITEMS));
          return;
        }
        model->items.emplace_back(std::move(*item));
      } else {
        error = QStringLiteral("%1 can't be used in %2")
                    .arg(QString::fromUtf8(type.data(), static_cast<qsizetype>(type.size())),
                         componentName(model->kind));
      }
    });

    if (!error && model->actions) {
      if (auto action = unsupportedAction(*model->actions))
        error = QStringLiteral("%1 isn't supported in widgets").arg(*action);
    }
    for (const auto &item : model->items) {
      if (error) break;
      if (!item.actions) continue;
      if (auto action = unsupportedAction(*item.actions))
        error = QStringLiteral("%1 isn't supported in widgets").arg(*action);
    }

    if (error) return InvalidModel{*error};
    return std::move(*model);
  }

  ListModel list(const RenderTree::Node &root) {
    auto wire = read<ListModelWire>(root, Extent::Own);
    auto model = toListModel(wire);
    model.items.reserve(root.children.size());

    forEachChild(root, [&](RenderTree::Node &child) {
      const auto type = nodeType(child);

      if (type == "list-item") {
        model.items.emplace_back(listItem(child));
      } else if (type == "list-section") {
        auto section = toListSectionModel(read<ListSectionModelWire>(child, Extent::Own));
        section.children.reserve(child.children.size());
        forEachChild(child, [&](RenderTree::Node &node) { section.children.emplace_back(listItem(node)); });
        model.items.emplace_back(std::move(section));
      } else {
        auto other = read<ListWireChild>(child, Extent::Whole);
        addListChild(model, other);
      }
    });

    return model;
  }

  GridModel grid(const RenderTree::Node &root) {
    auto wire = read<GridModelWire>(root, Extent::Own);
    auto model = toGridModel(wire);
    model.items.reserve(root.children.size());

    forEachChild(root, [&](RenderTree::Node &child) {
      const auto type = nodeType(child);

      if (type == "grid-item") {
        model.items.emplace_back(gridItem(child));
      } else if (type == "grid-section") {
        auto section = toGridSectionModel(read<GridSectionModelWire>(child, Extent::Own));
        section.children.reserve(child.children.size());
        forEachChild(child, [&](RenderTree::Node &node) { section.children.emplace_back(gridItem(node)); });
        model.items.emplace_back(std::move(section));
      } else {
        auto other = read<GridWireChild>(child, Extent::Whole);
        addGridChild(model, other);
      }
    });

    return model;
  }

  RenderTree &m_tree;
  std::string m_buffer;
  bool m_failed = false;
};

} // namespace

ParsedRenderData parseRenderViews(RenderTree &tree, std::span<const RenderTree::View> views) {
  const auto start = std::chrono::steady_clock::now();
  ViewParser parser(tree);
  ParsedRenderData result;
  result.items.reserve(views.size());

  for (const auto &view : views) {
    const auto *root = view.dirty ? tree.find(view.root) : nullptr;

    if (root) {
      result.items.emplace_back(RenderRoot{.dirty = true, .root = parser.view(*root)});
    } else {
      result.items.emplace_back(
          RenderRoot{.dirty = view.dirty, .root = InvalidModel{EMPTY_VIEW_ROOT.toString()}});
    }
  }

  if (parser.failed()) return {};

  const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;
  qDebug().nospace() << "[PERF] parseRenderViews: " << elapsed.count() << "ms";

  return result;
}
