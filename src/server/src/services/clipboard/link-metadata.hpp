#pragma once
#include <optional>
#include <string_view>
#include <QString>
#include <QUrl>

/**
 * The title, description and image a web page advertises about itself through its <title> and
 * Open Graph / Twitter card meta tags.
 */
namespace LinkMetadata {

struct Metadata {
  std::optional<QString> title;
  std::optional<QString> description;
  std::optional<QUrl> image;

  bool empty() const { return !title && !description && !image; }
};

/**
 * Reads the metadata from the start of an HTML document. Relative image URLs are resolved against the URL
 * the page was served from.
 */
Metadata parse(std::string_view html, const QUrl &pageUrl);

/**
 * Whether a copied link can be fetched without reaching a local service or using up a link that is
 * meant to be opened once, such as a password reset or a magic sign-in link.
 */
bool isFetchable(const QUrl &url);

} // namespace LinkMetadata
