#pragma once
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

/**
 * Copy of the tree of nodes an extension command renders, kept up to date from the batches
 * its runtime sends (`RenderBatch` in reconciler.ts). Nodes are stored as the JSON they came as.
 */
class RenderTree {
public:
  using NodeId = std::uint32_t;

  struct Node {
    std::string props;
    std::vector<NodeId> children;
    NodeId parent = 0;
    // whatever its reader made of this subtree: dropped as soon as anything in the subtree changes
    std::shared_ptr<const void> parsed;
  };

  struct View {
    NodeId root = 0;
    bool dirty = true;
  };

  /**
   * Returns the views the batch lists, in order. A malformed batch returns nothing and leaves
   * the tree as it was.
   */
  std::optional<std::vector<View>> apply(std::string_view batch);

  Node *find(NodeId id);

  // appends the node and everything below it, children nested under a `children` key
  void write(std::string &out, const Node &node) const;

private:
  void remove(NodeId id);
  void touch(NodeId id);
  void write(std::string &out, const Node &node, int depth) const;

  std::unordered_map<NodeId, Node> m_nodes;
};
