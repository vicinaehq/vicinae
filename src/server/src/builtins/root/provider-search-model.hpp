#pragma once
#include "ui/views/list-section.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include <QCoreApplication>

class ProviderSearchSection : public ListSection {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(QString providerId MEMBER m_providerId)

public:
  void initialize() override;
  void setFilter(std::string_view query) override;

  QString sectionName() const override {
    return QCoreApplication::translate("ProviderSearchSection", "Results ({count})");
  }
  int count() const override { return static_cast<int>(m_items.size()); }

protected:
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

private:
  const RootItem *itemAt(int i) const;
  void search();

  QString m_providerId;
  QString m_query;
  std::vector<RootItemManager::ScoredItem> m_items;
};
