#include "builtins/clipboard/history/clipboard-selection.hpp"
#include <catch2/catch_test_macros.hpp>

// NOLINTBEGIN(bugprone-throwing-static-initialization)
TEST_CASE("Clipboard selection keeps click order across history updates") {
  ClipboardHistorySelection selection;
  selection.toggle("third");
  selection.toggle("first");
  selection.reconcile({"new", "first", "second", "third"});
  REQUIRE(selection.ids() == QStringList{"third", "first"});
  selection.toggle("third");
  REQUIRE(selection.ids() == QStringList{"first"});
  selection.reconcile({"new", "second"});
  REQUIRE(selection.ids().isEmpty());
}

TEST_CASE("Clipboard ranges keep the anchor when extended or shortened") {
  ClipboardHistorySelection selection;
  const QStringList rows{"a", "b", "c", "d"};
  selection.range(rows, 2, 0);
  REQUIRE(selection.ids() == QStringList{"a", "b", "c"});
  selection.range(rows, 0, 3);
  REQUIRE(selection.ids() == QStringList{"c", "d"});
  selection.toggle("b");
  selection.range(rows, 3, 2);
  REQUIRE(selection.ids() == QStringList{"b", "c"});
}
// NOLINTEND(bugprone-throwing-static-initialization)
