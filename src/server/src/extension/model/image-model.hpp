#pragma once
#include "theme/theme.hpp"
#include "ui/image/image-mask.hpp"
#include <filesystem>
#include <qstring.h>
#include <variant>

struct ThemedIconSource {
  QString light;
  QString dark;
};

struct ExtensionImageModel {
  std::variant<QString, ThemedIconSource> source;
  std::optional<std::variant<QString, ThemedIconSource>> fallback;
  std::optional<ColorLike> tintColor;
  std::optional<ImageMask::ImageMaskType> mask;
};

struct ExtensionFileIconModel {
  std::filesystem::path file;
};

using InvalidImageModel = std::monostate;

using ImageLikeModel =
    std::variant<InvalidImageModel, ExtensionImageModel, ExtensionFileIconModel, ThemedIconSource>;
