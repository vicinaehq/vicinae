#include <catch2/catch_test_macros.hpp>
#include <QUrl>
#include "services/clipboard/link-metadata.hpp"

// NOLINTBEGIN(bugprone-throwing-static-initialization)
TEST_CASE("link metadata prefers open graph tags") {
  const auto metadata = LinkMetadata::parse(R"(
    <!doctype html>
    <html><head>
      <title>Document title</title>
      <meta name="description" content="Plain description">
      <meta property="og:title" content="Open &amp; Graph &#8211; title">
      <meta content='OG description' property='og:description' />
      <meta property="og:image" content="/images/cover.png">
    </head><body><meta property="og:title" content="ignored"></body></html>
  )",
                                            QUrl("https://example.com/articles/1"));

  REQUIRE(metadata.title == QString(u"Open & Graph \u2013 title"));
  REQUIRE(metadata.description == "OG description");
  REQUIRE(metadata.image == QUrl("https://example.com/images/cover.png"));
}

TEST_CASE("link metadata falls back to the document title and meta description") {
  const auto metadata = LinkMetadata::parse(R"(
    <HTML><HEAD>
      <TITLE>
        A   title
      </TITLE>
      <META NAME=description CONTENT="A description">
    </HEAD></HTML>
  )",
                                            QUrl("https://example.com"));

  REQUIRE(metadata.title == "A title");
  REQUIRE(metadata.description == "A description");
  REQUIRE_FALSE(metadata.image);
}

TEST_CASE("link metadata ignores tags inside scripts and comments") {
  const auto metadata = LinkMetadata::parse(R"(
    <head>
      <!-- <meta property="og:title" content="commented"> -->
      <script>document.write('<meta property="og:title" content="scripted">')</script>
      <meta property="og:title" content="real">
    </head>
  )",
                                            QUrl("https://example.com"));

  REQUIRE(metadata.title == "real");
}

TEST_CASE("link metadata drops images on local hosts") {
  const auto metadata = LinkMetadata::parse(
      R"(<meta property="og:image" content="http://192.168.1.1/a.png">)", QUrl("https://example.com"));

  REQUIRE_FALSE(metadata.image);
  REQUIRE(metadata.empty());
}

TEST_CASE("only public links that are not meant to be opened once are fetched") {
  REQUIRE(LinkMetadata::isFetchable(QUrl("https://github.com/vicinaehq/vicinae")));
  REQUIRE(LinkMetadata::isFetchable(QUrl("https://www.youtube.com/watch?v=dQw4w9WgXcQ")));

  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("ftp://example.com/file")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("http://localhost:8080")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("http://127.0.0.1/")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("http://10.0.0.4/admin")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("http://[::1]/")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("http://[::ffff:192.168.0.1]/")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("http://router/")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("http://printer.local/")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("https://user:pass@example.com/")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("https://example.com/password/reset/abc123")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("https://example.com/auth?access_token=abc")));
  REQUIRE_FALSE(LinkMetadata::isFetchable(QUrl("https://bucket.s3.amazonaws.com/f?X-Amz-Signature=abc")));
}
// NOLINTEND(bugprone-throwing-static-initialization)
