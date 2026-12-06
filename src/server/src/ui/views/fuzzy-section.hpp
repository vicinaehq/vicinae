#pragma once
#include "fuzzy/fuzzy-searchable.hpp"
#include "ui/views/list-section.hpp"
#include <QString>
#include <span>
#include <string>
#include <vector>

template <> struct fuzzy::FuzzySearchable<QString> {
  static fuzzy::Match score(const QString &item, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{item.toStdString(), 1.0}}, query);
  }
};

template <typename T> class FuzzySection : public virtual SectionSource {
public:
  using ItemType = T;

  void setItems(std::vector<T> items, bool notify = true) {
    m_items = std::move(items);
    refilter();
    if (notify) this->notifyItemsRefreshed();
  }

  void setFilter(std::string_view query) override {
    m_query = std::string(query);
    refilter();
  }

  int count() const override { return static_cast<int>(m_filtered.size()); }

protected:
  const T &at(int i) const { return m_items[m_filtered[i].data]; }

  virtual void sortFiltered() {}

  virtual QString displayTitle(const T &item) const = 0;
  virtual QString displaySubtitle(const T &) const { return {}; }
  virtual std::optional<ImageURL> displayIcon(const T &item) const = 0;
  virtual AccessoryList displayAccessories(const T &) const { return {}; }
  virtual Keyboard::Shortcut displayShortcut(const T &) const { return {}; }
  virtual QString displayId(const T &item) const { return displayTitle(item); }
  virtual std::optional<ListItemDetail> displayDetail(const T &) const { return std::nullopt; }
  virtual std::unique_ptr<ActionPanelState> buildActionPanel(const T &item) const = 0;

  std::vector<T> m_items;
  std::vector<Scored<int>> m_filtered;
  std::string m_query;

private:
  void refilter() {
    fuzzy::fuzzyFilter<T>(std::span<const T>(m_items), m_query, m_filtered);
    sortFiltered();
  }

  QString itemId(int i) const override { return displayId(at(i)); }
  QString itemTitle(int i) const override { return displayTitle(at(i)); }
  QString itemSubtitle(int i) const override { return displaySubtitle(at(i)); }
  std::optional<ImageURL> itemIcon(int i) const override { return displayIcon(at(i)); }
  AccessoryList itemAccessories(int i) const override { return displayAccessories(at(i)); }
  Keyboard::Shortcut itemShortcut(int i) const override { return displayShortcut(at(i)); }
  std::optional<ListItemDetail> itemDetail(int i) const override { return displayDetail(at(i)); }

  std::unique_ptr<ActionPanelState> actionPanel(int i) const override { return buildActionPanel(at(i)); }
};
