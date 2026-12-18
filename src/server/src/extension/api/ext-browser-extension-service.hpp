#pragma once
#include "generated/tsapi.hpp"
#include "services/browser-extension-service.hpp"

class ExtBrowserExtensionService : public tsapi::AbstractBrowserExtension {
  using Bookmarks = tsapi::Result<std::vector<tsapi::BrowserBookmark>>;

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
