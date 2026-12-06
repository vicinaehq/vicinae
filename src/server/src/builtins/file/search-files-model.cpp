#include <QUrl>

#include "builtins/file/search-files-model.hpp"
#include "utils/file-list-item.hpp"
#include "utils/utils.hpp"
#include "service-registry.hpp"
#include "services/files-service/file-service.hpp"
#include "ui/views/view-utils.hpp"
#include <common/file-category.hpp>
#include <QFileInfo>
#include <ranges>

void SearchFilesSection::setFiles(std::vector<std::filesystem::path> files, const QString &sectionName) {
  m_files = std::move(files);
  m_sectionName = sectionName;
  notifyChanged();
}

QString SearchFilesSection::itemId(int i) const { return QString::fromStdString(m_files.at(i).string()); }

QString SearchFilesSection::itemTitle(int i) const {
  return QString::fromStdString(getLastPathComponent(m_files.at(i)));
}

QString SearchFilesSection::itemSubtitle(int i) const { return {}; }

std::optional<ImageURL> SearchFilesSection::itemIcon(int i) const {
  return ImageURL::fileIcon(m_files.at(i));
}

std::unique_ptr<ActionPanelState> SearchFilesSection::actionPanel(int i) const {
  return FileActions::actionPanel(m_files.at(i), scope().appContext());
}

std::unique_ptr<QMimeData> SearchFilesSection::dragMimeData(int i) const {
  auto data = std::make_unique<QMimeData>();
  auto path = QString::fromStdString(m_files.at(i).string());
  data->setUrls({QUrl::fromLocalFile(path)});
  data->setText(path);
  return data;
}

using namespace std::chrono_literals;

namespace fs = std::filesystem;

namespace {

bool isExplicitPathQuery(QStringView text) {
  if (text.isEmpty()) return false;

  if (text.startsWith(u'/') || text == u"~" || text.startsWith(u"~/")) return true;
  if (text == u"." || text == u"..") return true;
  if (text.startsWith(u"./") || text.startsWith(u"../")) return true;

#ifdef Q_OS_WIN
  if (text.startsWith(u'\\') || text.contains(u'\\')) return true;
  if (text.size() >= 3 && text.at(1) == u':' && (text.at(2) == u'/' || text.at(2) == u'\\')) { return true; }
#endif

  return false;
}

vicinae::FileCategory categoryForPath(const fs::path &path) {
  std::error_code ec;
  return vicinae::fileCategoryFor(path, fs::is_directory(path, ec));
}

} // namespace

void SearchFilesModel::onAttached() {

  m_section.setOnFileSelected([this](const fs::path &p) { loadDetail(p); });
  addSource(&m_section);

  m_categoryFilterModel.setStringOptions(categoryFilterOptions());
  restoreCategoryFilter();

  m_debounce.setSingleShot(true);
  connect(&m_debounce, &QTimer::timeout, this, &SearchFilesModel::handleDebounce);
  connect(&m_pendingResults, &Watcher::finished, this, &SearchFilesModel::handleSearchResults);
  connect(&m_pendingRecent, &RecentWatcher::finished, this, &SearchFilesModel::handleRecentFiles);
  renderEmptyQuery();
}

void SearchFilesModel::setFilter(const QString &text) {
  if (m_pendingResults.isRunning()) m_pendingResults.cancel();
  if (m_pendingRecent.isRunning()) m_pendingRecent.cancel();

  if (text.isEmpty()) {
    m_debounce.stop();
    renderEmptyQuery();
    return;
  }

  std::error_code ec;
  auto const trimmed = QStringView{text}.trimmed();
  auto path = expandPath(trimmed.toString().toStdString());
  if (isExplicitPathQuery(trimmed) && path != "/" && fs::exists(path, ec)) {
    m_debounce.stop();
    m_resultMode = ResultMode::DirectPath;
    scope().setLoading(false);

    if (auto category = selectedCategory(); category && categoryForPath(path) != *category) {
      m_section.setFiles({}, tr("Direct file path"));
      return;
    }

    m_section.setFiles({path}, tr("Direct file path"));
    return;
  }

  auto const debounce = scope().services()->fileService()->indexer()->queryDebounce();

  if (debounce == 0ms) {
    handleDebounce();
    return;
  }

  m_debounce.start(debounce);
}

void SearchFilesModel::renderRecentFiles() {
  auto fileService = scope().services()->fileService();

  if (m_pendingRecent.isRunning()) m_pendingRecent.cancel();

  m_resultMode = ResultMode::Recent;
  scope().setLoading(true);
  m_pendingRecent.setFuture(
      fileService->recentFilesAsync({.limit = RECENT_FILES_LIMIT, .category = selectedCategory()}));
}

void SearchFilesModel::handleRecentFiles() {
  if (!m_pendingRecent.isFinished() || m_pendingRecent.isCanceled()) return;
  if (m_resultMode != ResultMode::Recent) return;
  if (!searchText().isEmpty()) return;

  auto recentFiles = m_pendingRecent.result();

  if (recentFiles.empty()) {
    startIndexedSearch({});
    return;
  }

  scope().setLoading(false);
  m_section.setFiles(std::move(recentFiles), tr("Recently Accessed"));
}

void SearchFilesModel::renderEmptyQuery() {
  if (!scope().services()->fileService()->recentFiles()->isAvailable()) {
    startIndexedSearch({});
    return;
  }

  renderRecentFiles();
}

void SearchFilesModel::startIndexedSearch(const QString &query) {
  auto fileService = scope().services()->fileService();

  if (m_pendingResults.isRunning()) m_pendingResults.cancel();

  m_lastSearchText = query;
  m_resultMode = ResultMode::IndexedSearch;
  scope().setLoading(true);
  m_pendingResults.setFuture(fileService->queryAsync(query.toStdString(), {.category = selectedCategory()}));
}

void SearchFilesModel::handleDebounce() {
  QString const query = searchText();

  if (query.isEmpty()) {
    renderEmptyQuery();
    return;
  }

  startIndexedSearch(query);
}

void SearchFilesModel::handleSearchResults() {
  if (!m_pendingResults.isFinished() || m_pendingResults.isCanceled()) return;
  if (m_resultMode != ResultMode::IndexedSearch) return;
  if (searchText() != m_lastSearchText) return;

  scope().setLoading(false);
  auto results = m_pendingResults.result();
  auto paths =
      results | std::views::transform([](auto &&f) { return f.path; }) | std::ranges::to<std::vector>();
  m_section.setFiles(std::move(paths), m_lastSearchText.isEmpty() ? tr("Recently Modified") : tr("Results"));
}

void SearchFilesModel::loadDetail(const fs::path &path) {
  m_hasDetail = true;
  m_detailName = QString::fromStdString(getLastPathComponent(path));
  m_detailPath = QString::fromStdString(compressPath(path).string());

  QFileInfo const info(QString::fromStdString(path.string()));
  m_detailLastModified = info.lastModified().toString();

  auto preview = qml::resolveFilePreview(path, m_mimeDb);
  m_detailMimeType = preview.mimeType;
  m_detailImageSource = preview.imageSource;
  m_detailTextContent = preview.textContent;

  emit detailChanged();
}

void SearchFilesModel::clearDetail() {
  m_hasDetail = false;
  m_detailName.clear();
  m_detailPath.clear();
  m_detailMimeType.clear();
  m_detailLastModified.clear();
  m_detailImageSource.clear();
  m_detailTextContent.clear();
  emit detailChanged();
}

static const QStringList &categoryFilterKeys() {
  static const QStringList keys = {
      QStringLiteral("All"),       QStringLiteral("Other"),    QStringLiteral("Directories"),
      QStringLiteral("Images"),    QStringLiteral("Videos"),   QStringLiteral("Audio"),
      QStringLiteral("Documents"), QStringLiteral("Archives"), QStringLiteral("Applications"),
  };
  return keys;
}

QStringList SearchFilesModel::categoryFilterOptions() const {
  return {tr("All"),   tr("Other"),     tr("Directories"), tr("Images"),      tr("Videos"),
          tr("Audio"), tr("Documents"), tr("Archives"),    tr("Applications")};
}

void SearchFilesModel::setCategoryFilter(int index) {
  if (index < 0 || index >= categoryFilterOptions().size()) return;
  if (index == m_currentCategoryFilter) return;

  m_currentCategoryFilter = index;
  emit currentCategoryFilterChanged();

  scope().command()->storage().setItem("fileCategory", categoryFilterKeys().value(index));

  if (searchText().isEmpty()) {
    renderEmptyQuery();
  } else {
    setFilter(searchText());
  }
}

void SearchFilesModel::restoreCategoryFilter() {
  const auto saved = scope().command()->storage().getItem("fileCategory");
  if (saved.isUndefined() || saved.isNull()) return;

  const int index = categoryFilterKeys().indexOf(saved.toString());
  if (index <= 0) return;

  m_currentCategoryFilter = index;
  emit currentCategoryFilterChanged();
}

std::optional<vicinae::FileCategory> SearchFilesModel::selectedCategory() const {
  switch (m_currentCategoryFilter) {
  case 1:
    return vicinae::FileCategory::Other;
  case 2:
    return vicinae::FileCategory::Directory;
  case 3:
    return vicinae::FileCategory::Image;
  case 4:
    return vicinae::FileCategory::Video;
  case 5:
    return vicinae::FileCategory::Audio;
  case 6:
    return vicinae::FileCategory::Document;
  case 7:
    return vicinae::FileCategory::Archive;
  case 8:
    return vicinae::FileCategory::Application;
  default:
    return std::nullopt;
  }
}
