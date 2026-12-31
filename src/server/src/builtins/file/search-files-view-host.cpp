#include "builtins/file/search-files-view-host.hpp"
#include "service-registry.hpp"
#include "services/files-service/file-service.hpp"
#include "services/toast/toast-service.hpp"
#include "utils/utils.hpp"
#include "ui/views/view-utils.hpp"
#include <common/file-category.hpp>
#include <QFileInfo>
#include <QKeyEvent>
#include <QtConcurrent/QtConcurrent>
#include <algorithm>
#include <ranges>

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

QString directoryQueryText(const fs::path &directory) {
  auto const relative = directory.lexically_relative(homeDir());
  bool const inHome = !relative.empty() && *relative.begin() != "..";
  auto const shown = !inHome ? directory : relative == "." ? fs::path("~") : "~" / relative;

  return QString::fromStdString((shown / "").string());
}

} // namespace

QUrl SearchFilesViewHost::qmlComponentUrl() const { return qml::componentUrl(u"SearchFilesView"); }

QUrl SearchFilesViewHost::qmlSearchAccessoryUrl() const {
  return qml::componentUrl(u"CategoryFilterAccessory");
}

QVariantMap SearchFilesViewHost::qmlProperties() {
  return {{QStringLiteral("host"), QVariant::fromValue(this)}};
}

void SearchFilesViewHost::initialize() {
  BaseView::initialize();
  initModel();

  m_section.setOnFileSelected([this](const fs::path &p) { loadDetail(p); });
  model()->addSource(&m_section);

  connect(model(), &SectionListModel::itemSelected, this, [this](SectionSource *source, int itemIdx) {
    m_selectedItem = source == &m_section ? itemIdx : -1;
  });
  connect(model(), &SectionListModel::selectionCleared, this, [this]() { m_selectedItem = -1; });

  setSearchPlaceholderText(tr("Search for files..."));
  m_categoryFilterModel.setStringOptions(categoryFilterOptions());
  restoreCategoryFilter();

  m_debounce.setSingleShot(true);
  connect(&m_debounce, &QTimer::timeout, this, &SearchFilesViewHost::handleDebounce);
  connect(&m_pendingResults, &Watcher::finished, this, &SearchFilesViewHost::handleSearchResults);
  connect(&m_pendingRecent, &RecentWatcher::finished, this, &SearchFilesViewHost::handleRecentFiles);
  connect(&m_pendingListing, &ListingWatcher::finished, this, &SearchFilesViewHost::handleListing);
}

void SearchFilesViewHost::loadInitialData() { renderEmptyQuery(); }

void SearchFilesViewHost::textChanged(const QString &text) {
  if (m_pendingResults.isRunning()) m_pendingResults.cancel();
  if (m_pendingRecent.isRunning()) m_pendingRecent.cancel();

  if (text.isEmpty()) {
    m_debounce.stop();
    leaveDirectory();
    renderEmptyQuery();
    return;
  }

  if (auto const query = parseDirectoryQuery(text); query && showDirectory(*query)) return;

  leaveDirectory();

  auto const debounce = context()->services->fileService()->indexer()->queryDebounce();

  if (debounce == 0ms) {
    handleDebounce();
    return;
  }

  m_debounce.start(debounce);
}

void SearchFilesViewHost::renderRecentFiles() {
  auto fileService = context()->services->fileService();

  if (m_pendingRecent.isRunning()) m_pendingRecent.cancel();

  m_resultMode = ResultMode::Recent;
  setLoading(true);
  m_pendingRecent.setFuture(
      fileService->recentFilesAsync({.limit = RECENT_FILES_LIMIT, .category = selectedCategory()}));
}

void SearchFilesViewHost::handleRecentFiles() {
  if (!m_pendingRecent.isFinished() || m_pendingRecent.isCanceled()) return;
  if (m_resultMode != ResultMode::Recent) return;
  if (!searchText().isEmpty()) return;

  auto recentFiles = m_pendingRecent.result();

  if (recentFiles.empty()) {
    startIndexedSearch({});
    return;
  }

  setLoading(false);
  setSectionFiles(std::move(recentFiles), tr("Recently Accessed"));
}

void SearchFilesViewHost::renderEmptyQuery() {
  if (!context()->services->fileService()->recentFiles()->isAvailable()) {
    startIndexedSearch({});
    return;
  }

  renderRecentFiles();
}

void SearchFilesViewHost::startIndexedSearch(const QString &query) {
  auto fileService = context()->services->fileService();

  if (m_pendingResults.isRunning()) m_pendingResults.cancel();

  m_lastSearchText = query;
  m_resultMode = ResultMode::IndexedSearch;
  setLoading(true);
  m_pendingResults.setFuture(fileService->queryAsync(query.toStdString(), {.category = selectedCategory()}));
}

void SearchFilesViewHost::handleDebounce() {
  QString const query = searchText();

  if (query.isEmpty()) {
    renderEmptyQuery();
    return;
  }

  startIndexedSearch(query);
}

void SearchFilesViewHost::handleSearchResults() {
  if (!m_pendingResults.isFinished() || m_pendingResults.isCanceled()) return;
  if (m_resultMode != ResultMode::IndexedSearch) return;
  if (searchText() != m_lastSearchText) return;

  setLoading(false);
  auto results = m_pendingResults.result();
  auto paths =
      results | std::views::transform([](auto &&f) { return f.path; }) | std::ranges::to<std::vector>();
  setSectionFiles(std::move(paths), m_lastSearchText.isEmpty() ? tr("Recently Modified") : tr("Results"));
}

void SearchFilesViewHost::setSectionFiles(std::vector<fs::path> files, const QString &sectionName) {
  m_selectedItem = -1;
  m_section.setFiles(std::move(files), sectionName);
}

bool SearchFilesViewHost::inputFilter(QKeyEvent *event) {
  if (ViewHostBase::inputFilter(event)) return true;
  if (event->type() != QEvent::KeyPress) return false;

  auto const modifiers = event->modifiers();
  int const key = event->key();

  if (key == Qt::Key_Tab && modifiers == Qt::NoModifier) {
    return event->isAutoRepeat() || enterSelectedDirectory();
  }

  if (modifiers == Qt::ShiftModifier && (key == Qt::Key_Backtab || key == Qt::Key_Tab)) {
    return event->isAutoRepeat() || goToParent();
  }

  return false;
}

std::optional<SearchFilesViewHost::DirectoryQuery>
SearchFilesViewHost::parseDirectoryQuery(QStringView text) {
  auto const trimmed = text.trimmed();
  if (!isExplicitPathQuery(trimmed)) return std::nullopt;

  auto const path = expandPath(trimmed.toString().toStdString());
  auto name = path.filename();
  bool const namesDirectory = name.empty() || name == "." || name == "..";
  auto directory = file_browser::normalizeDirectory(namesDirectory ? path : path.parent_path());

  if (directory.empty()) return std::nullopt;
  if (namesDirectory) name.clear();

  return DirectoryQuery{.directory = std::move(directory), .name = std::move(name)};
}

bool SearchFilesViewHost::showDirectory(const DirectoryQuery &query) {
  if (m_listedDirectory == query.directory) {
    m_debounce.stop();
    m_pendingDirectory.reset();
    m_resultMode = ResultMode::Directory;
    setLoading(false);
    renderListing(query);
    return true;
  }

  if (m_pendingDirectory == query.directory) return true;

  std::error_code ec;
  if (!fs::is_directory(query.directory, ec)) return false;

  m_debounce.stop();
  m_pendingDirectory = query.directory;
  m_resultMode = ResultMode::Directory;
  setLoading(true);
  m_pendingListing.setFuture(
      QtConcurrent::run([directory = query.directory]() { return file_browser::listDirectory(directory); }));

  return true;
}

void SearchFilesViewHost::leaveDirectory() {
  m_listing = {};
  m_listedDirectory.reset();
  m_pendingDirectory.reset();
  m_pendingSelection.reset();
}

void SearchFilesViewHost::handleListing() {
  if (!m_pendingDirectory || !m_pendingListing.isFinished() || m_pendingListing.isCanceled()) return;

  auto *toast = context()->services->toastService();

  m_listing = m_pendingListing.result();
  m_listedDirectory = std::exchange(m_pendingDirectory, std::nullopt);
  setLoading(false);

  if (m_listing.error && m_listing.entries.empty()) {
    QString const reason = m_listing.error == std::errc::permission_denied
                               ? tr("Permission denied")
                               : QString::fromStdString(m_listing.error.message());
    toast->failure(tr("Cannot read folder"), reason);
  } else if (m_listing.truncated) {
    toast->setToast(tr("Large folder"), ToastStyle::Warning,
                    tr("Only the first %1 entries are listed").arg(file_browser::MAX_ENUMERATED_ENTRIES));
  }

  if (auto const query = parseDirectoryQuery(searchText()); query && query->directory == m_listedDirectory) {
    renderListing(*query);
  }
}

void SearchFilesViewHost::renderListing(const DirectoryQuery &query) {
  auto const category = selectedCategory();
  auto const indexes =
      file_browser::filterEntries(m_listing.entries, file_browser::toUtf8(query.name), category);
  auto paths = indexes | std::views::transform([this](std::size_t i) { return m_listing.entries[i].path; }) |
               std::ranges::to<std::vector>();

  // a path typed in full comes first, even if the listing leaves it out (hidden entry, truncated folder)
  if (!query.name.empty()) {
    auto exact = query.directory / query.name;
    std::error_code ec;

    if (auto const it = std::ranges::find(paths, exact); it != paths.end()) {
      std::rotate(paths.begin(), it, std::next(it));
    } else if (fs::exists(exact, ec) && (!category || categoryForPath(exact) == *category)) {
      paths.insert(paths.begin(), std::move(exact));
    }
  }

  if (paths.empty()) clearDetail();
  setSectionFiles(std::move(paths), query.name.empty() ? tr("Contents") : tr("Results"));

  if (auto const selection = std::exchange(m_pendingSelection, std::nullopt)) {
    if (model()->selectItem(QString::fromStdString(selection->string()))) emit selectionRevealRequested();
  }
}

bool SearchFilesViewHost::enterSelectedDirectory() {
  if (m_selectedItem < 0 || m_selectedItem >= m_section.count()) return false;

  auto const directory = file_browser::normalizeDirectory(m_section.fileAt(m_selectedItem));
  std::error_code ec;

  if (!fs::is_directory(directory, ec)) return false;

  setSearchText(directoryQueryText(directory));
  return true;
}

bool SearchFilesViewHost::goToParent() {
  auto const query = parseDirectoryQuery(searchText());
  if (!query) return false;

  auto const parent = query->directory.parent_path();
  if (parent.empty() || parent == query->directory) return true;

  m_pendingSelection = query->directory;
  setSearchText(directoryQueryText(parent));
  return true;
}

void SearchFilesViewHost::loadDetail(const fs::path &path) {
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

void SearchFilesViewHost::clearDetail() {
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

QStringList SearchFilesViewHost::categoryFilterOptions() const {
  return {tr("All"),   tr("Other"),     tr("Directories"), tr("Images"),      tr("Videos"),
          tr("Audio"), tr("Documents"), tr("Archives"),    tr("Applications")};
}

void SearchFilesViewHost::setCategoryFilter(int index) {
  if (index < 0 || index >= categoryFilterOptions().size()) return;
  if (index == m_currentCategoryFilter) return;

  m_currentCategoryFilter = index;
  emit currentCategoryFilterChanged();

  command()->storage().setItem("fileCategory", categoryFilterKeys().value(index));

  textChanged(searchText());
}

void SearchFilesViewHost::restoreCategoryFilter() {
  const auto saved = command()->storage().getItem("fileCategory");
  if (saved.isUndefined() || saved.isNull()) return;

  const int index = categoryFilterKeys().indexOf(saved.toString());
  if (index <= 0) return;

  m_currentCategoryFilter = index;
  emit currentCategoryFilterChanged();
}

std::optional<vicinae::FileCategory> SearchFilesViewHost::selectedCategory() const {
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
