#pragma once
#include <QCoreApplication>
#include "navigation-controller.hpp"
#include "ui/views/qml-view-host.hpp"
#include "ui/action-panel/action.hpp"

class ManageFallbackActions : public AbstractAction {
  void execute(ApplicationContext *ctx) override {
    ctx->navigation->pushView(new QmlViewHost(u"ManageFallbackView"));
  }

public:
  ManageFallbackActions()
      : AbstractAction(QCoreApplication::translate("ManageFallbackActions", "Manage Fallback Actions"),
                       ImageURL::builtin(BuiltinIcon::ArrowCounterClockwise)) {}
};
