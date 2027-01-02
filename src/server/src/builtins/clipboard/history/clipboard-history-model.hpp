#pragma once
#include "common/paginated.hpp"
#include "ui/views/section-source.hpp"
#include "services/clipboard/clipboard-db.hpp"
#include "builtins/clipboard/history/clipboard-selection.hpp"
#include <functional>
#include <span>

class ClipboardHistorySection : public SectionSource {
public:
  enum ExtraRole { IsPinned = 100, IsTagged, SelectionOrder };
  void select(int current, int target, Qt::KeyboardModifiers modifiers);
  void clearSelection();
  void endRange() { m_selection.endRange(); }
  void removeSelection(const QString &id);
  QStringList selectedTitles() const;
  int orderOf(const QString &id) const { return static_cast<int>(m_selection.ids().indexOf(id) + 1); }
  int hiddenCount() const;
  bool hasSelection() const { return !m_selection.ids().isEmpty(); }
  void restoreHiddenActions() const;
  enum class DefaultAction { Copy, Paste };

  void setEntries(const PaginatedResponse<ClipboardHistoryEntry> &page);
  void setDefaultAction(DefaultAction action) { m_defaultAction = action; }

  QString sectionName() const override { return {}; }
  int count() const override { return static_cast<int>(m_entries.size()); }

  const ClipboardHistoryEntry &entryAt(int i) const { return m_entries[i]; }
  std::span<const ClipboardHistoryEntry> entries() const { return m_entries; }

  void setOnEntrySelected(std::function<void(const ClipboardHistoryEntry &)> cb) {
    m_onEntrySelected = std::move(cb);
  }

  void onSelected(int i) override {
    if (i >= 0 && std::cmp_less(i, m_entries.size()) && m_onEntrySelected) {
      m_onEntrySelected(m_entries[i]);
    }
  }

  QVariant customData(int i, int role) const override {
    if (role == SelectionOrder) return orderOf(itemId(i));
    if (role == IsPinned) return m_entries[i].pinnedAt != 0;
    if (role == IsTagged) return !m_entries[i].keywords.isEmpty() && !m_entries[i].keywordsGenerated;
    return {};
  }

  QHash<int, QByteArray> customRoleNames() const override {
    return {{IsPinned, "isPinned"}, {IsTagged, "isTagged"}, {SelectionOrder, "selectionOrder"}};
  }

protected:
  QString itemId(int i) const override;
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;
  bool isDraggable(int) const override;
  std::unique_ptr<QMimeData> dragMimeData(int) const override;

private:
  ImageURL iconForEntry(const ClipboardHistoryEntry &entry) const;

  QStringList visibleIds() const;
  void syncSelectedEntries();
  QHash<QString, ClipboardHistoryEntry> m_selected;
  ClipboardHistorySelection m_selection;
  std::vector<ClipboardHistoryEntry> m_entries;
  DefaultAction m_defaultAction = DefaultAction::Copy;
  std::function<void(const ClipboardHistoryEntry &)> m_onEntrySelected;
};
