#include <QDebug>
#include <algorithm>
#include <glaze/glaze.hpp>
#include <tuple>
#include "extension/render-tree.hpp"

namespace {

constexpr glz::opts PARSE_OPTS{.error_on_unknown_keys = false, .minified = true};

// stops on a tree that would reference itself
constexpr int MAX_DEPTH = 256;

// children are appended as a last key, so the object needs at least one of its own
bool isNode(std::string_view json) { return json.size() > 2 && json.front() == '{' && json.back() == '}'; }

} // namespace

// glaze can only reflect types that have linkage
namespace render_tree {

struct Batch {
  std::vector<std::tuple<std::uint32_t, glz::raw_json_view>> nodes;
  std::vector<std::tuple<std::uint32_t, std::vector<std::uint32_t>>> children;
  std::vector<std::uint32_t> removed;
  std::vector<RenderTree::View> views;
};

} // namespace render_tree

std::optional<std::vector<RenderTree::View>> RenderTree::apply(std::string_view json) {
  render_tree::Batch batch;

  if (const auto err = glz::read<PARSE_OPTS>(batch, json)) {
    qWarning() << "RenderTree: invalid batch:" << QString::fromStdString(glz::format_error(err, json));
    return std::nullopt;
  }

  if (!std::ranges::all_of(batch.nodes, [](const auto &node) { return isNode(std::get<1>(node).str); })) {
    qWarning() << "RenderTree: invalid batch: a node is not an object";
    return std::nullopt;
  }

  m_nodes.reserve(m_nodes.size() + batch.nodes.size());

  for (const auto &[id, props] : batch.nodes) {
    m_nodes[id].props = props.str;
  }

  for (auto &[id, children] : batch.children) {
    auto *node = find(id);
    if (!node) continue;

    for (NodeId const childId : children) {
      if (auto *child = find(childId)) child->parent = id;
    }
    node->children = std::move(children);
  }

  for (NodeId const id : batch.removed) {
    remove(id);
  }

  for (const auto &node : batch.nodes) {
    touch(std::get<0>(node));
  }

  for (const auto &node : batch.children) {
    touch(std::get<0>(node));
  }

  return std::move(batch.views);
}

RenderTree::Node *RenderTree::find(NodeId id) {
  const auto it = m_nodes.find(id);
  return it == m_nodes.end() ? nullptr : &it->second;
}

// a change invalidates what was made of the node and of everything above it
void RenderTree::touch(NodeId id) {
  auto *node = find(id);

  for (int depth = 0; node && depth < MAX_DEPTH; ++depth) {
    node->parsed.reset();
    node = find(node->parent);
  }
}

void RenderTree::remove(NodeId id) {
  const auto node = m_nodes.extract(id);
  if (!node) return;

  for (NodeId const child : node.mapped().children) {
    remove(child);
  }
}

void RenderTree::write(std::string &out, const Node &node) const { write(out, node, 0); }

void RenderTree::write(std::string &out, const Node &node, int depth) const {
  if (node.children.empty() || depth >= MAX_DEPTH) {
    out += node.props;
    return;
  }

  out.append(node.props, 0, node.props.size() - 1);
  out += R"(,"children":[)";

  bool first = true;

  for (NodeId const id : node.children) {
    const auto it = m_nodes.find(id);
    if (it == m_nodes.end()) continue;
    if (!first) out += ',';
    first = false;
    write(out, it->second, depth + 1);
  }

  out += "]}";
}
