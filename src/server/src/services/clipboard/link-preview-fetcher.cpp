#include "services/clipboard/link-preview-fetcher.hpp"
#include <algorithm>
#include <string_view>
#include <utility>
#include <QDebug>
#include <QNetworkReply>
#include <QNetworkRequest>
#include "generated/version.h"
#include "internal/http-client.hpp"

LinkPreviewFetcher::LinkPreviewFetcher(QObject *parent) : QObject(parent) {}

LinkPreviewFetcher::~LinkPreviewFetcher() { abortAll(); }

void LinkPreviewFetcher::abortAll() {
  auto pending = std::exchange(m_pending, {});

  for (const auto &[reply, fetch] : pending) {
    reply->disconnect(this);
    reply->abort();
    reply->deleteLater();
  }
}

void LinkPreviewFetcher::fetch(const QString &selectionId, const QUrl &url) {
  if (!LinkMetadata::isFetchable(url)) return;

  if (m_pending.size() >= MAX_CONCURRENT_FETCHES) {
    qInfo() << "Too many link previews are being fetched, skipping" << url.host();
    return;
  }

  QNetworkRequest req(url);

  req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::UserVerifiedRedirectPolicy);
  req.setMaximumRedirectsAllowed(MAX_REDIRECTS);
  req.setTransferTimeout(TIMEOUT);
  req.setAttribute(QNetworkRequest::CacheLoadControlAttribute, QNetworkRequest::AlwaysNetwork);
  req.setAttribute(QNetworkRequest::CacheSaveControlAttribute, false);
  req.setAttribute(QNetworkRequest::CookieLoadControlAttribute, QNetworkRequest::Manual);
  req.setAttribute(QNetworkRequest::CookieSaveControlAttribute, QNetworkRequest::Manual);
  req.setHeader(QNetworkRequest::UserAgentHeader,
                QStringLiteral("Mozilla/5.0 (compatible; Vicinae/" VICINAE_GIT_TAG ")"));
  req.setRawHeader("Accept", "text/html,application/xhtml+xml");

  auto *reply = http::networkManager()->get(req);
  m_pending.emplace(reply, PendingFetch{.selectionId = selectionId});

  connect(reply, &QNetworkReply::redirected, this, [reply](const QUrl &target) {
    if (LinkMetadata::isFetchable(reply->url().resolved(target))) {
      emit reply->redirectAllowed();
    } else {
      reply->abort();
    }
  });
  connect(reply, &QNetworkReply::readyRead, this, [this, reply]() { handleReadyRead(reply); });
  connect(reply, &QNetworkReply::finished, this, [this, reply]() { handleFinished(reply); });
}

void LinkPreviewFetcher::handleReadyRead(QNetworkReply *reply) {
  auto it = m_pending.find(reply);
  if (it == m_pending.end() || it->second.stopped) return;

  const auto contentType = reply->header(QNetworkRequest::ContentTypeHeader).toString();
  if (!contentType.isEmpty() && !contentType.contains(QLatin1String("html"), Qt::CaseInsensitive)) {
    reply->abort();
    return;
  }

  auto &page = it->second.page;
  const auto previousSize = page.size();
  page.append(reply->read(MAX_PAGE_BYTES - page.size()));

  if (page.size() >= MAX_PAGE_BYTES || headEnded(page, previousSize)) {
    it->second.stopped = true;
    reply->abort();
  }
}

bool LinkPreviewFetcher::headEnded(QByteArrayView page, qsizetype from) {
  // the marker may have been split between two reads
  const auto unread = page.sliced(std::max<qsizetype>(0, from - HEAD_END_MARKER_LENGTH));
  return std::ranges::any_of(HEAD_END_MARKERS,
                             [&](QByteArrayView marker) { return unread.contains(marker); });
}

void LinkPreviewFetcher::handleFinished(QNetworkReply *reply) {
  auto node = m_pending.extract(reply);
  reply->deleteLater();

  if (node.empty()) return;

  auto &fetch = node.mapped();

  if (reply->error() == QNetworkReply::NoError) {
    fetch.page.append(reply->read(MAX_PAGE_BYTES - fetch.page.size()));
  } else if (!fetch.stopped) {
    qInfo() << "Failed to fetch link preview for" << reply->url().host() << reply->errorString();
    return;
  }

  const std::string_view page(fetch.page.constData(), static_cast<std::size_t>(fetch.page.size()));
  auto metadata = LinkMetadata::parse(page, reply->url());

  if (!metadata.empty()) emit fetched(fetch.selectionId, metadata);
}
