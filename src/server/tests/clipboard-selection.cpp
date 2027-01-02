#include "builtins/clipboard/history/clipboard-selection.hpp"
#include <catch2/catch_test_macros.hpp>

// NOLINTBEGIN(bugprone-throwing-static-initialization)
TEST_CASE("Clipboard selection keeps click order across filters and removes deleted items") {
  ClipboardHistorySelection selection;
  selection.toggle("third");
  selection.toggle("first");
  selection.endRange();
  selection.range({"new", "second"}, 0, 1);
  REQUIRE(selection.ids() == QStringList{"third", "first", "new", "second"});
  selection.remove("first");
  selection.range({"new", "second"}, 1, 0);
  REQUIRE(selection.ids() == QStringList{"third", "new"});
  selection.toggle("third");
  selection.toggle("third");
  REQUIRE(selection.ids() == QStringList{"new", "third"});
}

TEST_CASE("Clipboard ranges follow direction and reverse across the anchor") {
  ClipboardHistorySelection selection;
  const QStringList rows{"a", "b", "c", "d"};
  selection.range(rows, 2, 0);
  REQUIRE(selection.ids() == QStringList{"c", "b", "a"});
  selection.range(rows, 0, 3);
  REQUIRE(selection.ids() == QStringList{"c", "d"});
  selection.range(rows, 3, 2);
  REQUIRE(selection.ids() == QStringList{"c"});
}

TEST_CASE("Shrinking a range preserves prior individual picks") {
  ClipboardHistorySelection selection;
  const QStringList rows{"a", "b", "c", "d", "e"};
  selection.toggle("e");
  selection.toggle("c");
  selection.endRange();
  selection.range(rows, 0, 3);
  REQUIRE(selection.ids() == QStringList{"e", "c", "a", "b", "d"});
  selection.range(rows, 3, 1);
  REQUIRE(selection.ids() == QStringList{"e", "c", "a", "b"});
  selection.range(rows, 1, -1);
  REQUIRE(selection.ids() == QStringList{"e", "c", "a", "b"});
}
// NOLINTEND(bugprone-throwing-static-initialization)
