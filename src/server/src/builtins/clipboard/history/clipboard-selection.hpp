#pragma once
#include <QStringList>
#include <algorithm>
#include <optional>

class ClipboardHistorySelection {
public:
  const QStringList &ids() const { return m_ids; }

  void toggle(const QString &id) {
    if (!m_ids.removeOne(id)) m_ids.append(id);
    m_anchor = id;
  }

  void range(const QStringList &visible, int current, int target) {
    auto start = m_anchor ? visible.indexOf(*m_anchor) : -1;
    if (start < 0) start = current >= 0 && current < visible.size() ? current : target;
    m_anchor = visible.at(start);
    m_ids = visible.mid(std::min<qsizetype>(start, target), std::abs(start - target) + 1);
  }

  void reconcile(const QStringList &visible) {
    if (m_anchor && !visible.contains(*m_anchor)) m_anchor.reset();
    m_ids.removeIf([&](const QString &id) { return !visible.contains(id); });
  }

private:
  QStringList m_ids;
  std::optional<QString> m_anchor;
};
