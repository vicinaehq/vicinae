#include <catch2/catch_test_macros.hpp>
#include <QTemporaryDir>
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <vector>
#include "services/app-service/app-data.hpp"

namespace fs = std::filesystem;

namespace {

const app_data::Identity PROBE{.ids = {"com.vqa.probefake", "group.com.vqa.probefake"},
                               .names = {"Probe Fake"}};

void writeFile(const fs::path &path, std::size_t size) {
  fs::create_directories(path.parent_path());
  std::ofstream(path) << std::string(size, 'x');
}

} // namespace

TEST_CASE("bundle id matches exactly or followed by a dot, ignoring case") {
  CHECK(app_data::matches("com.vqa.probefake", PROBE));
  CHECK(app_data::matches("com.vqa.probefake.plist", PROBE));
  CHECK(app_data::matches("com.vqa.probefake.ShipIt", PROBE));
  CHECK(app_data::matches("com.vqa.probefake.ABCDEF.plist", PROBE));
  CHECK(app_data::matches("COM.VQA.PROBEFAKE.Upper", PROBE));
  CHECK(app_data::matches("group.com.vqa.probefake", PROBE));
  CHECK(app_data::matches("group.com.vqa.probefake.shared", PROBE));
}

TEST_CASE("another app sharing the bundle id as a prefix does not match") {
  CHECK_FALSE(app_data::matches("com.vqa.probefakebar", PROBE));
  CHECK_FALSE(app_data::matches("com.vqa.probefakebar.plist", PROBE));
  CHECK_FALSE(app_data::matches("group.com.vqa.probefakebar", PROBE));
  CHECK_FALSE(app_data::matches("x.com.vqa.probefake", PROBE));
  CHECK_FALSE(app_data::matches("com.vqa", PROBE));
  CHECK_FALSE(app_data::matches("ABCDE12345.com.vqa.probefake", PROBE));
}

TEST_CASE("app name matches only as the whole name, ignoring case") {
  CHECK(app_data::matches("Probe Fake", PROBE));
  CHECK(app_data::matches("probe fake", PROBE));
  CHECK_FALSE(app_data::matches("ProbeFake", PROBE));
  CHECK_FALSE(app_data::matches("Probe", PROBE));
  CHECK_FALSE(app_data::matches("Probe Fake Helper", PROBE));
  CHECK_FALSE(app_data::matches("Probe Fake.bak", PROBE));
}

TEST_CASE("app name matching ignores unicode normalization and case") {
  const app_data::Identity app{.names = {"Café"}};
  CHECK(app_data::matches("Café", app));
  CHECK(app_data::matches("CAFÉ", app));
}

TEST_CASE("empty ids and names never match") {
  const app_data::Identity empty{.ids = {""}, .names = {""}};
  CHECK_FALSE(app_data::matches("anything", empty));
  CHECK_FALSE(app_data::matches("", empty));
}

TEST_CASE("find returns matching direct children of the given folders only") {
  QTemporaryDir tmp;
  REQUIRE(tmp.isValid());
  const fs::path root = tmp.path().toStdString();

  writeFile(root / "Caches/com.vqa.probefake/cache.db", 10);
  writeFile(root / "Caches/com.vqa.probefakebar/cache.db", 10);
  writeFile(root / "Preferences/com.vqa.probefake.plist", 10);
  writeFile(root / "Application Support/Probe Fake/data", 10);
  writeFile(root / "Application Support/Other/com.vqa.probefake", 10);
  writeFile(root / "Logs/com.vqa.probefake.log", 10);

  constexpr auto dirs =
      std::to_array<std::string_view>({"Caches", "Preferences", "Application Support", "Missing"});
  auto found = app_data::find(root, dirs, PROBE);
  std::ranges::sort(found);

  const std::vector<fs::path> expected{
      root / "Application Support/Probe Fake",
      root / "Caches/com.vqa.probefake",
      root / "Preferences/com.vqa.probefake.plist",
  };
  CHECK(found == expected);
}

TEST_CASE("find returns symlinks without following them") {
  QTemporaryDir tmp;
  REQUIRE(tmp.isValid());
  const fs::path root = tmp.path().toStdString();

  writeFile(root / "elsewhere/file", 10);
  fs::create_directories(root / "Caches");
  fs::create_directory_symlink(root / "elsewhere", root / "Caches/com.vqa.probefake");

  constexpr auto dirs = std::to_array<std::string_view>({"Caches"});
  const auto found = app_data::find(root, dirs, PROBE);

  REQUIRE(found.size() == 1);
  CHECK(fs::is_symlink(found.front()));
}

TEST_CASE("diskUsage sums regular files without following symlinks") {
  QTemporaryDir tmp;
  REQUIRE(tmp.isValid());
  const fs::path root = tmp.path().toStdString();

  writeFile(root / "app/a", 100);
  writeFile(root / "app/nested/b", 50);
  writeFile(root / "outside/big", 1000);
  fs::create_directory_symlink(root / "outside", root / "app/link");

  CHECK(app_data::diskUsage(root / "app") == 150);
  CHECK(app_data::diskUsage(root / "app/a") == 100);
  CHECK(app_data::diskUsage(root / "app/link") == 0);
  CHECK(app_data::diskUsage(root / "missing") == 0);
}
