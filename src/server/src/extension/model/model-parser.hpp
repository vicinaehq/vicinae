#pragma once
#include <QString>
#include <variant>
#include <vector>
#include "extension/model/form-model.hpp"
#include "extension/model/grid-model.hpp"
#include "extension/model/list-model.hpp"
#include "extension/model/root-detail-model.hpp"
#include "extension/model/widget-model.hpp"

struct InvalidModel {
  QString error;
};

// what a view whose root rendered nothing yet (such as while suspended) is parsed as
inline constexpr QStringView EMPTY_VIEW_ROOT = u"Empty view root";

using RenderModel = std::variant<ListModel, GridModel, FormModel, RootDetailModel, WidgetModel, InvalidModel>;

struct RenderRoot {
  bool dirty;
  RenderModel root;
};

struct ParsedRenderData {
  std::vector<RenderRoot> items;
};
