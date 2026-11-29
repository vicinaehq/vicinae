#include <catch2/catch_test_macros.hpp>
#include "extension/render-tree.hpp"

namespace {

constexpr auto MOUNT =
    R"({"nodes":[[1,{"$t":"view"}],[2,{"$t":"list","isLoading":true}],[3,{"$t":"list-item","title":"a"}],[4,{"$t":"list-item","title":"b"}]],)"
    R"("children":[[1,[2]],[2,[3,4]]],"removed":[],"views":[{"root":2,"dirty":true}]})";

constexpr auto MOUNTED =
    R"({"views":[{"dirty":true,"root":{"$t":"list","isLoading":true,"children":[{"$t":"list-item","title":"a"},{"$t":"list-item","title":"b"}]}}]})";

} // namespace

TEST_CASE("a batch that creates nodes produces the whole view", "[render-tree]") {
  RenderTree tree;

  REQUIRE(tree.apply(MOUNT) == MOUNTED);
}

TEST_CASE("changing the props of a node keeps the rest of the tree", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));

  auto payload = tree.apply(
      R"({"nodes":[[4,{"$t":"list-item","title":"c"}]],"children":[],"removed":[],"views":[{"root":2,"dirty":true}]})");

  REQUIRE(
      payload ==
      R"({"views":[{"dirty":true,"root":{"$t":"list","isLoading":true,"children":[{"$t":"list-item","title":"a"},{"$t":"list-item","title":"c"}]}}]})");
}

TEST_CASE("the list of children of a node is replaced as a whole", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));

  auto payload = tree.apply(
      R"({"nodes":[[5,{"$t":"list-item","title":"c"}]],"children":[[2,[5,4,3]]],"removed":[],"views":[{"root":2,"dirty":true}]})");

  REQUIRE(
      payload ==
      R"({"views":[{"dirty":true,"root":{"$t":"list","isLoading":true,"children":[{"$t":"list-item","title":"c"},{"$t":"list-item","title":"b"},{"$t":"list-item","title":"a"}]}}]})");
}

TEST_CASE("removing a node removes everything below it", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));
  REQUIRE(tree.apply(R"({"nodes":[],"children":[[1,[]]],"removed":[2],"views":[{"root":0,"dirty":true}]})") ==
          R"({"views":[{"dirty":true}]})");

  auto payload = tree.apply(
      R"({"nodes":[[6,{"$t":"list"}]],"children":[[6,[3,4]]],"removed":[],"views":[{"root":6,"dirty":true}]})");

  REQUIRE(payload == R"({"views":[{"dirty":true,"root":{"$t":"list","children":[]}}]})");
}

TEST_CASE("a view the batch did not touch has no root", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));

  auto payload = tree.apply(
      R"({"nodes":[[7,{"$t":"view"}],[8,{"$t":"detail","markdown":"hi"}]],"children":[[7,[8]]],"removed":[],"views":[{"root":2,"dirty":false},{"root":8,"dirty":true}]})");

  REQUIRE(payload == R"({"views":[{"dirty":false},{"dirty":true,"root":{"$t":"detail","markdown":"hi"}}]})");
}

TEST_CASE("a malformed batch leaves the tree as it was", "[render-tree]") {
  RenderTree tree;
  REQUIRE(tree.apply(MOUNT));

  REQUIRE_FALSE(tree.apply(R"({"nodes":[[3,"not a node"]],"children":[],"removed":[2],"views":[]})"));
  REQUIRE_FALSE(tree.apply("{"));
  REQUIRE(tree.apply(R"({"nodes":[],"children":[],"removed":[],"views":[{"root":2,"dirty":true}]})") ==
          MOUNTED);
}
