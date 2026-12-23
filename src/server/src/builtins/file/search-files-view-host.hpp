#pragma once
#include <QtQml/qqmlregistration.h>
#include "ui/quick/completion-model.hpp"
#include "ui/views/list-view-host.hpp"
#include "builtins/file/directory-browser.hpp"
#include "builtins/file/search-files-model.hpp"
#include "services/files-service/abstract-file-indexer.hpp"
#include <QStringList>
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
  Q_PROPERTY(bool scoped READ scoped NOTIFY scopeChanged)
  Q_PROPERTY(QStringList scopeSegments READ scopeSegments NOTIFY scopeChanged)
  Q_PROPERTY(QString scopePath READ scopePath NOTIFY scopeChanged)

signals:
  void detailChanged();
  void currentCategoryFilterChanged();
  void scopeChanged();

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
  bool scoped() const { return m_scope.active(); }
  QStringList scopeSegments() const { return m_scopeSegments; }
  QString scopePath() const { return m_scopePath; }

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
  bool enterSelectedDirectory();
  bool leaveScope();
  void refreshScope();
  void exitScope();
  void updateScopeState();
  void startScopeListing();
  void handleScopeListing();
  void renderScopedResults();

  enum class ResultMode { Recent, DirectPath, IndexedSearch, Scoped };

  using Watcher = QFutureWatcher<std::vector<IndexerFileResult>>;
  using RecentWatcher = QFutureWatcher<std::vector<std::filesystem::path>>;
  using ListingWatcher = QFutureWatcher<file_browser::Listing>;

  static constexpr int RECENT_FILES_LIMIT = 50;
  static constexpr std::size_t LARGE_LISTING_THRESHOLD = 5000;
  static constexpr int SCOPE_FILTER_DEBOUNCE_MS = 100;

  SearchFilesSection m_section;
  QTimer m_debounce;
  Watcher m_pendingResults;
  RecentWatcher m_pendingRecent;
  ListingWatcher m_pendingListing;
  QString m_lastSearchText;
  QMimeDatabase m_mimeDb;
  ResultMode m_resultMode = ResultMode::Recent;

  file_browser::DirectoryScope m_scope;
  file_browser::Listing m_listing;
  std::optional<std::filesystem::path> m_listingDir;
  QString m_globalQuery;
  QStringList m_scopeSegments;
  QString m_scopePath;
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
