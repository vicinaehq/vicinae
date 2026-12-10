#include <catch2/catch_test_macros.hpp>
#include <format>
#include <string>
#include <utility>
#include <vector>
#include "extension/model/model-deser.hpp"

// lists and grids turn some images into URLs, which needs the theme: widgets don't, so it isn't linked here
ImageURL::ImageURL(const ImageLikeModel &) {}

namespace {

/**
 * A render of one widget: its props, and nodes under a parent, the widget by default.
 */
class Render {
public:
  explicit Render(std::string props) { m_nodes.emplace_back(1, std::move(props)); }

  int add(std::string props, int parent = 1) {
    const int id = static_cast<int>(m_nodes.size()) + 1;
    m_nodes.emplace_back(id, std::move(props));
    m_children.emplace_back(parent, id);
    return id;
  }

  RenderModel parse() const {
    std::string nodes;
    for (const auto &[id, props] : m_nodes)
      nodes += std::format("{}[{},{}]", nodes.empty() ? "" : ",", id, props);

    std::string children;
    for (const auto &[parent, _] : m_nodes) {
      std::string ids;
      for (const auto &[of, child] : m_children) {
        if (of == parent) ids += std::format("{}{}", ids.empty() ? "" : ",", child);
      }
      if (ids.empty()) continue;
      children += std::format("{}[{},[{}]]", children.empty() ? "" : ",", parent, ids);
    }

    RenderTree tree;
    const auto views = tree.apply(
        std::format(R"({{"nodes":[{}],"children":[{}],"removed":[],"views":[{{"root":1,"dirty":true}}]}})",
                    nodes, children));
    REQUIRE(views);
    auto parsed = parseRenderViews(tree, *views);
    REQUIRE(parsed.items.size() == 1);
    return parsed.items.front().root;
  }

private:
  std::vector<std::pair<int, std::string>> m_nodes;
  std::vector<std::pair<int, int>> m_children;
};

QString errorOf(const RenderModel &model) {
  const auto *invalid = std::get_if<InvalidModel>(&model);
  return invalid ? invalid->error : QString();
}

std::string item(std::string_view title, std::string_view extra = {}) {
  return std::format(R"({{"$t":"widget-item","title":"{}"{}}})", title, extra);
}

constexpr auto GAUGES = R"({"$t":"widget","template":"gauges","isLoading":false})";

} // namespace

TEST_CASE("a widget must say whether it is loading", "[widget-model]") {
  const auto model = Render(R"({"$t":"widget","template":"status","title":"Up"})").parse();
  CHECK(errorOf(model).contains(QStringLiteral("isLoading")));
}

TEST_CASE("an unknown template is refused", "[widget-model]") {
  const auto model = Render(R"({"$t":"widget","template":"carousel","isLoading":false})").parse();
  CHECK(errorOf(model).contains(QStringLiteral("Unknown widget template")));
}

TEST_CASE("a widget of a known template parses", "[widget-model]") {
  Render render(GAUGES);
  render.add(item("CPU", R"(,"fraction":0.5)"));
  const auto model = render.parse();
  const auto *widget = std::get_if<WidgetModel>(&model);
  REQUIRE(widget);
  CHECK(widget->kind == WidgetTemplate::Gauges);
  CHECK(widget->variant == QStringLiteral("ring"));
  REQUIRE(widget->items.size() == 1);
  CHECK(widget->items.front().fraction == 0.5);
}

TEST_CASE("two items can't have the same id", "[widget-model]") {
  Render render(GAUGES);
  render.add(item("CPU", R"(,"id":"a")"));
  render.add(item("GPU", R"(,"id":"a")"));
  CHECK(errorOf(render.parse()).contains(QStringLiteral("same id")));
}

TEST_CASE("an item with actions needs an id", "[widget-model]") {
  Render render(GAUGES);
  const auto cpu = render.add(item("CPU"));
  const auto panel = render.add(R"({"$t":"action-panel"})", cpu);
  render.add(R"({"$t":"action","title":"Open","onAction":"h1"})", panel);
  CHECK(errorOf(render.parse()).contains(QStringLiteral("has actions but no id")));

  Render withId(GAUGES);
  const auto gpu = withId.add(item("GPU", R"(,"id":"gpu")"));
  const auto actions = withId.add(R"({"$t":"action-panel"})", gpu);
  withId.add(R"({"$t":"action","title":"Open","onAction":"h1"})", actions);
  const auto model = withId.parse();
  const auto *widget = std::get_if<WidgetModel>(&model);
  REQUIRE(widget);
  CHECK(widget->items.front().actions.has_value());
}

TEST_CASE("a widget shows its first 12 items", "[widget-model]") {
  Render render(GAUGES);
  for (int i = 0; i < 14; ++i)
    render.add(item(std::format("Item {}", i)));
  const auto model = render.parse();
  const auto *widget = std::get_if<WidgetModel>(&model);
  REQUIRE(widget);
  REQUIRE(widget->items.size() == WidgetModel::MAX_ITEMS);
  CHECK(widget->items.back().title == QStringLiteral("Item 11"));
  CHECK(widget->warnings.size() == 1);
}

TEST_CASE("a widget can't submit a form", "[widget-model]") {
  Render render(GAUGES);
  const auto panel = render.add(R"({"$t":"action-panel"})");
  render.add(R"({"$t":"action","title":"Send","onAction":"h1","onSubmit":"h2"})", panel);
  CHECK(errorOf(render.parse()).contains(QStringLiteral("Action.SubmitForm")));
}

TEST_CASE("a card is empty when its template has nothing to show", "[widget-model]") {
  WidgetModel model;
  model.kind = WidgetTemplate::Status;
  CHECK_FALSE(model.isEmpty());

  model.kind = WidgetTemplate::Media;
  CHECK(model.isEmpty());
  model.media = WidgetMediaModel{.title = QStringLiteral("Song")};
  CHECK_FALSE(model.isEmpty());

  model.kind = WidgetTemplate::Timer;
  CHECK(model.isEmpty());
  model.startedAt = 0;
  CHECK_FALSE(model.isEmpty());

  for (const auto kind :
       {WidgetTemplate::Charts, WidgetTemplate::Gauges, WidgetTemplate::List, WidgetTemplate::Stats}) {
    model.kind = kind;
    model.items.clear();
    CHECK(model.isEmpty());
    model.items.emplace_back();
    CHECK_FALSE(model.isEmpty());
  }
}

TEST_CASE("template names go both ways", "[widget-model]") {
  for (const auto &[name, kind] : WIDGET_TEMPLATES) {
    CHECK(widgetTemplateName(kind) == name);
    CHECK(widgetTemplateFromName(name) == kind);
  }
  CHECK_FALSE(widgetTemplateFromName("carousel"));
}
