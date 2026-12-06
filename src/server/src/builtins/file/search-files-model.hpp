#pragma once
#include "ui/views/section-list-model.hpp"
#include <filesystem>
#include <functional>
#include <QtQml/qqmlregistration.h>
#include "ui/quick/completion-model.hpp"
#include "builtins/file/search-files-model.hpp"
#include "services/files-service/abstract-file-indexer.hpp"
#include <QStringList>
#include <QTimer>
#include <qfuturewatcher.h>
#include <qmimedatabase.h>

class SearchFilesSection : public SectionSource {
public:
  void setFiles(std::vector<std::filesystem::path> files, const QString &sectionName);

  QString sectionName() const override { return m_sectionName; }
  int count() const override { return static_cast<int>(m_files.size()); }

  const std::filesystem::path &fileAt(int i) const { return m_files.at(i); }

  void setOnFileSelected(std::function<void(const std::filesystem::path &)> cb) {
    m_onFileSelected = std::move(cb);
  }

  void onSelected(int i) override {
    if (m_onFileSelected) m_onFileSelected(m_files.at(i));
  }

  QString itemId(int i) const override;

  bool isDraggable(int) const override { return true; }
  std::unique_ptr<QMimeData> dragMimeData(int i) const override;

protected:
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

private:
  std::vector<std::filesystem::path> m_files;
  QString m_sectionName;
  std::function<void(const std::filesystem::path &)> m_onFileSelected;
};

class SearchFilesModel : public SectionListModel {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(bool fileSelected READ fileSelected NOTIFY detailChanged)
  Q_PROPERTY(QString detailName READ detailName NOTIFY detailChanged)
  Q_PROPERTY(QString detailPath READ detailPath NOTIFY detailChanged)
  Q_PROPERTY(QString detailMimeType READ detailMimeType NOTIFY detailChanged)
  Q_PROPERTY(QString detailLastModified READ detailLastModified NOTIFY detailChanged)
  Q_PROPERTY(QString detailImageSource READ detailImageSource NOTIFY detailChanged)
  Q_PROPERTY(QString detailTextContent READ detailTextContent NOTIFY detailChanged)
  Q_PROPERTY(CompletionModel *categoryFilterModel READ categoryFilterModel CONSTANT)
  Q_PROPERTY(int currentCategoryFilter READ currentCategoryFilter NOTIFY currentCategoryFilterChanged)

signals:
  void currentCategoryFilterChanged();

public:
  void onAttached() override;
  void setFilter(const QString &text) override;

  bool fileSelected() const { return m_hasDetail; }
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

  enum class ResultMode { Recent, DirectPath, IndexedSearch };

  using Watcher = QFutureWatcher<std::vector<IndexerFileResult>>;
  using RecentWatcher = QFutureWatcher<std::vector<std::filesystem::path>>;

  static constexpr int RECENT_FILES_LIMIT = 50;

  SearchFilesSection m_section;
  QTimer m_debounce;
  Watcher m_pendingResults;
  RecentWatcher m_pendingRecent;
  QString m_lastSearchText;
  QMimeDatabase m_mimeDb;
  ResultMode m_resultMode = ResultMode::Recent;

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
