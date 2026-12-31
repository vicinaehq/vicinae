#include <catch2/catch_test_macros.hpp>
#include "services/files-service/path-completion.hpp"
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

class TempTree {
public:
  TempTree() {
    std::random_device rd;
    m_root = fs::temp_directory_path() / ("vicinae-path-completion-" + std::to_string(rd()));
    fs::create_directories(m_root);
  }
  ~TempTree() {
    std::error_code ec;
    fs::remove_all(m_root, ec);
  }
  TempTree(const TempTree &) = delete;
  TempTree &operator=(const TempTree &) = delete;

  void dir(const std::string &name) const { fs::create_directories(m_root / name); }
  void file(const std::string &name) const { std::ofstream(m_root / name) << "x"; }
  const fs::path &root() const { return m_root; }

private:
  fs::path m_root;
};

std::vector<std::string> names(const std::vector<path_completion::Entry> &entries) {
  std::vector<std::string> out;
  out.reserve(entries.size());
  for (const auto &e : entries)
    out.push_back(e.path.filename().string());
  return out;
}

} // namespace

// NOLINTBEGIN(bugprone-throwing-static-initialization)
TEST_CASE("parse splits path-like queries into directory and partial name") {
  using path_completion::Query;
  fs::path const home = "/home/user";

  REQUIRE(path_completion::parse("/", home) == Query{.directory = "/", .partial = ""});
  REQUIRE(path_completion::parse("/usr", home) == Query{.directory = "/", .partial = "usr"});
  REQUIRE(path_completion::parse("~", home) == Query{.directory = "/home/user/", .partial = ""});
  REQUIRE(path_completion::parse("~/devel/", home) == Query{.directory = "/home/user/devel/", .partial = ""});
  REQUIRE(path_completion::parse("~/devel/ru", home) ==
          Query{.directory = "/home/user/devel", .partial = "ru"});
}

TEST_CASE("parse rejects queries that are not absolute or home paths") {
  fs::path const home = "/home/user";
  REQUIRE_FALSE(path_completion::parse("", home));
  REQUIRE_FALSE(path_completion::parse("devel", home));
  REQUIRE_FALSE(path_completion::parse("devel/runaway", home));
  REQUIRE_FALSE(path_completion::parse("~bob", home));
  REQUIRE_FALSE(path_completion::parse("https://example.com", home));
}

TEST_CASE("complete lists directories first, then files, ignoring case, without hidden entries") {
  TempTree const t;
  t.dir("runaway");
  t.dir("Beta");
  t.dir("alpha");
  t.dir(".config");
  t.file("readme.md");
  t.file("notes.txt");

  auto entries = path_completion::complete({.directory = t.root(), .partial = ""});
  REQUIRE(names(entries) == std::vector<std::string>{"alpha", "Beta", "runaway", "notes.txt", "readme.md"});
  REQUIRE(entries.at(0).isDirectory);
  REQUIRE_FALSE(entries.at(3).isDirectory);
}

TEST_CASE("complete fuzzy-matches the partial name") {
  TempTree const t;
  t.dir("runaway");
  t.dir("rust");
  t.file("notes.txt");

  REQUIRE(names(path_completion::complete({.directory = t.root(), .partial = "rnwy"})) ==
          std::vector<std::string>{"runaway"});
  REQUIRE(names(path_completion::complete({.directory = t.root(), .partial = "RUNA"})) ==
          std::vector<std::string>{"runaway"});
  REQUIRE(path_completion::complete({.directory = t.root(), .partial = "zzz"}).empty());

  auto ranked = names(path_completion::complete({.directory = t.root(), .partial = "rust"}));
  REQUIRE_FALSE(ranked.empty());
  REQUIRE(ranked.front() == "rust");
}

TEST_CASE("complete includes hidden entries when the partial name starts with a dot") {
  TempTree const t;
  t.dir(".config");
  t.dir("config");

  auto found = names(path_completion::complete({.directory = t.root(), .partial = ".con"}));
  REQUIRE(found.front() == ".config");
}

TEST_CASE("complete applies the limit and tolerates missing directories") {
  TempTree const t;
  t.dir("a");
  t.dir("b");
  t.dir("c");

  REQUIRE(path_completion::complete({.directory = t.root(), .partial = ""}, 2).size() == 2);
  REQUIRE(path_completion::complete({.directory = t.root() / "missing", .partial = ""}).empty());
}
// NOLINTEND(bugprone-throwing-static-initialization)
