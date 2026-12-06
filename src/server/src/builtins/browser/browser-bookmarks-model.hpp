#pragma once
#include "ui/views/section-list-model.hpp"
#include "ui/views/fuzzy-section.hpp"
#include "services/browser-extension-service.hpp"
#include <QCoreApplication>
#include <functional>
#include <QtQml/qqmlregistration.h>
#include <optional>
#include <string>
#include <vector>
#include "builtins/browser/browser-bookmarks-model.hpp"
#include "ui/image/image-url.hpp"
#include "ui/quick/completion-model.hpp"

using BrowserBookmark = BrowserExtensionService::BrowserBookmark;

template <> struct fuzzy::FuzzySearchable<BrowserBookmark> {
  static fuzzy::Match score(const BrowserBookmark &bookmark, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{bookmark.title, 1.0}, {bookmark.url, 0.6}}, query);
  }
};

class BrowserBookmarksSection : public FuzzySection<BrowserBookmark> {
  Q_DECLARE_TR_FUNCTIONS(BrowserBookmarksSection)

public:
  QString sectionName() const override { return tr("Bookmarks ({count})"); }

  void setOnToggleDetail(std::function<void()> handler) { m_onToggleDetail = std::move(handler); }
  void setDetailVisible(bool visible) { m_detailVisible = visible; }

protected:
  QString displayId(const BrowserBookmark &bookmark) const override;
  QString displayTitle(const BrowserBookmark &bookmark) const override;
  QString displaySubtitle(const BrowserBookmark &bookmark) const override;
  std::optional<ImageURL> displayIcon(const BrowserBookmark &bookmark) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const BrowserBookmark &bookmark) const override;
  std::optional<ListItemDetail> displayDetail(const BrowserBookmark &bookmark) const override;

private:
  std::function<void()> m_onToggleDetail;
  bool m_detailVisible = false;
};

class BrowserBookmarksModel : public SectionListModel {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(CompletionModel *folderFilterModel READ folderFilterModel CONSTANT)
  Q_PROPERTY(QString currentFolderFilter READ currentFolderFilter NOTIFY currentFolderFilterChanged)
  Q_PROPERTY(QString emptyTitle READ emptyTitle NOTIFY accessChanged)
  Q_PROPERTY(QString emptyDescription READ emptyDescription NOTIFY accessChanged)
  Q_PROPERTY(ImageUrl emptyIcon READ emptyIcon NOTIFY accessChanged)

signals:
  void currentFolderFilterChanged();
  void accessChanged();

public:
  void onAttached() override;

  CompletionModel *folderFilterModel() { return &m_folderFilterModel; }
  QString currentFolderFilter() const;
  QString emptyTitle() const;
  QString emptyDescription() const;
  ImageUrl emptyIcon() const;

  Q_INVOKABLE void setFolderFilter(const QString &id);

protected:
  std::unique_ptr<ActionPanelState> emptyActionPanel() override;

private:
  using Access = BrowserExtensionService::PermissionAccess;

  void handleBrowsersChanged();
  void reload();
  void rebuildFolderFilter();
  void applyFolderFilter();
  void toggleDetail();

  BrowserBookmarksSection m_section;
  CompletionModel m_folderFilterModel{this};
  std::vector<BrowserBookmark> m_bookmarks;
  std::optional<std::vector<std::string>> m_folderFilter;
  Access m_access = Access::Granted;
  bool m_detailVisible = false;
};
