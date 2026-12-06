#include "builtins/browser/browser-history-model.hpp"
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
#include <utility>
#include "ui/action-panel/action.hpp"
#include "ui/views/view-utils.hpp"

QString BrowserHistorySection::displayId(const BrowserHistoryItem &item) const {
  return QString::fromStdString(item.uniqueId());
}

QString BrowserHistorySection::displayTitle(const BrowserHistoryItem &item) const {
  if (item.title.empty()) return item.host();
  return QString::fromStdString(item.title);
}

QString BrowserHistorySection::displaySubtitle(const BrowserHistoryItem &item) const { return item.host(); }

std::optional<ImageURL> BrowserHistorySection::displayIcon(const BrowserHistoryItem &item) const {
  return item.icon();
}

std::unique_ptr<ActionPanelState>
BrowserHistorySection::buildActionPanel(const BrowserHistoryItem &item) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto section = panel->createSection();
  const QString url = QString::fromStdString(item.url);
  const QString title = QString::fromStdString(item.title);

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
      new StaticAction(tr("Delete from History"), BuiltinIcon::Trash, [item](ApplicationContext *ctx) {
        ctx->navigation->confirmAlert(
            tr("Delete from history?"),
            tr("Every visit to %1 will be removed from your browser history. This cannot be undone.")
                .arg(QString::fromStdString(item.url)),
            [ctx, item]() {
              const auto toast = ctx->services->toastService();

              ctx->services->browserExtension()->removeHistoryUrl(item).then(
                  toast, [toast](const std::expected<void, std::string> &result) {
                    if (!result) {
                      toast->failure(tr("Failed to delete from history: %1")
                                         .arg(QString::fromStdString(result.error())));
                      return;
                    }
                    toast->success(tr("Deleted from history"));
                  });
            });
      });
  remove->setShortcut(Keybind::DangerousRemoveAction);

  auto clear = new StaticAction(
      tr("Clear Browser History"), BuiltinIcon::Trash, [browserId = item.browserId](ApplicationContext *ctx) {
        const auto browser = ctx->services->browserExtension()->browser(browserId);

        if (!browser) {
          ctx->services->toastService()->failure(tr("Browser is no longer connected"));
          return;
        }

        const auto name = QString::fromStdString(browser->name);

        ctx->navigation->confirmAlert(
            tr("Clear all %1 history?").arg(name),
            tr("Your entire browsing history in %1 will be deleted. This cannot be undone.").arg(name),
            [ctx, browserId]() {
              const auto toast = ctx->services->toastService();

              ctx->services->browserExtension()->clearHistory(browserId).then(
                  toast, [toast](const std::expected<void, std::string> &result) {
                    if (!result) {
                      toast->failure(
                          tr("Failed to clear history: %1").arg(QString::fromStdString(result.error())));
                      return;
                    }
                    toast->success(tr("History cleared"));
                  });
            });
      });

  section->addAction(open);
  section->addAction(toggleDetail);
  section->addAction(copyUrl);
  section->addAction(copyTitle);
  section->addAction(convertToShortcut);

  auto dangerSection = panel->createSection();
  dangerSection->addAction(remove);
  dangerSection->addAction(clear);

  return panel;
}

namespace {

constexpr QStringView DETAIL_STORAGE_KEY = u"showDetail";

}

void BrowserHistoryModel::onAttached() {

  addSource(&m_section);

  m_detailVisible = scope().command()->storage().getItem(DETAIL_STORAGE_KEY.toString()).toBool(false);
  m_section.setDetailVisible(m_detailVisible);
  m_section.setOnToggleDetail([this]() { toggleDetail(); });

  m_searchThrottle.setSingleShot(true);
  m_searchThrottle.setInterval(SEARCH_THROTTLE);
  connect(&m_searchThrottle, &QTimer::timeout, this, [this]() {
    if (std::exchange(m_searchPending, false)) search();
  });

  auto browser = scope().services()->browserExtension();
  connect(browser, &BrowserExtensionService::historyChanged, this, &BrowserHistoryModel::reload);
  connect(browser, &BrowserExtensionService::browsersChanged, this,
          &BrowserHistoryModel::handleBrowsersChanged);
  handleBrowsersChanged();
}

void BrowserHistoryModel::setFilter(const QString &text) {
  m_query = text.toStdString();

  if (m_searchThrottle.isActive()) {
    m_searchPending = true;
    return;
  }

  search();
}

void BrowserHistoryModel::beforePop() {
  SectionListModel::beforePop();
  m_searchThrottle.stop();
  m_searchPending = false;
  scope().services()->browserExtension()->clearHistoryResults();
}

void BrowserHistoryModel::handleBrowsersChanged() {
  const auto access =
      scope().services()->browserExtension()->permissionAccess(BrowserExtensionService::HISTORY_PERMISSION);

  if (access != m_access) {
    m_access = access;
    emit accessChanged();
  }

  if (m_access == Access::Granted) search();

  reload();
}

void BrowserHistoryModel::search() {
  m_searchedQuery = m_query;
  m_searchThrottle.start();
  scope().services()->browserExtension()->searchHistory(m_searchedQuery);
}

void BrowserHistoryModel::reload() {
  const auto browser = scope().services()->browserExtension();
  const bool fetching = browser->isFetchingHistory();

  scope().setLoading(fetching);

  if (m_access != Access::Granted) {
    m_section.setItems({});
    scope().setActions(emptyActionPanel());
    return;
  }

  auto items = browser->history();

  if (fetching && items.empty()) return;

  m_section.setTruncated(browser->isHistoryTruncated());

  if (m_searchedQuery == m_appliedQuery) {
    m_section.setItems(std::move(items));
    return;
  }

  m_appliedQuery = m_searchedQuery;
  m_section.setItems(std::move(items), false);
  SectionListModel::setFilter(QString::fromStdString(m_appliedQuery));
}

void BrowserHistoryModel::toggleDetail() {
  m_detailVisible = !m_detailVisible;
  m_section.setDetailVisible(m_detailVisible);
  scope().command()->storage().setItem(DETAIL_STORAGE_KEY.toString(), m_detailVisible);
  refreshActionPanel();
  m_section.notifyDetailChanged();
}

std::optional<ListItemDetail> BrowserHistorySection::displayDetail(const BrowserHistoryItem &item) const {
  if (!m_detailVisible) return std::nullopt;

  QVariantList metadata;
  const QString url = QString::fromStdString(item.url);

  metadata.emplace_back(QVariantMap{{QStringLiteral("label"), tr("Title")},
                                    {QStringLiteral("value"), QString::fromStdString(item.title)}});
  metadata.emplace_back(QVariantMap{{QStringLiteral("type"), QStringLiteral("link")},
                                    {QStringLiteral("label"), tr("URL")},
                                    {QStringLiteral("value"), url},
                                    {QStringLiteral("url"), url}});

  if (item.lastVisitTime > 0) {
    const auto visited = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(item.lastVisitTime));
    metadata.emplace_back(
        QVariantMap{{QStringLiteral("label"), tr("Last Visited")},
                    {QStringLiteral("value"), QLocale().toString(visited, QLocale::ShortFormat)}});
  }

  metadata.emplace_back(QVariantMap{{QStringLiteral("label"), tr("Visits")},
                                    {QStringLiteral("value"), QLocale().toString(item.visitCount)}});

  return ListItemDetail{.metadata = std::move(metadata)};
}

QString BrowserHistoryModel::emptyTitle() const {
  switch (m_access) {
  case Access::NeedsPermission:
    return tr("History access needed");
  case Access::NeedsUpdate:
    return tr("Browser extension update needed");
  case Access::NoBrowser:
    return tr("No browser connected");
  case Access::Granted:
    break;
  }
  return {};
}

QString BrowserHistoryModel::emptyDescription() const {
  switch (m_access) {
  case Access::NeedsPermission:
    return tr("Allow the Vicinae browser extension to read your browsing history. Your browser will ask you "
              "to confirm.");
  case Access::NeedsUpdate:
    return tr("Update the Vicinae browser extension to search your browsing history.");
  case Access::NoBrowser:
    return tr("You need to connect at least one browser to vicinae using the browser extension in order to "
              "use this command.");
  case Access::Granted:
    break;
  }
  return {};
}

ImageUrl BrowserHistoryModel::emptyIcon() const {
  switch (m_access) {
  case Access::NeedsPermission:
    return ImageUrl(ImageURL(BuiltinIcon::Lock).setFill(SemanticColor::Orange));
  case Access::NeedsUpdate:
    return ImageUrl(ImageURL(BuiltinIcon::Clock).setFill(SemanticColor::Orange));
  case Access::NoBrowser:
    return ImageUrl(ImageURL(BuiltinIcon::Link).setFill(SemanticColor::Red));
  case Access::Granted:
    break;
  }
  return {};
}

std::unique_ptr<ActionPanelState> BrowserHistoryModel::emptyActionPanel() {
  if (m_access == Access::Granted) return nullptr;

  auto panel = std::make_unique<ListActionPanelState>();
  auto section = panel->createSection();

  if (m_access == Access::NeedsPermission) {
    bool first = true;

    for (const auto &browser : scope().services()->browserExtension()->browsers()) {
      if (!browser.canRequestPermission(BrowserExtensionService::HISTORY_PERMISSION) ||
          browser.hasPermission(BrowserExtensionService::HISTORY_PERMISSION))
        continue;

      auto allow = new StaticAction(
          tr("Allow in %1").arg(QString::fromStdString(browser.name)), BuiltinIcon::Lock,
          [id = browser.id](ApplicationContext *ctx) {
            ctx->services->browserExtension()
                ->requestPermission(id, BrowserExtensionService::HISTORY_PERMISSION)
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
