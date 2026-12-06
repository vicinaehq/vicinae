#include "builtins/browser/browser-bookmarks-model.hpp"
#include "actions/app-actions.hpp"
#include "actions/clipboard-actions.hpp"
#include "actions/shortcut-actions.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/toast/toast-service.hpp"
#include "theme/colors.hpp"
#include <QDateTime>
#include <QLocale>
#include <algorithm>
#include <ranges>
#include <set>
#include <utility>
#include "ui/action-panel/action.hpp"
#include "ui/views/view-utils.hpp"

QString BrowserBookmarksSection::displayId(const BrowserBookmark &bookmark) const {
  return QString::fromStdString(bookmark.uniqueId());
}

QString BrowserBookmarksSection::displayTitle(const BrowserBookmark &bookmark) const {
  if (bookmark.title.empty()) return bookmark.host();
  return QString::fromStdString(bookmark.title);
}

QString BrowserBookmarksSection::displaySubtitle(const BrowserBookmark &bookmark) const {
  return bookmark.host();
}

std::optional<ImageURL> BrowserBookmarksSection::displayIcon(const BrowserBookmark &bookmark) const {
  return bookmark.icon();
}

std::unique_ptr<ActionPanelState>
BrowserBookmarksSection::buildActionPanel(const BrowserBookmark &bookmark) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto section = panel->createSection();
  const QString url = QString::fromStdString(bookmark.url);
  const QString title = QString::fromStdString(bookmark.title);

  auto open = new OpenInBrowserAction(QUrl(url));
  open->setShortcut(Keyboard::Shortcut::enter());

  auto copyUrl = new CopyToClipboardAction(Clipboard::Text(url), tr("Copy URL"));
  copyUrl->setShortcut(Keybind::CopyAction);

  auto copyTitle = new CopyToClipboardAction(Clipboard::Text(title), tr("Copy Title"));

  auto convertToShortcut =
      new CreateShortcutAction({.link = url, .name = title}, tr("Convert to shortcut"),
                               ImageURL(BuiltinIcon::ArrowsContract).setBackgroundTint(SemanticColor::Red));

  auto toggleDetail = new StaticAction(m_detailVisible ? tr("Hide Details") : tr("Show Details"),
                                       BuiltinIcon::AppWindowSidebarRight, m_onToggleDetail);
  toggleDetail->setShortcut(Keyboard::Shortcut(Qt::Key_I, Qt::ControlModifier));

  auto remove =
      new StaticAction(tr("Delete Bookmark"), BuiltinIcon::Trash, [bookmark](ApplicationContext *ctx) {
        ctx->navigation->confirmAlert(
            tr("Delete bookmark?"),
            tr("\"%1\" will be removed from your browser. This cannot be undone.")
                .arg(QString::fromStdString(bookmark.title.empty() ? bookmark.url : bookmark.title)),
            [ctx, bookmark]() {
              const auto toast = ctx->services->toastService();

              ctx->services->browserExtension()->removeBookmark(bookmark).then(
                  toast, [toast](const std::expected<void, std::string> &result) {
                    if (!result) {
                      toast->failure(
                          tr("Failed to delete bookmark: %1").arg(QString::fromStdString(result.error())));
                      return;
                    }
                    toast->success(tr("Bookmark deleted"));
                  });
            });
      });
  remove->setShortcut(Keybind::DangerousRemoveAction);

  section->addAction(open);
  section->addAction(toggleDetail);
  section->addAction(copyUrl);
  section->addAction(copyTitle);
  section->addAction(convertToShortcut);

  auto dangerSection = panel->createSection();
  dangerSection->addAction(remove);

  return panel;
}

namespace {

constexpr QStringView ALL_FOLDERS_ID = u"all";
constexpr QStringView FOLDER_ID_PREFIX = u"folder:";
constexpr QChar FOLDER_ID_SEPARATOR = u'\x1f';
constexpr QStringView FOLDER_STORAGE_KEY = u"bookmarkFolder";
constexpr QStringView DETAIL_STORAGE_KEY = u"showDetail";

QString folderId(std::span<const std::string> folder) {
  QStringList parts;
  parts.reserve(folder.size());
  for (const auto &name : folder) {
    parts.emplace_back(QString::fromStdString(name));
  }
  return FOLDER_ID_PREFIX + parts.join(FOLDER_ID_SEPARATOR);
}

std::optional<std::vector<std::string>> parseFolderId(const QString &id) {
  if (!id.startsWith(FOLDER_ID_PREFIX)) return std::nullopt;

  return id.mid(FOLDER_ID_PREFIX.size()).split(FOLDER_ID_SEPARATOR) |
         std::views::transform([](const QString &name) { return name.toStdString(); }) |
         std::ranges::to<std::vector>();
}

} // namespace

void BrowserBookmarksModel::onAttached() {

  addSource(&m_section);

  m_detailVisible = scope().command()->storage().getItem(DETAIL_STORAGE_KEY.toString()).toBool(false);
  m_section.setDetailVisible(m_detailVisible);
  m_section.setOnToggleDetail([this]() { toggleDetail(); });

  if (const auto saved = scope().command()->storage().getItem(FOLDER_STORAGE_KEY.toString());
      saved.isString()) {
    m_folderFilter = parseFolderId(saved.toString());
  }

  rebuildFolderFilter();

  auto browser = scope().services()->browserExtension();
  connect(browser, &BrowserExtensionService::bookmarksChanged, this, &BrowserBookmarksModel::reload);
  connect(browser, &BrowserExtensionService::browsersChanged, this,
          &BrowserBookmarksModel::handleBrowsersChanged);
  handleBrowsersChanged();
}

void BrowserBookmarksModel::handleBrowsersChanged() {
  if (const auto access = scope().services()->browserExtension()->permissionAccess(
          BrowserExtensionService::BOOKMARKS_PERMISSION);
      access != m_access) {
    m_access = access;
    emit accessChanged();
  }

  if (m_access == Access::Granted) scope().services()->browserExtension()->fetchBookmarks();

  reload();
}

void BrowserBookmarksModel::reload() {
  const auto browser = scope().services()->browserExtension();
  const bool fetching = browser->isFetchingBookmarks();

  scope().setLoading(fetching);

  if (m_access == Access::Granted) {
    auto bookmarks = browser->bookmarks();

    // keep the list in its loading state instead of flashing the empty view
    if (fetching && bookmarks.empty()) return;

    m_bookmarks = std::move(bookmarks);
  } else {
    m_bookmarks.clear();
  }

  rebuildFolderFilter();
  applyFolderFilter();

  if (m_access != Access::Granted) scope().setActions(emptyActionPanel());
}

void BrowserBookmarksModel::rebuildFolderFilter() {
  std::vector<std::vector<std::string>> folders;
  std::set<std::vector<std::string>> seen;

  for (const auto &bookmark : m_bookmarks) {
    for (size_t depth = 1; depth <= bookmark.folder.size(); ++depth) {
      std::vector<std::string> prefix(bookmark.folder.begin(), bookmark.folder.begin() + depth);
      if (seen.insert(prefix).second) folders.emplace_back(std::move(prefix));
    }
  }

  QVariantList items;
  items.reserve(folders.size() + 1);
  items.emplace_back(QVariantMap{
      {QStringLiteral("id"), ALL_FOLDERS_ID.toString()},
      {QStringLiteral("displayName"), tr("All Bookmarks")},
      {QStringLiteral("iconSource"), qml::imageSourceFor(ImageURL(BuiltinIcon::Bookmark))},
  });

  const auto folderIcon = qml::imageSourceFor(ImageURL(BuiltinIcon::Folder));

  for (const auto &folder : folders) {
    items.emplace_back(QVariantMap{
        {QStringLiteral("id"), folderId(folder)},
        {QStringLiteral("displayName"),
         QString::fromStdString(folder | std::views::join_with(std::string_view{" / "}) |
                                std::ranges::to<std::string>())},
        {QStringLiteral("iconSource"), folderIcon},
    });
  }

  m_folderFilterModel.setItems(items);

  // the saved folder may be gone, but only trust that once bookmarks are actually loaded
  if (m_folderFilter && !m_bookmarks.empty() && !seen.contains(*m_folderFilter)) m_folderFilter.reset();

  emit currentFolderFilterChanged();
}

void BrowserBookmarksModel::applyFolderFilter() {
  if (!m_folderFilter) {
    m_section.setItems(m_bookmarks);
    return;
  }

  m_section.setItems(m_bookmarks | std::views::filter([&](const BrowserBookmark &b) {
                       return b.isInFolder(*m_folderFilter);
                     }) |
                     std::ranges::to<std::vector>());
}

void BrowserBookmarksModel::toggleDetail() {
  m_detailVisible = !m_detailVisible;
  m_section.setDetailVisible(m_detailVisible);
  scope().command()->storage().setItem(DETAIL_STORAGE_KEY.toString(), m_detailVisible);
  refreshActionPanel();
  m_section.notifyDetailChanged();
}

std::optional<ListItemDetail> BrowserBookmarksSection::displayDetail(const BrowserBookmark &bookmark) const {
  if (!m_detailVisible) return std::nullopt;

  QVariantList metadata;
  const QString url = QString::fromStdString(bookmark.url);

  metadata.emplace_back(QVariantMap{{QStringLiteral("label"), tr("Title")},
                                    {QStringLiteral("value"), QString::fromStdString(bookmark.title)}});
  metadata.emplace_back(QVariantMap{{QStringLiteral("type"), QStringLiteral("link")},
                                    {QStringLiteral("label"), tr("URL")},
                                    {QStringLiteral("value"), url},
                                    {QStringLiteral("url"), url}});

  if (!bookmark.folder.empty()) {
    metadata.emplace_back(QVariantMap{{QStringLiteral("label"), tr("Folder")},
                                      {QStringLiteral("value"), bookmark.folderPath()}});
  }

  if (bookmark.dateAdded > 0) {
    const auto added = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(bookmark.dateAdded));
    metadata.emplace_back(
        QVariantMap{{QStringLiteral("label"), tr("Added")},
                    {QStringLiteral("value"), QLocale().toString(added, QLocale::ShortFormat)}});
  }

  return ListItemDetail{.metadata = std::move(metadata)};
}

QString BrowserBookmarksModel::currentFolderFilter() const {
  return m_folderFilter ? folderId(*m_folderFilter) : ALL_FOLDERS_ID.toString();
}

void BrowserBookmarksModel::setFolderFilter(const QString &id) {
  auto filter = parseFolderId(id);

  if (filter == m_folderFilter) return;

  m_folderFilter = std::move(filter);
  scope().command()->storage().setItem(FOLDER_STORAGE_KEY.toString(), id);
  emit currentFolderFilterChanged();
  applyFolderFilter();
}

QString BrowserBookmarksModel::emptyTitle() const {
  switch (m_access) {
  case Access::NeedsPermission:
    return tr("Bookmark access needed");
  case Access::NeedsUpdate:
    return tr("Browser extension update needed");
  case Access::NoBrowser:
    return tr("No browser connected");
  case Access::Granted:
    break;
  }
  return {};
}

QString BrowserBookmarksModel::emptyDescription() const {
  switch (m_access) {
  case Access::NeedsPermission:
    return tr("Allow the Vicinae browser extension to read your bookmarks. Your browser will ask you to "
              "confirm.");
  case Access::NeedsUpdate:
    return tr("Update the Vicinae browser extension to search your bookmarks.");
  case Access::NoBrowser:
    return tr("You need to connect at least one browser to vicinae using the browser extension in order to "
              "use this command.");
  case Access::Granted:
    break;
  }
  return {};
}

ImageUrl BrowserBookmarksModel::emptyIcon() const {
  switch (m_access) {
  case Access::NeedsPermission:
    return ImageUrl(ImageURL(BuiltinIcon::Lock).setFill(SemanticColor::Orange));
  case Access::NeedsUpdate:
    return ImageUrl(ImageURL(BuiltinIcon::Bookmark).setFill(SemanticColor::Orange));
  case Access::NoBrowser:
    return ImageUrl(ImageURL(BuiltinIcon::Link).setFill(SemanticColor::Red));
  case Access::Granted:
    break;
  }
  return {};
}

std::unique_ptr<ActionPanelState> BrowserBookmarksModel::emptyActionPanel() {
  if (m_access == Access::Granted) return nullptr;

  auto panel = std::make_unique<ListActionPanelState>();
  auto section = panel->createSection();

  if (m_access == Access::NeedsPermission) {
    const auto browsers = scope().services()->browserExtension()->browsers();
    bool first = true;

    for (const auto &browser : browsers) {
      if (!browser.canRequestPermission(BrowserExtensionService::BOOKMARKS_PERMISSION) ||
          browser.hasPermission(BrowserExtensionService::BOOKMARKS_PERMISSION))
        continue;

      auto allow = new StaticAction(
          tr("Allow in %1").arg(QString::fromStdString(browser.name)), BuiltinIcon::Lock,
          [id = browser.id](ApplicationContext *ctx) {
            ctx->services->browserExtension()
                ->requestPermission(id, BrowserExtensionService::BOOKMARKS_PERMISSION)
                .then(ctx->navigation.get(), [ctx](const std::expected<void, std::string> &result) {
                  if (!result) {
                    ctx->services->toastService()->failure(
                        tr("Failed to request access: %1").arg(QString::fromStdString(result.error())));
                    return;
                  }
                  ctx->navigation->showHud(tr("Check your browser to allow access"));
                });
          });

      if (std::exchange(first, false)) allow->setShortcut(Keyboard::Shortcut::enter());
      section->addAction(allow);
    }

    return panel;
  }

  auto docs =
      new OpenInBrowserAction(QUrl("https://docs.vicinae.com/browser-extension"), tr("Open documentation"));
  docs->setShortcut(Keyboard::Shortcut::enter());
  section->addAction(docs);

  return panel;
}
