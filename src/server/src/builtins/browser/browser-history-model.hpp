#pragma once
#include "ui/views/section-list-model.hpp"
#include "ui/views/fuzzy-section.hpp"
#include "services/browser-extension-service.hpp"
#include <QCoreApplication>
#include <functional>
#include <QTimer>
#include <QtQml/qqmlregistration.h>
#include <optional>
#include <string>
#include "builtins/browser/browser-history-model.hpp"
#include "ui/image/image-url.hpp"

using BrowserHistoryItem = BrowserExtensionService::BrowserHistoryItem;

template <> struct fuzzy::FuzzySearchable<BrowserHistoryItem> {
  static fuzzy::Match score(const BrowserHistoryItem &item, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{item.title, 1.0}, {item.url, 0.6}}, query);
  }
};

class BrowserHistorySection : public FuzzySection<BrowserHistoryItem> {
  Q_DECLARE_TR_FUNCTIONS(BrowserHistorySection)

public:
  QString sectionName() const override {
    return m_truncated ? tr("History ({count}+)") : tr("History ({count})");
  }

  void setOnToggleDetail(std::function<void()> handler) { m_onToggleDetail = std::move(handler); }
  void setDetailVisible(bool visible) { m_detailVisible = visible; }
  void setTruncated(bool truncated) { m_truncated = truncated; }

protected:
  QString displayId(const BrowserHistoryItem &item) const override;
  QString displayTitle(const BrowserHistoryItem &item) const override;
  QString displaySubtitle(const BrowserHistoryItem &item) const override;
  std::optional<ImageURL> displayIcon(const BrowserHistoryItem &item) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const BrowserHistoryItem &item) const override;
  std::optional<ListItemDetail> displayDetail(const BrowserHistoryItem &item) const override;

private:
  std::function<void()> m_onToggleDetail;
  bool m_detailVisible = false;
  bool m_truncated = false;
};

class BrowserHistoryModel : public SectionListModel {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(QString emptyTitle READ emptyTitle NOTIFY accessChanged)
  Q_PROPERTY(QString emptyDescription READ emptyDescription NOTIFY accessChanged)
  Q_PROPERTY(ImageUrl emptyIcon READ emptyIcon NOTIFY accessChanged)

signals:
  void accessChanged();

public:
  void onAttached() override;
  void setFilter(const QString &text) override;
  void beforePop() override;

  QString emptyTitle() const;
  QString emptyDescription() const;
  ImageUrl emptyIcon() const;

protected:
  std::unique_ptr<ActionPanelState> emptyActionPanel() override;

private:
  using Access = BrowserExtensionService::PermissionAccess;

  static constexpr std::chrono::milliseconds SEARCH_THROTTLE{100};

  void handleBrowsersChanged();
  void search();
  void reload();
  void toggleDetail();

  BrowserHistorySection m_section;
  QTimer m_searchThrottle;
  bool m_searchPending = false;
  std::string m_query;
  std::string m_searchedQuery;
  std::string m_appliedQuery;
  Access m_access = Access::Granted;
  bool m_detailVisible = false;
};
