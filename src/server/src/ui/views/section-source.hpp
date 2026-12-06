#pragma once
#include <QMimeData>
#include <QUrl>
#include <QVariantList>

#include <functional>
#include <memory>
#include <optional>
#include <string_view>

#include "keyboard/keyboard.hpp"
#include "ui/views/list-accessory.hpp"
#include "ui/views/view-scope.hpp"
#include "ui/views/view-utils.hpp"
class ActionPanelState;

/// What the detail pane shows for an item: metadata rows above markdown content.
struct ListItemDetail {
  QVariantList metadata;
  QString markdown;
  QUrl baseUrl;
  /// shown verbatim instead of the markdown
  QString text;
};

class SectionSource {
public:
  virtual ~SectionSource() = default;

  void setScope(const ViewScope &scope) { m_scope = scope; }
  const ViewScope &scope() const { return m_scope; }

  /// Called once the section is part of a view: the scope is usable from here on.
  virtual void initialize() {}

  virtual QString sectionName() const { return {}; }
  virtual int count() const = 0;

  virtual QString itemId(int i) const { return itemTitle(i); }
  virtual QString itemTitle(int i) const = 0;
  virtual QString itemSubtitle(int) const { return {}; }
  virtual std::optional<ImageURL> itemIcon(int i) const = 0;
  virtual AccessoryList itemAccessories(int) const { return {}; }
  virtual Keyboard::Shortcut itemShortcut(int) const { return {}; }

  virtual bool isDraggable(int) const { return false; }
  virtual std::unique_ptr<QMimeData> dragMimeData(int) const { return {}; }

  virtual QVariant customData(int, int) const { return {}; }
  virtual QHash<int, QByteArray> customRoleNames() const { return {}; }
  virtual QHash<int, QVariant> customRoleDefaults() const { return {}; }

  virtual std::unique_ptr<ActionPanelState> actionPanel(int i) const = 0;
  /// The actions to offer while nothing is selected, typically to create a first item.
  virtual std::unique_ptr<ActionPanelState> emptyActionPanel() const { return nullptr; }
  // the item has a panel that is not loaded yet: the one currently shown stays up in the meantime
  virtual bool actionPanelPending(int) const { return false; }
  /// The view is shown again after a view pushed on top of it was popped.
  virtual void onViewReactivated() {}
  virtual void onSelected(int) {}
  virtual void onSelectionCleared() {}
  virtual std::optional<ListItemDetail> itemDetail(int) const { return std::nullopt; }

  virtual void setFilter(std::string_view) {}

  void notifyChanged() {
    if (m_onChange) m_onChange(false);
  }

  void notifyItemsRefreshed() {
    if (m_onChange) m_onChange(true);
  }

  void notifyDetailChanged() {
    if (m_onDetailChange) m_onDetailChange();
  }

  void setOnChanged(std::function<void(bool)> cb) { m_onChange = std::move(cb); }
  void setOnDetailChanged(std::function<void()> cb) { m_onDetailChange = std::move(cb); }

  QString imageSourceFor(const ImageURL &url) const { return qml::imageSourceFor(url); }

private:
  ViewScope m_scope;
  std::function<void(bool)> m_onChange;
  std::function<void()> m_onDetailChange;
};
