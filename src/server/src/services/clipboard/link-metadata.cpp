#include "services/clipboard/link-metadata.hpp"
#include <algorithm>
#include <array>
#include <span>
#include <unordered_map>
#include <utility>
#include <QHostAddress>
#include <QRegularExpression>
#include <QUrlQuery>

namespace LinkMetadata {
namespace {

using namespace Qt::StringLiterals;

constexpr qsizetype MAX_TITLE_LENGTH = 300;
constexpr qsizetype MAX_DESCRIPTION_LENGTH = 1000;
constexpr qsizetype MAX_IMAGE_URL_LENGTH = 2048;
constexpr char32_t MAX_CODE_POINT = 0x10FFFF;
constexpr char32_t REPLACEMENT_CHARACTER = 0xFFFD;

constexpr auto CASE_INSENSITIVE = QRegularExpression::CaseInsensitiveOption;
constexpr auto MULTILINE_CASE_INSENSITIVE =
    QRegularExpression::CaseInsensitiveOption | QRegularExpression::DotMatchesEverythingOption;

// in order of preference
constexpr auto TITLE_KEYS = std::to_array<QLatin1StringView>({"og:title"_L1, "twitter:title"_L1});
constexpr auto DESCRIPTION_KEYS =
    std::to_array<QLatin1StringView>({"og:description"_L1, "twitter:description"_L1, "description"_L1});
constexpr auto IMAGE_KEYS = std::to_array<QLatin1StringView>(
    {"og:image"_L1, "og:image:url"_L1, "og:image:secure_url"_L1, "twitter:image"_L1, "twitter:image:src"_L1});

constexpr auto NAMED_ENTITIES = std::to_array<std::pair<QLatin1StringView, char16_t>>({
    {"amp"_L1, u'&'},
    {"lt"_L1, u'<'},
    {"gt"_L1, u'>'},
    {"quot"_L1, u'"'},
    {"apos"_L1, u'\''},
    {"nbsp"_L1, u'\u00A0'},
});

constexpr auto PRIVATE_HOST_SUFFIXES = std::to_array<QLatin1StringView>(
    {".localhost"_L1, ".local"_L1, ".internal"_L1, ".lan"_L1, ".home.arpa"_L1});

constexpr auto PRIVATE_SUBNETS = std::to_array<QLatin1StringView>(
    {"0.0.0.0/8"_L1, "10.0.0.0/8"_L1, "100.64.0.0/10"_L1, "172.16.0.0/12"_L1, "192.168.0.0/16"_L1});

// matched anywhere in a query parameter name, e.g. "access_token" or "X-Amz-Signature"
constexpr auto SINGLE_USE_QUERY_WORDS =
    std::to_array<QLatin1StringView>({"token"_L1, "code"_L1, "key"_L1, "sig"_L1, "auth"_L1, "otp"_L1,
                                      "pass"_L1, "secret"_L1, "session"_L1, "nonce"_L1, "ticket"_L1});

// matched against whole words of the path, e.g. "/password/reset/abc"
constexpr auto SINGLE_USE_PATH_WORDS = std::to_array<QLatin1StringView>(
    {"reset"_L1, "verify"_L1, "confirm"_L1, "magic"_L1, "activate"_L1, "unsubscribe"_L1, "invite"_L1,
     "token"_L1, "otp"_L1, "login"_L1, "signin"_L1, "auth"_L1, "oauth"_L1, "callback"_L1, "password"_L1});

QString decodeEntities(const QString &text) {
  const QRegularExpression entity(QStringLiteral("&(#x[0-9a-f]{1,6}|#[0-9]{1,7}|[a-z]+);"), CASE_INSENSITIVE);
  QString out;
  qsizetype last = 0;

  for (const auto &match : entity.globalMatch(text)) {
    const auto name = match.capturedView(1);
    QString decoded = match.captured(0);

    if (name.startsWith(u'#')) {
      const bool hex = name.size() > 1 && (name[1] == u'x' || name[1] == u'X');
      auto codePoint = static_cast<char32_t>(name.sliced(hex ? 2 : 1).toUInt(nullptr, hex ? 16 : 10));
      if (codePoint == 0 || codePoint > MAX_CODE_POINT || (codePoint >= 0xD800 && codePoint <= 0xDFFF)) {
        codePoint = REPLACEMENT_CHARACTER;
      }
      decoded = QString::fromUcs4(&codePoint, 1);
    } else if (const auto it =
                   std::ranges::find_if(NAMED_ENTITIES, [&](auto &&e) { return e.first == name; });
               it != NAMED_ENTITIES.end()) {
      decoded = QChar(it->second);
    }

    out += QStringView(text).sliced(last, match.capturedStart() - last);
    out += decoded;
    last = match.capturedEnd();
  }

  out += QStringView(text).sliced(last);
  return out;
}

std::optional<QString> cleanText(const QString &raw, qsizetype maxLength) {
  auto text = decodeEntities(raw).simplified();
  if (text.isEmpty()) return std::nullopt;
  return text.left(maxLength);
}

bool isPublicWebUrl(const QUrl &url) {
  if (!url.isValid() || (url.scheme() != u"http" && url.scheme() != u"https")) return false;
  if (!url.userInfo().isEmpty()) return false;

  const auto host = url.host().toLower();
  if (host.isEmpty() || host == u"localhost") return false;

  if (QHostAddress address; address.setAddress(host)) {
    bool isMappedIPv4 = false;
    const auto ipv4 = address.toIPv4Address(&isMappedIPv4);
    if (isMappedIPv4) address = QHostAddress(ipv4);

    if (!address.isGlobal() || address.isUniqueLocalUnicast()) return false;

    return std::ranges::none_of(PRIVATE_SUBNETS, [&](QLatin1StringView subnet) {
      return address.isInSubnet(QHostAddress::parseSubnet(subnet));
    });
  }

  // single label names such as "router" or "nas" only resolve on the local network
  if (!host.contains(u'.')) return false;

  return std::ranges::none_of(PRIVATE_HOST_SUFFIXES,
                              [&](QLatin1StringView suffix) { return host.endsWith(suffix); });
}

bool looksSingleUse(const QUrl &url) {
  for (const auto &[key, value] : QUrlQuery(url).queryItems()) {
    if (std::ranges::any_of(SINGLE_USE_QUERY_WORDS, [&](QLatin1StringView word) {
          return key.contains(word, Qt::CaseInsensitive);
        })) {
      return true;
    }
  }

  const auto words =
      url.path().toLower().split(QRegularExpression(QStringLiteral("[^a-z0-9]+")), Qt::SkipEmptyParts);

  return std::ranges::any_of(words, [](const QString &word) {
    return std::ranges::any_of(SINGLE_USE_PATH_WORDS, [&](QLatin1StringView w) { return word == w; });
  });
}

} // namespace

Metadata parse(std::string_view html, const QUrl &pageUrl) {
  auto head = QString::fromUtf8(html.data(), static_cast<qsizetype>(html.size()));

  head.remove(QRegularExpression(QStringLiteral(R"re(<!--.*?-->|<(script|style)\b.*?</\1\s*>)re"),
                                 MULTILINE_CASE_INSENSITIVE));
  if (const auto end =
          head.indexOf(QRegularExpression(QStringLiteral(R"re(</head\s*>|<body\b)re"), CASE_INSENSITIVE));
      end >= 0) {
    head.truncate(end);
  }

  // first content of each meta tag, keyed by its lowercased property or name
  std::unordered_map<QString, QString> metas;
  const QRegularExpression metaTag(QStringLiteral(R"re(<meta\b((?:[^>"']++|"[^"]*+"|'[^']*+')*+)>)re"),
                                   CASE_INSENSITIVE);
  const QRegularExpression attribute(
      QStringLiteral(R"re(([\w:-]+)\s*=\s*(?:"([^"]*)"|'([^']*)'|([^\s"'>]+)))re"));

  for (const auto &tag : metaTag.globalMatch(head)) {
    QStringList keys;
    std::optional<QString> content;

    for (const auto &attr : attribute.globalMatch(tag.captured(1))) {
      const auto name = attr.captured(1).toLower();
      const auto value = attr.captured(attr.lastCapturedIndex());

      if (name == u"content") {
        content = value;
      } else if (name == u"property" || name == u"name") {
        keys << value.toLower();
      }
    }

    if (!content) continue;
    for (const auto &key : keys) {
      metas.try_emplace(key, *content);
    }
  }

  const auto first = [&](std::span<const QLatin1StringView> keys,
                         qsizetype maxLength) -> std::optional<QString> {
    for (const auto key : keys) {
      if (const auto it = metas.find(QString(key)); it != metas.end()) {
        if (auto text = cleanText(it->second, maxLength)) return text;
      }
    }
    return std::nullopt;
  };

  Metadata metadata{
      .title = first(TITLE_KEYS, MAX_TITLE_LENGTH),
      .description = first(DESCRIPTION_KEYS, MAX_DESCRIPTION_LENGTH),
  };

  if (!metadata.title) {
    const QRegularExpression titleTag(QStringLiteral(R"re(<title\b[^>]*>(.*?)</title\s*>)re"),
                                      MULTILINE_CASE_INSENSITIVE);
    if (const auto match = titleTag.match(head); match.hasMatch()) {
      metadata.title = cleanText(match.captured(1), MAX_TITLE_LENGTH);
    }
  }

  if (const auto image = first(IMAGE_KEYS, MAX_IMAGE_URL_LENGTH)) {
    const auto resolved = pageUrl.resolved(QUrl(*image));
    if (isPublicWebUrl(resolved)) metadata.image = resolved;
  }

  return metadata;
}

bool isFetchable(const QUrl &url) { return isPublicWebUrl(url) && !looksSingleUse(url); }

} // namespace LinkMetadata
