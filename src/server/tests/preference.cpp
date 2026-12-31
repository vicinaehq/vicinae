#include <catch2/catch_test_macros.hpp>
#include "command/preference.hpp"

TEST_CASE("storedValue keeps an object stored under a custom preference") {
  const auto pref = Preference::custom("providers", "AISettingsPage");
  PreferenceValues values;
  values["providers"] = glz::generic::object_t{{"opencode", glz::generic::object_t{{"type", "opencode"}}}};

  const auto *stored = preferences::storedValue(values, pref);
  REQUIRE(stored != nullptr);
  REQUIRE(stored->is_object());
  REQUIRE(stored->get_object().contains("opencode"));
}

TEST_CASE("storedValue ignores an object stored under a non-custom preference") {
  const auto pref = Preference::makeText("path");
  PreferenceValues values;
  values["path"] = glz::generic::object_t{{"linux", "~/notes"}, {"macOS", "~/Documents/notes"}};

  REQUIRE(preferences::storedValue(values, pref) == nullptr);
}

TEST_CASE("storedValue keeps a scalar value and returns null when nothing is stored") {
  const auto pref = Preference::makeText("path");
  PreferenceValues values;
  REQUIRE(preferences::storedValue(values, pref) == nullptr);

  values["path"] = "~/notes";
  const auto *stored = preferences::storedValue(values, pref);
  REQUIRE(stored != nullptr);
  REQUIRE(stored->get_string() == "~/notes");
}
