#pragma once
#include <cstddef>
#include <cstdint>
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
  /**
   * Returns the payload `parseRenderPayload` expects, with a root for every view the batch touched.
   * A malformed batch returns nothing and leaves the tree as it was.
   */
  std::optional<std::string> apply(std::string_view batch);

private:
  using NodeId = std::uint32_t;

  struct Node {
    std::string props;
    std::vector<NodeId> children;
  };

  void remove(NodeId id);
  void write(std::string &out, const Node &node, int depth) const;

  std::unordered_map<NodeId, Node> m_nodes;
  std::size_t m_payloadSize = 0;
};
