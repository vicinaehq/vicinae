#pragma once
#include <array>
#include <chrono>
#include <cstddef>
#include <unordered_map>
#include <QByteArray>
#include <QByteArrayView>
#include <QObject>
#include <QString>
#include <QUrl>
#include "services/clipboard/link-metadata.hpp"

class QNetworkReply;

/**
 * Downloads the start of the pages behind copied links to read their title, description and image.
 */
class LinkPreviewFetcher : public QObject {
  Q_OBJECT

signals:
  void fetched(const QString &selectionId, const LinkMetadata::Metadata &metadata) const;

public:
  explicit LinkPreviewFetcher(QObject *parent = nullptr);
  ~LinkPreviewFetcher() override;

  void fetch(const QString &selectionId, const QUrl &url);
  void abortAll();

private:
  // only the <head> is read, but some pages put megabytes of inline scripts before their meta tags
  static constexpr qsizetype MAX_PAGE_BYTES = 2 * 1024 * 1024;
  static constexpr auto HEAD_END_MARKERS =
      std::to_array<QByteArrayView>({"</head", "</HEAD", "<body", "<BODY"});
  static constexpr qsizetype HEAD_END_MARKER_LENGTH = 6;
  static constexpr std::size_t MAX_CONCURRENT_FETCHES = 4;
  static constexpr int MAX_REDIRECTS = 5;
  static constexpr std::chrono::seconds TIMEOUT{10};

  struct PendingFetch {
    QString selectionId;
    QByteArray page;
    // set when we stopped reading because we had what we needed
    bool stopped = false;
  };

  void handleReadyRead(QNetworkReply *reply);
  void handleFinished(QNetworkReply *reply);
  static bool headEnded(QByteArrayView page, qsizetype from);

  std::unordered_map<QNetworkReply *, PendingFetch> m_pending;
};
