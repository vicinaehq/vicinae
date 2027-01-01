#pragma once
#include <optional>
#include <span>
#include "services/window-manager/abstract-window-manager.hpp"

namespace wm {

enum class LayoutAction {
  LeftHalf,
  RightHalf,
  TopHalf,
  BottomHalf,
  TopLeftQuarter,
  TopRightQuarter,
  BottomLeftQuarter,
  BottomRightQuarter,
  FirstThird,
  CenterThird,
  LastThird,
  FirstTwoThirds,
  LastTwoThirds,
  Maximize,
  AlmostMaximize,
  Center,
  NextDisplay,
  PreviousDisplay,
  Restore,
};

QRect usableScreenBounds(const AbstractWindowManager::Screen &screen);

const AbstractWindowManager::Screen *
findScreenForBounds(std::span<const AbstractWindowManager::Screen> screens,
                    const std::optional<AbstractWindowManager::WindowBounds> &bounds);

std::optional<AbstractWindowManager::WindowBounds>
computeLayoutBounds(LayoutAction action,
                    const std::optional<AbstractWindowManager::WindowBounds> &currentBounds,
                    std::span<const AbstractWindowManager::Screen> screens);

} // namespace wm
