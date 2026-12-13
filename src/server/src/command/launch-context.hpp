#pragma once
#include <glaze/json/generic.hpp>

/**
 * Arbitrary JSON passed to a command when it is launched, kept out of command-types.hpp so that
 * the many headers using LaunchProps do not need glaze.
 */
struct LaunchContext {
  glz::generic data;
};
