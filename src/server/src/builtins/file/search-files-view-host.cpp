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
  connect(&m_pendingListing, &ListingWatcher::finished, this, &SearchFilesViewHost::handleScopeListing);
}

void SearchFilesViewHost::loadInitialData() { renderEmptyQuery(); }

void SearchFilesViewHost::textChanged(const QString &text) {
  if (m_pendingResults.isRunning()) m_pendingResults.cancel();
  if (m_pendingRecent.isRunning()) m_pendingRecent.cancel();

  if (m_scope.active()) {
    if (!text.trimmed().isEmpty() && m_listing.entries.size() > LARGE_LISTING_THRESHOLD) {
      m_debounce.start(std::chrono::milliseconds(SCOPE_FILTER_DEBOUNCE_MS));
      return;
    }

    m_debounce.stop();
    renderScopedResults();
    return;
  }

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
    setLoading(false);

    if (auto category = selectedCategory(); category && categoryForPath(path) != *category) {
      setSectionFiles({}, tr("Direct file path"));
      return;
    }

    setSectionFiles({path}, tr("Direct file path"));
    return;
  }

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
  if (m_scope.active()) {
    renderScopedResults();
    return;
  }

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
  if (m_scope.active()) {
    renderScopedResults();
    return;
  }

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

  auto const modifiers = event->modifiers() & ~Qt::KeypadModifier;
  bool const repeated = event->isAutoRepeat();
  int const key = event->key();
  bool const onlyShift = (modifiers & ~Qt::ShiftModifier) == Qt::NoModifier;

  if ((key == Qt::Key_Backtab && onlyShift) || (key == Qt::Key_Tab && modifiers == Qt::ShiftModifier)) {
    if (!m_scope.active()) return false;
    if (!repeated) leaveScope();
    return true;
  }

  if (key == Qt::Key_Tab && modifiers == Qt::NoModifier) {
    if (repeated) return m_scope.active();
    return enterSelectedDirectory();
  }

  if (key == Qt::Key_Backspace && modifiers == Qt::NoModifier && m_scope.active() && !repeated &&
      searchText().isEmpty()) {
    leaveScope();
    return true;
  }

  return false;
}

bool SearchFilesViewHost::enterSelectedDirectory() {
  if (m_selectedItem < 0 || m_selectedItem >= m_section.count()) return false;

  fs::path const selected = m_section.fileAt(m_selectedItem);
  bool const wasScoped = m_scope.active();

  if (!m_scope.enter(selected)) return false;
  if (!wasScoped) m_globalQuery = searchText();

  refreshScope();
  return true;
}

bool SearchFilesViewHost::leaveScope() {
  if (!m_scope.up()) return false;

  if (m_scope.active()) {
    refreshScope();
  } else {
    exitScope();
  }

  return true;
}

void SearchFilesViewHost::refreshScope() {
  m_debounce.stop();
  if (m_pendingResults.isRunning()) m_pendingResults.cancel();
  if (m_pendingRecent.isRunning()) m_pendingRecent.cancel();

  m_resultMode = ResultMode::Scoped;
  m_listing = {};
  m_listingDir.reset();

  clearDetail();
  setSectionFiles({}, QString());
  updateScopeState();
  setLoading(true);
  startScopeListing();
  setSearchText(QString());
}

void SearchFilesViewHost::exitScope() {
  m_debounce.stop();
  if (m_pendingListing.isRunning()) m_pendingListing.cancel();

  m_listing = {};
  m_listingDir.reset();
  m_resultMode = ResultMode::Recent;

  clearDetail();
  setSectionFiles({}, QString());
  updateScopeState();
  setLoading(false);

  QString const query = std::move(m_globalQuery);
  m_globalQuery.clear();
  setSearchText(query);
}

void SearchFilesViewHost::updateScopeState() {
  m_scopeSegments.clear();
  m_scopePath.clear();

  if (auto const dir = m_scope.current()) {
    auto const path = file_browser::toUtf8(*dir);
    auto const home = file_browser::toUtf8(homeDir());

    for (auto &&segment : file_browser::breadcrumbSegments(path, home)) {
      m_scopeSegments.emplace_back(QString::fromStdString(segment));
    }

    m_scopePath = QString::fromStdString(file_browser::displayPath(path, home));
  }

  setSearchPlaceholderText(m_scope.active() ? tr("Filter this folder...") : tr("Search for files..."));
  emit scopeChanged();
}

void SearchFilesViewHost::startScopeListing() {
  auto const dir = m_scope.current();
  if (!dir) return;

  m_pendingListing.setFuture(QtConcurrent::run([dir = *dir]() { return file_browser::listDirectory(dir); }));
}

void SearchFilesViewHost::handleScopeListing() {
  if (!m_scope.active() || !m_pendingListing.isFinished() || m_pendingListing.isCanceled()) return;

  m_listing = m_pendingListing.result();
  m_listingDir = m_scope.current();
  setLoading(false);

  auto *toast = context()->services->toastService();

  if (m_listing.error && m_listing.entries.empty()) {
    QString const reason = m_listing.error == std::errc::permission_denied
                               ? tr("Permission denied")
                               : QString::fromStdString(m_listing.error.message());
    toast->failure(tr("Cannot read folder"), reason);
  } else if (m_listing.truncated) {
    toast->setToast(tr("Large folder"), ToastStyle::Warning,
                    tr("Only the first %1 entries are listed").arg(file_browser::MAX_ENUMERATED_ENTRIES));
  }

  renderScopedResults();
}

void SearchFilesViewHost::renderScopedResults() {
  if (!m_scope.active() || m_listingDir != m_scope.current()) return;

  QString const query = searchText();
  auto const indexes =
      file_browser::filterEntries(m_listing.entries, query.toStdString(), selectedCategory());
  auto paths = indexes | std::views::transform([this](std::size_t i) { return m_listing.entries[i].path; }) |
               std::ranges::to<std::vector>();

  if (paths.empty()) clearDetail();
  setSectionFiles(std::move(paths), query.trimmed().isEmpty() ? tr("Contents") : tr("Results"));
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

  if (searchText().isEmpty()) {
    renderEmptyQuery();
  } else {
    textChanged(searchText());
  }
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
