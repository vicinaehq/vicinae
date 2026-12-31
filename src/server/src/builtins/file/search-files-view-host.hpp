#pragma once
#include <QtQml/qqmlregistration.h>
#include "ui/quick/completion-model.hpp"
#include "ui/views/list-view-host.hpp"
#include "builtins/file/directory-browser.hpp"
#include "builtins/file/search-files-model.hpp"
#include "services/files-service/abstract-file-indexer.hpp"
#include <QStringList>
#include <QStringView>
#include <QTimer>
#include <qfuturewatcher.h>
#include <qmimedatabase.h>

class SearchFilesViewHost : public ListViewHost {
  Q_OBJECT
  QML_NAMED_ELEMENT(SearchFilesViewHost)
  QML_UNCREATABLE("")
  Q_PROPERTY(bool hasDetail READ hasDetail NOTIFY detailChanged)
  Q_PROPERTY(QString detailName READ detailName NOTIFY detailChanged)
  Q_PROPERTY(QString detailPath READ detailPath NOTIFY detailChanged)
  Q_PROPERTY(QString detailMimeType READ detailMimeType NOTIFY detailChanged)
  Q_PROPERTY(QString detailLastModified READ detailLastModified NOTIFY detailChanged)
  Q_PROPERTY(QString detailImageSource READ detailImageSource NOTIFY detailChanged)
  Q_PROPERTY(QString detailTextContent READ detailTextContent NOTIFY detailChanged)
  Q_PROPERTY(CompletionModel *categoryFilterModel READ categoryFilterModel CONSTANT)
  Q_PROPERTY(int currentCategoryFilter READ currentCategoryFilter NOTIFY currentCategoryFilterChanged)

signals:
  void detailChanged();
  void currentCategoryFilterChanged();
  void selectionRevealRequested();

public:
  QUrl qmlComponentUrl() const override;
  QUrl qmlSearchAccessoryUrl() const override;
  QVariantMap qmlProperties() override;
  void initialize() override;
  void loadInitialData() override;
  void textChanged(const QString &text) override;
  bool inputFilter(QKeyEvent *event) override;

  bool hasDetail() const { return m_hasDetail; }
  QString detailName() const { return m_detailName; }
  QString detailPath() const { return m_detailPath; }
  QString detailMimeType() const { return m_detailMimeType; }
  QString detailLastModified() const { return m_detailLastModified; }
  QString detailImageSource() const { return m_detailImageSource; }
  QString detailTextContent() const { return m_detailTextContent; }
  CompletionModel *categoryFilterModel() { return &m_categoryFilterModel; }
  int currentCategoryFilter() const { return m_currentCategoryFilter; }

  Q_INVOKABLE void setCategoryFilter(int index);

private:
  QStringList categoryFilterOptions() const;
  void renderRecentFiles();
  void handleRecentFiles();
  void renderEmptyQuery();
  void startIndexedSearch(const QString &query);
  void handleDebounce();
  void handleSearchResults();
  void loadDetail(const std::filesystem::path &path);
  void clearDetail();
  void restoreCategoryFilter();
  std::optional<vicinae::FileCategory> selectedCategory() const;

  void setSectionFiles(std::vector<std::filesystem::path> files, const QString &sectionName);
  /**
   * A search text that is a path: the directory to list and the name to look for in it.
   */
  struct DirectoryQuery {
    std::filesystem::path directory;
    std::filesystem::path name;
  };

  static std::optional<DirectoryQuery> parseDirectoryQuery(QStringView text);

  bool showDirectory(const DirectoryQuery &query);
  void leaveDirectory();
  void handleListing();
  void renderListing(const DirectoryQuery &query);
  bool enterSelectedDirectory();
  bool goToParent();

  enum class ResultMode { Recent, Directory, IndexedSearch };

  using Watcher = QFutureWatcher<std::vector<IndexerFileResult>>;
  using RecentWatcher = QFutureWatcher<std::vector<std::filesystem::path>>;
  using ListingWatcher = QFutureWatcher<file_browser::Listing>;

  static constexpr int RECENT_FILES_LIMIT = 50;

  SearchFilesSection m_section;
  QTimer m_debounce;
  Watcher m_pendingResults;
  RecentWatcher m_pendingRecent;
  ListingWatcher m_pendingListing;
  QString m_lastSearchText;
  QMimeDatabase m_mimeDb;
  ResultMode m_resultMode = ResultMode::Recent;

  file_browser::Listing m_listing;
  std::optional<std::filesystem::path> m_listedDirectory;
  std::optional<std::filesystem::path> m_pendingDirectory;
  std::optional<std::filesystem::path> m_pendingSelection;
  int m_selectedItem = -1;

  bool m_hasDetail = false;
  QString m_detailName;
  QString m_detailPath;
  QString m_detailMimeType;
  QString m_detailLastModified;
  QString m_detailImageSource;
  QString m_detailTextContent;
  CompletionModel m_categoryFilterModel{this};
  int m_currentCategoryFilter = 0;
};
