#include "ui/views/view-utils.hpp"
#include "theme/theme.hpp"
#include "theme/theme-file.hpp"
#include "utils/utils.hpp"
#include <QCollator>
#include <QFile>
#include <qcontainerfwd.h>
#include <algorithm>
#include <cstddef>
#include <ranges>
#include <system_error>
#include <tuple>
#include <vector>

namespace qml {

FilePreviewContent resolveFilePreview(const std::filesystem::path &path, QMimeDatabase &mimeDb) {
  FilePreviewContent result;
  auto qpath = QString::fromStdString(path.string());
  auto mime = mimeDb.mimeTypeForFile(qpath);
  result.mimeType = mime.name();

  if (mime.name().startsWith("image/")) {
    result.imageSource = imageSourceFor(ImageURL::local(path));
  } else if (Utils::isTextMimeType(mime)) {
    QFile file(qpath);
    if (file.open(QIODevice::ReadOnly) && file.size() <= MAX_PREVIEW_SIZE) {
      static constexpr qint64 MAX_DISPLAY = 10 * 1024;
      result.textContent = QString::fromUtf8(file.read(MAX_DISPLAY));
    }
  } else {
    result.imageSource = imageSourceFor(ImageURL::fileIcon(path));
  }

  return result;
}

QVariantList resolveDirectoryPreview(const std::filesystem::path &path) {
  namespace fs = std::filesystem;

  struct Entry {
    fs::path path;
    QString name;
    bool isFile;
    bool isHidden;
  };

  std::vector<Entry> entries;
  std::error_code ec;

  for (fs::directory_iterator it(path, ec), end; it != end && entries.size() < MAX_PREVIEW_ENTRIES;
       it.increment(ec)) {
    std::error_code statusEc;
    auto name = QString::fromStdString(it->path().filename().string());
    bool const isHidden = name.startsWith('.');
    entries.emplace_back(it->path(), std::move(name), !it->is_directory(statusEc), isHidden);
  }

  QCollator collator;
  collator.setNumericMode(true);
  collator.setCaseSensitivity(Qt::CaseInsensitive);

  std::ranges::sort(entries, [&](const Entry &a, const Entry &b) {
    auto const group = [](const Entry &entry) { return std::tie(entry.isFile, entry.isHidden); };
    if (group(a) != group(b)) return group(a) < group(b);
    return collator.compare(a.name, b.name) < 0;
  });

  QVariantList result;
  result.reserve(static_cast<qsizetype>(entries.size()));

  for (const auto &entry : entries) {
    result.append(QVariantMap{
        {QStringLiteral("name"), entry.name},
        {QStringLiteral("icon"), imageSourceFor(ImageURL::fileIcon(entry.path))},
    });
  }

  return result;
}

QVariantList metadataToVariantList(const MetadataModel &metadata) {
  QVariantList result;
  for (const auto &child : metadata.children) {
    if (auto *label = std::get_if<MetadataLabel>(&child)) {
      QVariantMap entry;
      entry[QStringLiteral("type")] = QStringLiteral("label");
      entry[QStringLiteral("label")] = QString::fromStdString(label->title);
      entry[QStringLiteral("value")] = QString::fromStdString(label->text);
      if (label->icon) entry[QStringLiteral("icon")] = imageSourceFor(ImageURL(*label->icon));
      if (label->color)
        entry[QStringLiteral("valueColor")] = ThemeService::instance().theme().resolve(*label->color).name();
      result.append(entry);
    } else if (auto *link = std::get_if<MetadataLink>(&child)) {
      QVariantMap entry;
      entry[QStringLiteral("type")] = QStringLiteral("link");
      entry[QStringLiteral("label")] = QString::fromStdString(link->title);
      entry[QStringLiteral("value")] = QString::fromStdString(link->text);
      entry[QStringLiteral("url")] = QString::fromStdString(link->target);
      result.append(entry);
    } else if (std::get_if<MetadataSeparator>(&child)) {
      QVariantMap entry;
      entry[QStringLiteral("type")] = QStringLiteral("separator");
      result.append(entry);
    } else if (auto *tags = std::get_if<TagListModel>(&child)) {
      QVariantMap entry;
      entry[QStringLiteral("type")] = QStringLiteral("tags");
      entry[QStringLiteral("label")] = QString::fromStdString(tags->title);
      QVariantList tagList;
      for (const auto &tag : tags->items) {
        QVariantMap t;
        t[QStringLiteral("text")] = QString::fromStdString(tag.text);
        if (tag.color)
          t[QStringLiteral("color")] = ThemeService::instance().theme().resolve(*tag.color).name();
        if (tag.icon) t[QStringLiteral("icon")] = imageSourceFor(ImageURL(*tag.icon));
        tagList.append(t);
      }
      entry[QStringLiteral("tags")] = tagList;
      result.append(entry);
    }
  }
  return result;
}

QVariantMap accessoryToVariant(const ListAccessory &acc) {
  QVariantMap m;

  m[QStringLiteral("text")] = acc.text;
  if (acc.color) m[QStringLiteral("color")] = ThemeService::instance().theme().resolve(*acc.color).name();
  m[QStringLiteral("fill")] = acc.fillBackground;
  if (acc.icon) {
    auto url = *acc.icon;
    if (acc.color && url.type() == ImageURLType::Builtin) url.setFill(acc.color);
    m[QStringLiteral("icon")] = imageSourceFor(url);
  }
  if (!acc.tooltip.isEmpty()) m[QStringLiteral("tooltip")] = acc.tooltip;

  return m;
}

QVariantList accessoriesToVariantList(const AccessoryList &accessories) {
  return accessories | std::views::transform(accessoryToVariant) | std::ranges::to<QVariantList>();
}

} // namespace qml
