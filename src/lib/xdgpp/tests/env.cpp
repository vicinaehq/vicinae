#include <algorithm>
#include <array>
#include <xdgpp/xdgpp.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cstdlib>

namespace fs = std::filesystem;

static fs::path homeDir() {
  if (auto home = getenv("HOME")) { return home; }

  return {};
}

TEST_CASE("should have non empty dataDirs", XDGPP_GROUP) { REQUIRE_FALSE(xdgpp::dataDirs().empty()); }

TEST_CASE("should have non empty configDirs", XDGPP_GROUP) { REQUIRE_FALSE(xdgpp::configDirs().empty()); }

TEST_CASE("XDG_DATA_DIRS should provide spec-compliant defaults", XDGPP_GROUP) {
  unsetenv("XDG_DATA_DIRS");
  auto dirs = xdgpp::dataDirs();

  REQUIRE(std::ranges::contains(dirs, fs::path("/usr/local/share")));
  REQUIRE(std::ranges::contains(dirs, fs::path("/usr/share")));
}

TEST_CASE("XDG_CONFIG_DIRS should provide spec-compliant defaults", XDGPP_GROUP) {
  unsetenv("XDG_CONFIG_DIRS");
  auto dirs = xdgpp::configDirs();

  REQUIRE(std::ranges::contains(dirs, fs::path("/etc/xdg")));
}

TEST_CASE("XDG_CONFIG_HOME should provide a spec-compliant default", XDGPP_GROUP) {
  unsetenv("XDG_CONFIG_HOME");
  REQUIRE(xdgpp::configHome() == homeDir() / ".config");
}

TEST_CASE("XDG_DATA_HOME should provide a spec-compliant default", XDGPP_GROUP) {
  unsetenv("XDG_DATA_HOME");
  REQUIRE(xdgpp::dataHome() == homeDir() / ".local" / "share");
}

TEST_CASE("commonDataDirs should start with XDG_DATA_HOME", XDGPP_GROUP) {
  auto dirs = xdgpp::commonDataDirs();

  REQUIRE_FALSE(dirs.empty());
  REQUIRE(dirs.front() == xdgpp::dataHome());
}

TEST_CASE("should return nullopt if no XDG_RUNTIME_DIR is set", XDGPP_GROUP) {
  unsetenv("XDG_RUNTIME_DIR");
  REQUIRE_FALSE(xdgpp::runtimeDir().has_value());
}

TEST_CASE("empty entries in colon separated XDG variables should be skipped", XDGPP_GROUP) {
  setenv("XDG_DATA_DIRS", ":/a::/b:", 1);
  setenv("XDG_CONFIG_DIRS", "/etc/xdg::/opt/xdg", 1);
  setenv("XDG_CURRENT_DESKTOP", "niri::GNOME", 1);

  CHECK(xdgpp::dataDirs() == std::vector<fs::path>{"/a", "/b"});
  CHECK(xdgpp::configDirs() == std::vector<fs::path>{"/etc/xdg", "/opt/xdg"});
  CHECK(xdgpp::currentDesktop() == std::vector<std::string>{"niri", "GNOME"});

  unsetenv("XDG_DATA_DIRS");
  unsetenv("XDG_CONFIG_DIRS");
  unsetenv("XDG_CURRENT_DESKTOP");
}

static constexpr auto XDG_BASE_DIR_VARS =
    std::to_array<const char *>({"XDG_DATA_HOME", "XDG_CONFIG_HOME", "XDG_CACHE_HOME", "XDG_STATE_HOME",
                                 "XDG_DATA_DIRS", "XDG_CONFIG_DIRS"});

TEST_CASE("empty XDG base directory variables should fall back to spec-compliant defaults", XDGPP_GROUP) {
  for (const char *name : XDG_BASE_DIR_VARS) {
    setenv(name, "", 1);
  }

  CHECK(xdgpp::dataHome() == homeDir() / ".local" / "share");
  CHECK(xdgpp::configHome() == homeDir() / ".config");
  CHECK(xdgpp::cacheHome() == homeDir() / ".cache");
  CHECK(xdgpp::stateHome() == homeDir() / ".local" / "state");
  CHECK(std::ranges::contains(xdgpp::dataDirs(), fs::path("/usr/share")));
  CHECK(std::ranges::contains(xdgpp::configDirs(), fs::path("/etc/xdg")));

  for (const char *name : XDG_BASE_DIR_VARS) {
    unsetenv(name);
  }
}

TEST_CASE("resolutionDirs should list the directories holding each symlink on the way", XDGPP_GROUP) {
  const auto root = fs::canonical(fs::temp_directory_path()) / "xdgpp-resolution-dirs";
  fs::remove_all(root);
  fs::create_directories(root / "store" / "env1" / "share" / "applications");
  fs::create_directories(root / "profiles");
  fs::create_directories(root / "home");
  fs::create_directory_symlink(root / "store" / "env1", root / "profiles" / "profile-1-link");
  fs::create_directory_symlink("profile-1-link", root / "profiles" / "profile");
  fs::create_directory_symlink(root / "profiles" / "profile", root / "home" / ".nix-profile");
  fs::create_directory_symlink("../store/env1", root / "home" / "relative");
  fs::create_directory_symlink("loop", root / "home" / "loop");

  CHECK(xdgpp::resolutionDirs(root / "store" / "env1" / "share" / "applications").empty());
  CHECK(xdgpp::resolutionDirs(root / "home" / ".nix-profile" / "share" / "applications") ==
        std::vector<fs::path>{root / "home", root / "profiles", root / "profiles"});
  CHECK(xdgpp::resolutionDirs(root / "home" / "relative" / "share" / "applications") ==
        std::vector<fs::path>{root / "home"});
  CHECK(xdgpp::resolutionDirs(root / "home" / ".local" / "share" / "applications") ==
        std::vector<fs::path>{root / "home"});
  CHECK_FALSE(xdgpp::resolutionDirs(root / "home" / "loop" / "applications").empty());
  CHECK(xdgpp::resolutionDirs("relative/applications").empty());

  fs::remove_all(root);
}
