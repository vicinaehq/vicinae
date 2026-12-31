#include <catch2/catch_test_macros.hpp>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <fstream>
#include <QtGlobal>
#include "builtins/file/directory-browser.hpp"

#ifdef Q_OS_UNIX
#include <unistd.h>
#endif

namespace fs = std::filesystem;
using namespace file_browser;

namespace {

class TempDir {
public:
  TempDir() {
    static std::atomic<int> counter = 0;
    auto const stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    m_path = fs::temp_directory_path() /
             ("vicinae-dirbrowser-" + std::to_string(stamp) + "-" + std::to_string(counter.fetch_add(1)));
    fs::create_directories(m_path);
  }

  ~TempDir() {
    std::error_code ec;
    fs::permissions(m_path, fs::perms::owner_all, fs::perm_options::add, ec);
    fs::remove_all(m_path, ec);
  }

  TempDir(const TempDir &) = delete;
  TempDir &operator=(const TempDir &) = delete;

  const fs::path &path() const { return m_path; }

  fs::path mkdir(const std::string &relative) const {
    auto const dir = m_path / relative;
    fs::create_directories(dir);
    return dir;
  }

  fs::path touch(const std::string &relative) const {
    auto const file = m_path / relative;
    fs::create_directories(file.parent_path());
    std::ofstream{file} << "x";
    return file;
  }

private:
  fs::path m_path;
};

std::vector<std::string> namesOf(const Listing &listing) {
  std::vector<std::string> names;
  for (auto &&entry : listing.entries) {
    names.emplace_back(entry.name);
  }
  return names;
}

std::vector<std::string> namesAt(std::span<const Entry> entries, const std::vector<std::size_t> &indexes) {
  std::vector<std::string> names;
  for (auto const i : indexes) {
    names.emplace_back(entries[i].name);
  }
  return names;
}

Entry makeEntry(std::string name, bool isDirectory = false) {
  Entry entry;
  entry.path = fs::path("/virtual") / name;
  entry.isDirectory = isDirectory;
  entry.isHidden = name.starts_with('.');
  entry.name = std::move(name);
  return entry;
}

using Names = std::vector<std::string>;

} // namespace

TEST_CASE("normalizeDirectory drops trailing separators and dot segments", "[normalize-directory]") {
  CHECK(normalizeDirectory("/home/marco/docs/") == fs::path("/home/marco/docs"));
  CHECK(normalizeDirectory("/home/marco/./docs/../music") == fs::path("/home/marco/music"));
  CHECK(normalizeDirectory("/home/marco/docs") == fs::path("/home/marco/docs"));
}

TEST_CASE("normalizeDirectory leaves the parent reachable", "[normalize-directory]") {
  CHECK(normalizeDirectory("/home/marco/docs/").parent_path() == fs::path("/home/marco"));
  CHECK(normalizeDirectory("/") == fs::path("/"));
  CHECK(normalizeDirectory("/").parent_path() == fs::path("/"));
}

TEST_CASE("listDirectory returns immediate children only", "[list-directory]") {
  TempDir tmp;
  tmp.touch("top.txt");
  tmp.touch("sub/nested.txt");
  tmp.mkdir("sub/deeper");

  auto const listing = listDirectory(tmp.path());

  CHECK_FALSE(listing.error);
  CHECK_FALSE(listing.truncated);
  CHECK(namesOf(listing) == Names{"sub", "top.txt"});
}

TEST_CASE("listDirectory sorts directories first, then case-insensitively", "[list-directory]") {
  TempDir tmp;
  tmp.touch("banana.txt");
  tmp.touch("Apple.txt");
  tmp.touch("cherry.txt");
  tmp.mkdir("zeta");
  tmp.mkdir("Alpha");

  auto const listing = listDirectory(tmp.path());

  CHECK(namesOf(listing) == Names{"Alpha", "zeta", "Apple.txt", "banana.txt", "cherry.txt"});
  CHECK(listing.entries[0].isDirectory);
  CHECK(listing.entries[1].isDirectory);
  CHECK_FALSE(listing.entries[2].isDirectory);
}

TEST_CASE("listDirectory reports full paths", "[list-directory]") {
  TempDir tmp;
  auto const file = tmp.touch("a.txt");

  auto const listing = listDirectory(tmp.path());

  REQUIRE(listing.entries.size() == 1);
  CHECK(listing.entries[0].path == file);
}

TEST_CASE("listDirectory handles empty directories", "[list-directory]") {
  TempDir tmp;
  auto const empty = tmp.mkdir("empty");

  auto const listing = listDirectory(empty);

  CHECK_FALSE(listing.error);
  CHECK_FALSE(listing.truncated);
  CHECK(listing.entries.empty());
}

TEST_CASE("listDirectory reports an error for missing paths and regular files", "[list-directory]") {
  TempDir tmp;
  auto const file = tmp.touch("file.txt");

  auto const missing = listDirectory(tmp.path() / "missing");
  CHECK(missing.error);
  CHECK(missing.entries.empty());

  auto const notADirectory = listDirectory(file);
  CHECK(notADirectory.error);
  CHECK(notADirectory.entries.empty());
}

#ifdef Q_OS_UNIX
TEST_CASE("listDirectory reports permission errors without throwing", "[list-directory]") {
  if (geteuid() == 0) SKIP("permission checks are bypassed for root");

  TempDir tmp;
  auto const locked = tmp.mkdir("locked");
  tmp.touch("locked/secret.txt");
  fs::permissions(locked, fs::perms::none);

  auto const listing = listDirectory(locked);

  CHECK(listing.error == std::errc::permission_denied);
  CHECK(listing.entries.empty());
}

TEST_CASE("listDirectory lists symlinks and follows them for the directory check", "[list-directory]") {
  TempDir tmp;
  auto const realDir = tmp.mkdir("real");
  auto const realFile = tmp.touch("file.txt");
  fs::create_directory_symlink(realDir, tmp.path() / "link-to-dir");
  fs::create_symlink(realFile, tmp.path() / "link-to-file");
  fs::create_symlink(tmp.path() / "nowhere", tmp.path() / "broken-link");

  auto const listing = listDirectory(tmp.path());

  auto const find = [&](std::string_view name) -> const Entry * {
    auto const it = std::ranges::find(listing.entries, name, &Entry::name);
    return it == listing.entries.end() ? nullptr : &*it;
  };

  REQUIRE(find("link-to-dir"));
  CHECK(find("link-to-dir")->isDirectory);
  REQUIRE(find("link-to-file"));
  CHECK_FALSE(find("link-to-file")->isDirectory);
  REQUIRE(find("broken-link"));
  CHECK_FALSE(find("broken-link")->isDirectory);
  CHECK_FALSE(listing.error);
}

TEST_CASE("listDirectory survives a symlink loop", "[list-directory]") {
  TempDir tmp;
  fs::create_directory_symlink(tmp.path(), tmp.path() / "loop");

  auto const listing = listDirectory(tmp.path());

  CHECK_FALSE(listing.error);
  CHECK(namesOf(listing) == Names{"loop"});
}
#endif

TEST_CASE("listDirectory flags dotfiles as hidden", "[list-directory]") {
  TempDir tmp;
  tmp.touch(".env");
  tmp.mkdir(".git");
  tmp.touch("visible.txt");

  auto const listing = listDirectory(tmp.path());

  REQUIRE(listing.entries.size() == 3);
  for (auto &&entry : listing.entries) {
    CHECK(entry.isHidden == entry.name.starts_with('.'));
  }
}

TEST_CASE("listDirectory truncates very large directories", "[list-directory]") {
  TempDir tmp;
  for (int i = 0; i < 12; ++i) {
    tmp.touch("file-" + std::to_string(i));
  }

  SECTION("above the limit") {
    auto const listing = listDirectory(tmp.path(), 5);

    CHECK(listing.truncated);
    CHECK(listing.entries.size() == 5);
    CHECK_FALSE(listing.error);
  }

  SECTION("exactly at the limit") {
    auto const listing = listDirectory(tmp.path(), 12);

    CHECK_FALSE(listing.truncated);
    CHECK(listing.entries.size() == 12);
  }
}

TEST_CASE("listDirectory preserves non-ASCII names", "[list-directory]") {
  TempDir tmp;
  auto const name = std::string{"r\xC3\xA9sum\xC3\xA9 \xE6\x97\xA5\xE6\x9C\xAC.txt"};
  tmp.touch(name);

  auto const listing = listDirectory(tmp.path());

  REQUIRE(listing.entries.size() == 1);
  CHECK(listing.entries[0].name == name);
}

TEST_CASE("filterEntries with an empty query keeps the listing order and hides dotfiles",
          "[filter-entries]") {
  std::vector<Entry> const entries{makeEntry("src", true), makeEntry(".git", true), makeEntry(".env"),
                                   makeEntry("README.md"), makeEntry("main.cpp")};

  auto const result = filterEntries(entries, "");

  CHECK(namesAt(entries, result) == Names{"src", "README.md", "main.cpp"});
  CHECK(namesAt(entries, filterEntries(entries, "   ")) == Names{"src", "README.md", "main.cpp"});
}

TEST_CASE("filterEntries fuzzy matches names", "[filter-entries]") {
  std::vector<Entry> const entries{makeEntry("src", true), makeEntry("README.md"), makeEntry("main.cpp"),
                                   makeEntry("CMakeLists.txt")};

  CHECK(namesAt(entries, filterEntries(entries, "rdm")) == Names{"README.md"});
  CHECK(namesAt(entries, filterEntries(entries, "cmake")) == Names{"CMakeLists.txt"});
  CHECK(namesAt(entries, filterEntries(entries, "  main  ")) == Names{"main.cpp"});
  CHECK(filterEntries(entries, "zzzzqx").empty());
}

TEST_CASE("filterEntries ranks better matches first", "[filter-entries]") {
  std::vector<Entry> const entries{makeEntry("a-long-name-with-config-inside.txt"), makeEntry("config.toml")};

  auto const result = filterEntries(entries, "config");

  REQUIRE(result.size() == 2);
  CHECK(entries[result[0]].name == "config.toml");
}

TEST_CASE("filterEntries only reveals dotfiles for dot queries", "[filter-entries]") {
  std::vector<Entry> const entries{makeEntry(".env"), makeEntry(".gitignore"), makeEntry("environment.txt")};

  CHECK(namesAt(entries, filterEntries(entries, "env")) == Names{"environment.txt"});
  CHECK(namesAt(entries, filterEntries(entries, ".env")) == Names{".env"});
  CHECK_FALSE(filterEntries(entries, ".git").empty());
}

TEST_CASE("filterEntries honours the category filter", "[filter-entries]") {
  std::vector<Entry> const entries{makeEntry("photos", true), makeEntry("photo.png"), makeEntry("notes.pdf"),
                                   makeEntry("song.mp3")};

  CHECK(namesAt(entries, filterEntries(entries, "", vicinae::FileCategory::Directory)) == Names{"photos"});
  CHECK(namesAt(entries, filterEntries(entries, "", vicinae::FileCategory::Image)) == Names{"photo.png"});
  CHECK(namesAt(entries, filterEntries(entries, "pho", vicinae::FileCategory::Image)) == Names{"photo.png"});
  CHECK(filterEntries(entries, "", vicinae::FileCategory::Video).empty());
}

TEST_CASE("filterEntries does not cap how many entries are returned", "[filter-entries]") {
  constexpr std::size_t COUNT = 1500;
  std::vector<Entry> entries;
  entries.reserve(COUNT);
  for (std::size_t i = 0; i < COUNT; ++i) {
    entries.emplace_back(makeEntry("file-" + std::to_string(i) + ".txt"));
  }

  CHECK(filterEntries(entries, "").size() == COUNT);
  CHECK(filterEntries(entries, "file").size() == COUNT);
}

TEST_CASE("filterEntries on an empty listing returns nothing", "[filter-entries]") {
  std::vector<Entry> const entries;

  CHECK(filterEntries(entries, "").empty());
  CHECK(filterEntries(entries, "anything").empty());
}

TEST_CASE("browsing a real directory end to end", "[filter-entries][list-directory]") {
  TempDir tmp;
  auto const documents = tmp.mkdir("Documents");
  tmp.touch("Documents/report.pdf");
  tmp.touch("budget.xlsx");
  tmp.touch(".hidden");

  auto listing = listDirectory(tmp.path());
  CHECK(namesAt(listing.entries, filterEntries(listing.entries, "")) == Names{"Documents", "budget.xlsx"});
  CHECK(namesAt(listing.entries, filterEntries(listing.entries, "bud")) == Names{"budget.xlsx"});

  listing = listDirectory(documents);
  CHECK(namesAt(listing.entries, filterEntries(listing.entries, "")) == Names{"report.pdf"});
  CHECK(normalizeDirectory(documents).parent_path() == tmp.path());
}
