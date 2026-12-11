#pragma once
#include <QMimeData>
#include <QVariant>

#include <functional>
#include <memory>
#include <optional>
#include <string_view>

#include "ui/action-panel/action-panel-state.hpp"
#include "ui/views/view-scope.hpp"
#include "ui/image/url.hpp"

class GridSource {
public:
  virtual ~GridSource() = default;

  void setScope(const ViewScope &scope) { m_scope = scope; }
  const ViewScope &scope() const { return m_scope; }

  virtual QString sectionName() const = 0;
  virtual int count() const = 0;
  virtual std::optional<int> columns() const { return std::nullopt; }
  virtual std::optional<double> aspectRatio() const { return std::nullopt; }
  virtual std::optional<double> inset() const { return std::nullopt; }
  virtual QString itemTitle(int) const { return {}; }
  virtual QString itemSubtitle(int) const { return {}; }
  virtual QString itemTooltip(int) const { return {}; }
  virtual std::optional<ImageURL> itemIcon(int) const { return std::nullopt; }
  virtual std::optional<QString> itemColor(int) const { return std::nullopt; }

  virtual bool isDraggable(int) const { return false; }
  virtual std::unique_ptr<QMimeData> dragMimeData(int) const { return {}; }

  virtual std::unique_ptr<ActionPanelState> actionPanel(int i) const = 0;
  // the item has a panel that is not loaded yet: the one currently shown stays up in the meantime
  virtual bool actionPanelPending(int) const { return false; }
  virtual void onSelected(int) {}
  virtual void onSelectionCleared() {}
  virtual void setFilter(std::string_view) {}

  void notifyChanged() {
    if (m_onChange) m_onChange();
  }

  void setOnChanged(std::function<void()> cb) { m_onChange = std::move(cb); }

  QString imageSourceFor(const ImageURL &url) const { return url.toString(); }

private:
  ViewScope m_scope;
  std::function<void()> m_onChange;
};
