#pragma once
#include "generated/tsapi.hpp"
#include "services/browser-extension-service.hpp"

class ExtBrowserExtensionService : public tsapi::AbstractBrowserExtension {
  using Bookmarks = tsapi::Result<std::vector<tsapi::BrowserBookmark>>;
  using History = tsapi::Result<std::vector<tsapi::BrowserHistoryItem>>;

public:
  ExtBrowserExtensionService(tsapi::RpcTransport &transport, BrowserExtensionService &browser)
      : AbstractBrowserExtension(transport), m_browser(browser) {}

  tsapi::Result<std::vector<tsapi::BrowserTab>>::Future getTabs() override {
    auto tabs = m_browser.tabs();
    std::vector<tsapi::BrowserTab> transformed;

    transformed.reserve(tabs.size());

    for (auto &tab : tabs) {
      transformed.emplace_back(tsapi::BrowserTab{
          .id = tab.id,
          .title = std::move(tab.title),
          .url = std::move(tab.url),
          .active = tab.active,
          .browserId = std::move(tab.browserId),
          .browserLabel = std::move(tab.browserLabel),
          .lastAccessed = tab.lastAccessed,
          .pinned = tab.pinned,
          .audible = tab.audible,
          .muted = tab.muted,
      });
    }

    return tsapi::Result<std::vector<tsapi::BrowserTab>>::ok(transformed);
  }

  Bookmarks::Future getBookmarks() override {
    m_browser.fetchBookmarks(std::nullopt, /*includeFolders=*/false);
    auto snapshot = [&service = m_browser]() -> Bookmarks::Type {
      std::vector<tsapi::BrowserBookmark> bookmarks;
      bool loaded = false;
      for (const auto &browser : service.browsers()) {
        if (!browser.hasPermission(BrowserExtensionService::BOOKMARKS_PERMISSION) || !browser.bookmarks)
          continue;
        loaded = true;
        const auto label = service.browserLabel(browser).toStdString();
        bookmarks.reserve(bookmarks.size() + browser.bookmarks->size());
        for (const auto &bookmark : *browser.bookmarks) {
          bookmarks.emplace_back(tsapi::BrowserBookmark{
              .id = bookmark.id,
              .title = bookmark.title,
              .url = bookmark.url,
              .folder = bookmark.folder,
              .dateAdded = bookmark.dateAdded,
              .browserId = browser.id,
              .browserLabel = label,
          });
        }
      }
      if (!loaded && service.permissionAccess(BrowserExtensionService::BOOKMARKS_PERMISSION) ==
                         BrowserExtensionService::PermissionAccess::Granted)
        return std::unexpected("Failed to load bookmarks from any browser");
      return bookmarks;
    };

    if (!m_browser.isFetchingBookmarks(/*includeFolders=*/false))
      return QtFuture::makeReadyValueFuture(snapshot());
    return QtFuture::connect(&m_browser, &BrowserExtensionService::bookmarksReady).then(&m_browser, snapshot);
  }

  History::Future searchHistory(std::string query) override {
    // The built-in history view owns the service's current query and results.
    using Search = AbstractBrowserPeer::Future<std::vector<ipc_gen::BrowserHistoryItemInfo>>;
    struct Source {
      std::string id;
      std::weak_ptr<AbstractBrowserPeer> peer;
    };
    std::vector<Source> sources;
    std::vector<Search> searches;
    sources.reserve(m_browser.browsers().size());
    searches.reserve(m_browser.browsers().size());
    for (const auto &browser : m_browser.browsers()) {
      if (!browser.hasPermission(BrowserExtensionService::HISTORY_PERMISSION)) continue;
      sources.emplace_back(browser.id, browser.peer);
      searches.emplace_back(browser.peer->searchHistory(query, BrowserExtensionService::HISTORY_MAX_RESULTS));
    }
    if (searches.empty()) return History::ok({});

    auto merge = [&service = m_browser,
                  sources = std::move(sources)](QList<Search> results) -> History::Type {
      std::vector<tsapi::BrowserHistoryItem> items;
      bool eligible = false;
      bool loaded = false;
      for (auto [source, search] : std::views::zip(sources, results)) {
        const auto *browser = service.browser(source.id);
        if (!browser || !browser->hasPermission(BrowserExtensionService::HISTORY_PERMISSION) ||
            browser->peer != source.peer.lock())
          continue;
        eligible = true;
        if (search.isCanceled() || !search.isResultReadyAt(0)) continue;
        auto result = search.takeResult();
        if (!result) continue;
        loaded = true;
        const auto label = service.browserLabel(*browser).toStdString();
        auto matches = *result | std::views::take(BrowserExtensionService::HISTORY_MAX_RESULTS);
        items.reserve(items.size() + matches.size());
        for (auto &item : matches) {
          items.emplace_back(tsapi::BrowserHistoryItem{
              .id = std::move(item.id),
              .title = std::move(item.title),
              .url = std::move(item.url),
              .lastVisitTime = item.lastVisitTime,
              .visitCount = item.visitCount,
              .browserId = browser->id,
              .browserLabel = label,
          });
        }
      }
      if (eligible && !loaded) return std::unexpected("Failed to search history in any browser");
      std::ranges::stable_sort(items, std::greater{}, &tsapi::BrowserHistoryItem::lastVisitTime);
      return items;
    };
    return QtFuture::whenAll(searches.begin(), searches.end()).then(&m_browser, std::move(merge));
  }

  tsapi::Result<void>::Future focusTab(std::string browserId, int32_t tabId) override {
    return m_browser.focusTab(browserId, tabId);
  }

  tsapi::Result<void>::Future closeTab(std::string browserId, int32_t tabId) override {
    return m_browser.closeTab(browserId, tabId);
  }

  tsapi::Result<void>::Future setPinned(std::string browserId, int32_t tabId, bool pinned) override {
    return m_browser.setPinned(browserId, tabId, pinned);
  }

  tsapi::Result<void>::Future setMuted(std::string browserId, int32_t tabId, bool muted) override {
    return m_browser.setMuted(browserId, tabId, muted);
  }

  tsapi::Result<void>::Future bookmarkTab(std::string browserId, int32_t tabId,
                                          std::optional<std::string> title,
                                          std::optional<std::string> url) override {
    return m_browser.bookmarkTab(browserId, tabId, std::move(title), std::move(url));
  }

  tsapi::Result<void>::Future duplicateTab(std::string browserId, int32_t tabId) override {
    return m_browser.duplicateTab(browserId, tabId);
  }

private:
  BrowserExtensionService &m_browser;
};
