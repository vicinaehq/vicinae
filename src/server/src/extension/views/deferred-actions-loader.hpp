#pragma once
#include <QObject>
#include <QTimer>
#include <span>
#include <string>
#include <unordered_set>
#include <vector>
#include "extension/model/action-model.hpp"

/**
 * Keeps the action panels around the selection loaded: asks the extension for those coming into
 * reach and lets go of those left behind.
 */
class DeferredActionsLoader : public QObject {
  Q_OBJECT

signals:
  void requested(const std::vector<std::string> &mount, const std::vector<std::string> &release);
  void pendingChanged();
  // the panel of the selected item took too long: the one that stayed on screen in the meantime has to go
  void timedOut();

public:
  using Panels = std::span<const DeferredActions *const>;

  explicit DeferredActionsLoader(QObject *parent = nullptr);

  // the selected item has a panel that the extension has not sent yet
  bool pending() const { return m_pending; }

  /**
   * `selected` is null if the selected item has no deferred panel. Panels in `near`, which includes
   * the selected one, get loaded; those in `far` only stay loaded if they already are.
   */
  void sync(const DeferredActions *selected, Panels near, Panels far);
  void selectionCleared() { setPending(false); }

private:
  void setPending(bool pending);

  QTimer m_timeout;
  bool m_pending = false;
  std::unordered_set<std::string> m_requested;
};
