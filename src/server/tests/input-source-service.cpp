#include <catch2/catch_test_macros.hpp>
#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "services/input-source/input-source-service.hpp"

namespace {

struct FakeState {
  std::vector<InputSource> sources{
      {.id = "us", .name = "U.S."},
      {.id = "abc", .name = "ABC"},
      {.id = "kana", .name = "Hiragana"},
  };
  std::optional<std::string> current = "kana";
  std::optional<std::string> ascii = "us";
  std::vector<std::string> selected;
};

class FakeInputSourceBackend : public AbstractInputSourceBackend {
public:
  explicit FakeInputSourceBackend(FakeState &state) : m_state(state) {}

  bool isSupported() const override { return true; }
  std::vector<InputSource> sources() const override { return m_state.sources; }
  std::optional<std::string> current() const override { return m_state.current; }
  std::optional<std::string> asciiCapable() const override { return m_state.ascii; }

  bool select(std::string_view id) override {
    if (!std::ranges::contains(m_state.sources, id, &InputSource::id)) return false;
    m_state.current = std::string{id};
    m_state.selected.emplace_back(id);
    return true;
  }

private:
  FakeState &m_state;
};

} // namespace

// NOLINTBEGIN(bugprone-throwing-static-initialization)
TEST_CASE("input source: the default backend reports unsupported outside macOS") {
  InputSourceService service;

  CHECK_FALSE(service.isSupported());
  CHECK(service.sources().empty());
  service.activate("ascii");
  service.deactivate(true);
}

TEST_CASE("input source: none and empty targets never switch") {
  FakeState state;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate(InputSourceService::NONE);
  service.activate("");
  service.deactivate(true);

  CHECK(state.selected.empty());
  CHECK(state.current == "kana");
}

TEST_CASE("input source: a source id is selected and restored") {
  FakeState state;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate("abc");
  CHECK(state.current == "abc");

  service.deactivate(true);
  CHECK(state.current == "kana");
  CHECK(state.selected == std::vector<std::string>{"abc", "kana"});
}

TEST_CASE("input source: nothing is restored unless asked") {
  FakeState state;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate("abc");
  service.deactivate(false);
  CHECK(state.current == "abc");

  service.deactivate(true);
  CHECK(state.current == "abc");
}

TEST_CASE("input source: ascii selects the backend's ASCII-capable source") {
  FakeState state;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate(InputSourceService::ASCII);
  CHECK(state.current == "us");

  service.deactivate(true);
  CHECK(state.current == "kana");
}

TEST_CASE("input source: ascii is a no-op when the current source already qualifies") {
  FakeState state;
  state.current = "abc";
  state.ascii = "abc";
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate(InputSourceService::ASCII);
  service.deactivate(true);

  CHECK(state.selected.empty());
}

TEST_CASE("input source: ascii is a no-op when the backend has no ASCII-capable source") {
  FakeState state;
  state.ascii = std::nullopt;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate(InputSourceService::ASCII);

  CHECK(state.selected.empty());
}

TEST_CASE("input source: already on the target means nothing to restore") {
  FakeState state;
  state.current = "abc";
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate("abc");
  state.current = "kana";
  service.deactivate(true);

  CHECK(state.selected.empty());
  CHECK(state.current == "kana");
}

TEST_CASE("input source: an unknown id leaves everything untouched") {
  FakeState state;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate("missing");
  service.deactivate(true);

  CHECK(state.selected.empty());
  CHECK(state.current == "kana");
}

TEST_CASE("input source: a manual switch while active is kept") {
  FakeState state;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate("abc");
  state.current = "us";
  service.deactivate(true);

  CHECK(state.current == "us");
  CHECK(state.selected == std::vector<std::string>{"abc"});
}

TEST_CASE("input source: activating twice restores the source from before the first") {
  FakeState state;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate("abc");
  service.activate("us");
  service.deactivate(true);

  CHECK(state.current == "kana");
}

TEST_CASE("input source: state does not leak into the next activation") {
  FakeState state;
  InputSourceService service(std::make_unique<FakeInputSourceBackend>(state));

  service.activate("abc");
  service.deactivate(true);
  state.current = "us";
  service.activate("abc");
  service.deactivate(true);

  CHECK(state.current == "us");
}
// NOLINTEND(bugprone-throwing-static-initialization)
