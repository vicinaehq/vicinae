#include <catch2/catch_test_macros.hpp>
#include <vector>
#include "widgets/widget-layout.hpp"

using namespace widget_layout;
using Sizes = std::vector<int>;

TEST_CASE("a row of equal cards fills the row", "[widget-layout]") {
  CHECK(equal(1) == Sizes{12});
  CHECK(equal(2) == Sizes{6, 6});
  CHECK(equal(3) == Sizes{4, 4, 4});
  CHECK(equal(4) == Sizes{3, 3, 3, 3});
  CHECK(equal(0).empty());
  CHECK(equal(5).empty());
}

TEST_CASE("only full rows of card sizes are valid", "[widget-layout]") {
  CHECK(isValid(Sizes{8, 4}));
  CHECK(isValid(Sizes{3, 3, 6}));
  CHECK_FALSE(isValid(Sizes{5, 7}));
  CHECK_FALSE(isValid(Sizes{6, 3}));
  CHECK_FALSE(isValid(Sizes{3, 3, 3, 3, 0}));
  CHECK_FALSE(isValid(Sizes{}));
}

TEST_CASE("a card grows into its right neighbour first", "[widget-layout]") {
  CHECK(larger(Sizes{6, 6}, 0) == Sizes{8, 4});
  CHECK(larger(Sizes{8, 4}, 0) == Sizes{9, 3});
  CHECK(larger(Sizes{6, 6}, 1) == Sizes{4, 8});
  CHECK(larger(Sizes{4, 4, 4}, 0) == Sizes{6, 3, 3});
  CHECK(larger(Sizes{4, 4, 4}, 1) == Sizes{3, 6, 3});
}

TEST_CASE("a card that can't change size says so", "[widget-layout]") {
  CHECK_FALSE(larger(Sizes{9, 3}, 0));
  CHECK_FALSE(smaller(Sizes{3, 9}, 0));
  CHECK_FALSE(larger(Sizes{12}, 0));
  CHECK_FALSE(smaller(Sizes{12}, 0));
  CHECK_FALSE(larger(Sizes{3, 3, 3, 3}, 2));
  CHECK_FALSE(smaller(Sizes{3, 3, 3, 3}, 2));
}

TEST_CASE("a card shrinks by giving units to its neighbour", "[widget-layout]") {
  CHECK(smaller(Sizes{6, 6}, 0) == Sizes{4, 8});
  CHECK(smaller(Sizes{9, 3}, 0) == Sizes{8, 4});
  CHECK(smaller(Sizes{3, 3, 6}, 2) == Sizes{4, 4, 4});
}

TEST_CASE("resizing keeps the row full", "[widget-layout]") {
  for (const auto &sizes : {Sizes{6, 6}, Sizes{4, 4, 4}, Sizes{3, 3, 6}, Sizes{8, 4}}) {
    for (std::size_t i = 0; i < sizes.size(); ++i) {
      if (auto next = larger(sizes, i)) CHECK(isValid(*next));
      if (auto next = smaller(sizes, i)) CHECK(isValid(*next));
    }
  }
}

TEST_CASE("a size that isn't a card size, or leaves no room for the others, can't be taken",
          "[widget-layout]") {
  CHECK_FALSE(resize(Sizes{6, 6}, 0, 5));
  CHECK_FALSE(resize(Sizes{3, 3, 3, 3}, 0, 12));
  CHECK_FALSE(resize(Sizes{4, 4, 4}, 0, 9));
  CHECK_FALSE(resize(Sizes{6, 6}, 2, 6));
  CHECK(resize(Sizes{6, 6}, 0, 6) == Sizes{6, 6});
}

TEST_CASE("sizes that don't fill the row are shared out equally", "[widget-layout]") {
  CHECK(fitted(Sizes{8, 4}) == Sizes{8, 4});
  CHECK(fitted(Sizes{6}) == Sizes{12});
  CHECK(fitted(Sizes{5, 7}) == Sizes{6, 6});
  CHECK(fitted(Sizes{6, 6, 6}) == Sizes{4, 4, 4});
  CHECK(fitted(Sizes{}).empty());
}

TEST_CASE("items per page follow the template and the card's width", "[widget-layout]") {
  CHECK(itemsPerPage(WidgetTemplate::Charts, u"", 3) == 1);
  CHECK(itemsPerPage(WidgetTemplate::Charts, u"", 6) == 2);
  CHECK(itemsPerPage(WidgetTemplate::Charts, u"", 9) == 3);
  CHECK(itemsPerPage(WidgetTemplate::Charts, u"", 12) == 4);
  CHECK(itemsPerPage(WidgetTemplate::Stats, u"", 8) == 3);
  CHECK(itemsPerPage(WidgetTemplate::Stats, u"", 6) == 2);
  CHECK(itemsPerPage(WidgetTemplate::Gauges, u"ring", 3) == 1);
  CHECK(itemsPerPage(WidgetTemplate::Gauges, u"dial", 4) == 2);
  CHECK(itemsPerPage(WidgetTemplate::Gauges, u"ring", 6) == 3);
  CHECK(itemsPerPage(WidgetTemplate::Gauges, u"ring", 8) == 4);
  CHECK(itemsPerPage(WidgetTemplate::List, u"tiles", 4) == 1);
  CHECK(itemsPerPage(WidgetTemplate::List, u"tiles", 12) == 4);
  CHECK(itemsPerPage(WidgetTemplate::List, u"rows", 4) == 3);
  CHECK(itemsPerPage(WidgetTemplate::List, u"rows", 8) == 6);
  CHECK(itemsPerPage(WidgetTemplate::List, u"rows", 12) == 9);
  for (const auto kind : {WidgetTemplate::Media, WidgetTemplate::Status, WidgetTemplate::Timer})
    CHECK(itemsPerPage(kind, u"", 12) == 1);
}

TEST_CASE("a card has one page at least and four at most", "[widget-layout]") {
  CHECK(pageCount(0, 2) == 1);
  CHECK(pageCount(4, 2) == 2);
  CHECK(pageCount(5, 2) == 3);
  CHECK(pageCount(12, 1) == MAX_PAGES);
  CHECK(pageCount(3, 0) == 3);
}
