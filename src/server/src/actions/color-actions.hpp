#pragma once
#include <QCoreApplication>
#include "ui/action-panel/action.hpp"
#include "utils/color.hpp"

class CopyColorAsAction : public ListSubmenuAction {
  Q_DECLARE_TR_FUNCTIONS(CopyColorAsAction)

public:
  explicit CopyColorAsAction(const color::Rgba &color);

  std::unique_ptr<ActionPanelState> buildState(ApplicationContext *ctx) const override;

private:
  color::Rgba m_color;
};
