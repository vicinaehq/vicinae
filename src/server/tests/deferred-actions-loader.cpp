#include <catch2/catch_test_macros.hpp>
#include <QCoreApplication>
#include <array>
#include <string>
#include <vector>
#include "extension/views/deferred-actions-loader.hpp"

namespace {

using Handlers = std::vector<std::string>;

struct Harness {
  Harness() {
    QObject::connect(&loader, &DeferredActionsLoader::requested, &loader,
                     [this](const Handlers &toMount, const Handlers &toRelease) {
                       mount = toMount;
                       release = toRelease;
                       ++requests;
                     });
  }

  // the loader starts a timer, which needs an application
  int argc = 0;
  QCoreApplication app{argc, nullptr};
  DeferredActionsLoader loader;
  Handlers mount;
  Handlers release;
  int requests = 0;
};

} // namespace

TEST_CASE("panels near the selection are requested once") {
  Harness h;
  const DeferredActions a{.handler = "a"};
  const DeferredActions b{.handler = "b"};
  const std::array near{&a, &b};

  h.loader.sync(&a, near, {});
  REQUIRE(h.mount == Handlers{"a", "b"});
  REQUIRE(h.release.empty());
  REQUIRE(h.loader.pending());

  h.loader.sync(&a, near, {});
  REQUIRE(h.requests == 1);
}

TEST_CASE("a loaded panel is neither requested nor pending") {
  Harness h;
  const DeferredActions a{.handler = "a", .mounted = true};
  const std::array near{&a};

  h.loader.sync(&a, near, {});
  REQUIRE(h.requests == 0);
  REQUIRE_FALSE(h.loader.pending());
}

TEST_CASE("a panel further away is kept only if it was requested") {
  Harness h;
  const DeferredActions a{.handler = "a"};
  const DeferredActions b{.handler = "b"};
  const DeferredActions c{.handler = "c"};
  const std::array both{&a, &b};
  const std::array onlyB{&b};
  const std::array farAC{&a, &c};

  h.loader.sync(&a, both, {});
  h.loader.sync(&b, onlyB, farAC);
  REQUIRE(h.requests == 1);

  h.loader.sync(&b, onlyB, {});
  REQUIRE(h.requests == 2);
  REQUIRE(h.mount.empty());
  REQUIRE(h.release == Handlers{"a"});
}

TEST_CASE("a panel the extension already loaded is released once out of reach") {
  Harness h;
  const DeferredActions a{.handler = "a", .mounted = true};
  const DeferredActions b{.handler = "b", .mounted = true};
  const std::array nearB{&b};
  const std::array farA{&a};

  h.loader.sync(&b, nearB, farA);
  REQUIRE(h.requests == 0);

  h.loader.sync(&b, nearB, {});
  REQUIRE(h.release == Handlers{"a"});
}

TEST_CASE("nothing is pending once the selection is cleared") {
  Harness h;
  const DeferredActions a{.handler = "a"};
  const std::array near{&a};

  h.loader.sync(&a, near, {});
  REQUIRE(h.loader.pending());

  h.loader.selectionCleared();
  REQUIRE_FALSE(h.loader.pending());
}
