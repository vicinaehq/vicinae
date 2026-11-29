#include <catch2/catch_test_macros.hpp>
#include <memory>
#include <string>
#include "extension/render-tree.hpp"

namespace {

constexpr auto MOUNT =
    R"({"nodes":[[1,{"$t":"view"}],[2,{"$t":"list","isLoading":true}],[3,{"$t":"list-item","title":"a"}],[4,{"$t":"list-item","title":"b"}]],)"
    R"("children":[[1,[2]],[2,[3,4]]],"removed":[],"views":[{"root":2,"dirty":true}]})";

std::string written(RenderTree &tree, RenderTree::NodeId id) {
  std::string out;
  if (const auto *node = tree.find(id)) tree.write(out, *node);
  return out;
}

// stands for whatever a reader makes of a subtree
void markParsed(RenderTree &tree, RenderTree::NodeId id) {
  tree.find(id)->parsed = std::make_shared<const int>(0);
}

bool isParsed(RenderTree &tree, RenderTree::NodeId id) { return tree.find(id)->parsed != nullptr; }

} // namespace

TEST_CASE("a batch that creates nodes builds the whole view", "[render-tree]") {
  RenderTree tree;
  const auto views = tree.apply(MOUNT);

  REQUIRE(views);
  REQUIRE(views->size() == 1);
  REQUIRE(views->front().root == 2);
  REQUIRE(views->front().dirty);
  REQUIRE(
      written(tree, 2) ==
      R"({"$t":"list","isLoading":true,"children":[{"$t":"list-item","title":"a"},{"$t":"list-item","title":"b"}]})");
}

TEST_CASE("changing the props of a node keeps the rest of the tree", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));
  REQUIRE(tree.apply(
      R"({"nodes":[[4,{"$t":"list-item","title":"c"}]],"children":[],"removed":[],"views":[{"root":2,"dirty":true}]})"));

  REQUIRE(
      written(tree, 2) ==
      R"({"$t":"list","isLoading":true,"children":[{"$t":"list-item","title":"a"},{"$t":"list-item","title":"c"}]})");
}

TEST_CASE("the list of children of a node is replaced as a whole", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));
  REQUIRE(tree.apply(
      R"({"nodes":[[5,{"$t":"list-item","title":"c"}]],"children":[[2,[5,3]]],"removed":[4],"views":[{"root":2,"dirty":true}]})"));

  REQUIRE(
      written(tree, 2) ==
      R"({"$t":"list","isLoading":true,"children":[{"$t":"list-item","title":"c"},{"$t":"list-item","title":"a"}]})");
  REQUIRE(tree.find(5)->parent == 2);
}

TEST_CASE("removing a node removes everything below it", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));
  REQUIRE(tree.apply(R"({"nodes":[],"children":[[1,[]]],"removed":[2],"views":[{"root":0,"dirty":true}]})"));

  REQUIRE_FALSE(tree.find(2));
  REQUIRE_FALSE(tree.find(3));
  REQUIRE_FALSE(tree.find(4));
}

TEST_CASE("views are returned as the batch lists them", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));

  const auto views = tree.apply(
      R"({"nodes":[[5,{"$t":"view"}],[6,{"$t":"detail","markdown":"hi"}]],"children":[[5,[6]]],"removed":[],"views":[{"root":2,"dirty":false},{"root":6,"dirty":true}]})");

  REQUIRE(views);
  REQUIRE(views->size() == 2);
  REQUIRE_FALSE(views->at(0).dirty);
  REQUIRE(views->at(1).root == 6);
  REQUIRE(views->at(1).dirty);
}

TEST_CASE("a malformed batch leaves the tree as it was", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));

  REQUIRE_FALSE(tree.apply(R"({"nodes":[[3,"not a node"]],"children":[],"removed":[2],"views":[]})"));
  REQUIRE_FALSE(tree.apply("{"));
  REQUIRE(
      written(tree, 2) ==
      R"({"$t":"list","isLoading":true,"children":[{"$t":"list-item","title":"a"},{"$t":"list-item","title":"b"}]})");
}

TEST_CASE("a change drops what was made of the node and of its ancestors only", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));
  for (const RenderTree::NodeId id : {1U, 2U, 3U, 4U}) {
    markParsed(tree, id);
  }

  REQUIRE(tree.apply(
      R"({"nodes":[[4,{"$t":"list-item","title":"c"}]],"children":[],"removed":[],"views":[{"root":2,"dirty":true}]})"));

  REQUIRE_FALSE(isParsed(tree, 4));
  REQUIRE_FALSE(isParsed(tree, 2));
  REQUIRE_FALSE(isParsed(tree, 1));
  REQUIRE(isParsed(tree, 3));
}

TEST_CASE("a new list of children drops what was made of the parent, not of the children that stay",
          "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));
  for (const RenderTree::NodeId id : {2U, 3U, 4U}) {
    markParsed(tree, id);
  }

  REQUIRE(tree.apply(R"({"nodes":[],"children":[[2,[3]]],"removed":[4],"views":[{"root":2,"dirty":true}]})"));

  REQUIRE_FALSE(isParsed(tree, 2));
  REQUIRE(isParsed(tree, 3));
}

TEST_CASE("nodes that claim each other as parent do not hang a batch", "[render-tree]") {
  RenderTree tree;

  REQUIRE(tree.apply(
      R"({"nodes":[[1,{"$t":"a"}],[2,{"$t":"b"}]],"children":[[1,[2]],[2,[1]]],"removed":[],"views":[]})"));
}
