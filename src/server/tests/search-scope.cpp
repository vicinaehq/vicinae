#include <catch2/catch_test_macros.hpp>
#include "services/files-service/search-scope.hpp"

TEST_CASE("the closest listed directory decides", "[search-scope]") {
  FileSearchScope scope;
  scope.included = {"/a/", "/a/b/c/"};
  scope.excluded = {"/a/b/"};

  CHECK(scope.contains("/a/x"));
  CHECK_FALSE(scope.contains("/a/b/x"));
  CHECK(scope.contains("/a/b/c/x"));
  CHECK_FALSE(scope.contains("/other"));
}

TEST_CASE("excluded patterns apply at any depth", "[search-scope]") {
  FileSearchScope scope;
  scope.included = {"/a/"};
  scope.setExcludedPatterns(u" *.cmake, .pdf,/node_modules/ , /, draft?.txt, x[1]");

  CHECK(scope.contains("/a/main.cpp"));
  CHECK(scope.contains("/a/cmake"));
  CHECK(scope.contains("/a/my_node_modules/x"));
  CHECK(scope.contains("/a/draft10.txt"));
  CHECK_FALSE(scope.contains("/a/Qt.cmake"));
  CHECK_FALSE(scope.contains("/a/b/REPORT.PDF"));
  CHECK_FALSE(scope.contains("/a/node_modules"));
  CHECK_FALSE(scope.contains("/a/b/node_modules/c/x.js"));
  CHECK_FALSE(scope.contains("/a/draft1.txt"));
  CHECK_FALSE(scope.contains("/a/x[1]"));
}

TEST_CASE("an empty pattern list excludes nothing", "[search-scope]") {
  FileSearchScope scope;
  scope.setExcludedPatterns(u" , ");

  CHECK(scope.isUnrestricted());
  CHECK(scope.contains("/a/x.pdf"));
}
