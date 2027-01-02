#pragma once
#include <QStringList>
#include <QSet>
#include <optional>

class ClipboardHistorySelection {
public:
  const QStringList &ids() const { return m_ids; }

  void endRange() {
    m_anchor.reset();
    m_beforeRange.reset();
  }

  void toggle(const QString &id) {
    endRange();
    if (!m_ids.removeOne(id)) m_ids.append(id);
    m_anchor = id;
  }

  void remove(const QString &id) {
    if (m_anchor == id) endRange();
    m_ids.removeOne(id);
    if (m_beforeRange) m_beforeRange->removeOne(id);
  }

  void range(const QStringList &visible, int current, int target) {
    if (target < 0 || target >= visible.size()) return;
    auto start = m_anchor ? visible.indexOf(*m_anchor) : -1;
    if (start < 0) {
      start = current >= 0 && current < visible.size() ? current : target;
      m_anchor = visible.at(start);
      m_beforeRange.reset();
    }
    // Rebuild from the original picks so reversing direction only shrinks the live range.
    if (!m_beforeRange) m_beforeRange = m_ids;
    m_ids = *m_beforeRange;
    const QSet<QString> existing(m_ids.cbegin(), m_ids.cend());
    const int step = start <= target ? 1 : -1;
    for (auto i = start;; i += step) {
      if (!existing.contains(visible.at(i))) m_ids.append(visible.at(i));
      if (i == target) break;
    }
  }

private:
  QStringList m_ids;
  std::optional<QString> m_anchor;
  std::optional<QStringList> m_beforeRange;
};
