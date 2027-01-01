#include "window-layout.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

namespace wm {

namespace {

using Screen = AbstractWindowManager::Screen;
using WindowBounds = AbstractWindowManager::WindowBounds;

std::int64_t intersectionArea(const QRect &a, const QRect &b) {
  const QRect overlap = a.intersected(b);
  if (overlap.isEmpty()) return 0;
  return static_cast<std::int64_t>(overlap.width()) * static_cast<std::int64_t>(overlap.height());
}

WindowBounds rectToBounds(int x, int y, int width, int height) {
  return WindowBounds{.x = static_cast<std::int32_t>(x),
                      .y = static_cast<std::int32_t>(y),
                      .width = static_cast<std::int32_t>(std::max(1, width)),
                      .height = static_cast<std::int32_t>(std::max(1, height))};
}

std::optional<WindowBounds> computeDisplayMove(std::span<const Screen> screens, const Screen &source,
                                               const std::optional<WindowBounds> &currentBounds, int step) {
  if (screens.size() < 2) return std::nullopt;

  std::vector<std::size_t> order(screens.size());
  std::iota(order.begin(), order.end(), std::size_t{0});
  std::ranges::sort(order, [&](std::size_t a, std::size_t b) {
    const QRect &ra = screens[a].bounds;
    const QRect &rb = screens[b].bounds;
    if (ra.x() != rb.x()) return ra.x() < rb.x();
    return ra.y() < rb.y();
  });

  const auto sourceIndex = static_cast<std::size_t>(&source - screens.data());
  auto it = std::ranges::find(order, sourceIndex);
  if (it == order.end()) return std::nullopt;

  const auto pos = static_cast<std::ptrdiff_t>(it - order.begin());
  const auto count = static_cast<std::ptrdiff_t>(order.size());
  const auto nextPos = ((pos + step) % count + count) % count;
  const QRect srcWork = usableScreenBounds(source);
  const QRect dstWork = usableScreenBounds(screens[order[static_cast<std::size_t>(nextPos)]]);
  if (srcWork.isEmpty() || dstWork.isEmpty()) return std::nullopt;

  if (!currentBounds || currentBounds->width <= 0 || currentBounds->height <= 0) {
    return rectToBounds(dstWork.x(), dstWork.y(), dstWork.width(), dstWork.height());
  }

  const double relX =
      static_cast<double>(currentBounds->x - srcWork.x()) / static_cast<double>(srcWork.width());
  const double relY =
      static_cast<double>(currentBounds->y - srcWork.y()) / static_cast<double>(srcWork.height());
  const double relW = static_cast<double>(currentBounds->width) / static_cast<double>(srcWork.width());
  const double relH = static_cast<double>(currentBounds->height) / static_cast<double>(srcWork.height());

  const int dstW = std::clamp(static_cast<int>(std::lround(relW * dstWork.width())), 1, dstWork.width());
  const int dstH = std::clamp(static_cast<int>(std::lround(relH * dstWork.height())), 1, dstWork.height());
  const int dstX = std::clamp(dstWork.x() + static_cast<int>(std::lround(relX * dstWork.width())),
                              dstWork.x(), dstWork.x() + dstWork.width() - dstW);
  const int dstY = std::clamp(dstWork.y() + static_cast<int>(std::lround(relY * dstWork.height())),
                              dstWork.y(), dstWork.y() + dstWork.height() - dstH);

  return rectToBounds(dstX, dstY, dstW, dstH);
}

} // namespace

QRect usableScreenBounds(const Screen &screen) {
  return screen.availableBounds.isEmpty() ? screen.bounds : screen.availableBounds;
}

const Screen *findScreenForBounds(std::span<const Screen> screens,
                                  const std::optional<WindowBounds> &bounds) {
  if (screens.empty()) return nullptr;

  if (bounds && bounds->width > 0 && bounds->height > 0) {
    const QRect winRect(bounds->x, bounds->y, bounds->width, bounds->height);
    const Screen *best = nullptr;
    std::int64_t bestArea = 0;

    for (const auto &screen : screens) {
      const std::int64_t area = intersectionArea(winRect, screen.bounds);
      if (area > bestArea) {
        bestArea = area;
        best = &screen;
      }
    }
    if (best) return best;
  }

  for (const auto &screen : screens) {
    if (screen.active) return &screen;
  }

  return &screens.front();
}

std::optional<WindowBounds> computeLayoutBounds(LayoutAction action,
                                                const std::optional<WindowBounds> &currentBounds,
                                                std::span<const Screen> screens) {
  if (action == LayoutAction::Restore) return std::nullopt;

  const Screen *screen = findScreenForBounds(screens, currentBounds);
  if (!screen) return std::nullopt;

  if (action == LayoutAction::NextDisplay) { return computeDisplayMove(screens, *screen, currentBounds, 1); }
  if (action == LayoutAction::PreviousDisplay) {
    return computeDisplayMove(screens, *screen, currentBounds, -1);
  }

  const QRect work = usableScreenBounds(*screen);
  if (work.isEmpty()) return std::nullopt;

  const int left = work.x();
  const int top = work.y();
  const int width = work.width();
  const int height = work.height();
  const int halfW = width / 2;
  const int rightW = width - halfW;
  const int halfH = height / 2;
  const int bottomH = height - halfH;
  const int thirdW = width / 3;
  const int twoThirdsW = (width * 2) / 3;

  switch (action) {
  case LayoutAction::LeftHalf:
    return rectToBounds(left, top, halfW, height);
  case LayoutAction::RightHalf:
    return rectToBounds(left + halfW, top, rightW, height);
  case LayoutAction::TopHalf:
    return rectToBounds(left, top, width, halfH);
  case LayoutAction::BottomHalf:
    return rectToBounds(left, top + halfH, width, bottomH);
  case LayoutAction::TopLeftQuarter:
    return rectToBounds(left, top, halfW, halfH);
  case LayoutAction::TopRightQuarter:
    return rectToBounds(left + halfW, top, rightW, halfH);
  case LayoutAction::BottomLeftQuarter:
    return rectToBounds(left, top + halfH, halfW, bottomH);
  case LayoutAction::BottomRightQuarter:
    return rectToBounds(left + halfW, top + halfH, rightW, bottomH);
  case LayoutAction::FirstThird:
    return rectToBounds(left, top, thirdW, height);
  case LayoutAction::CenterThird:
    return rectToBounds(left + thirdW, top, twoThirdsW - thirdW, height);
  case LayoutAction::LastThird:
    return rectToBounds(left + twoThirdsW, top, width - twoThirdsW, height);
  case LayoutAction::FirstTwoThirds:
    return rectToBounds(left, top, twoThirdsW, height);
  case LayoutAction::LastTwoThirds:
    return rectToBounds(left + thirdW, top, width - thirdW, height);
  case LayoutAction::Maximize:
    return rectToBounds(left, top, width, height);
  case LayoutAction::AlmostMaximize: {
    const int targetW = std::max(1, (width * 9) / 10);
    const int targetH = std::max(1, (height * 9) / 10);
    return rectToBounds(left + (width - targetW) / 2, top + (height - targetH) / 2, targetW, targetH);
  }
  case LayoutAction::Center: {
    const int targetW =
        currentBounds && currentBounds->width > 0 ? std::min(currentBounds->width, width) : twoThirdsW;
    const int targetH = currentBounds && currentBounds->height > 0 ? std::min(currentBounds->height, height)
                                                                   : (height * 2) / 3;
    return rectToBounds(left + (width - targetW) / 2, top + (height - targetH) / 2, targetW, targetH);
  }
  case LayoutAction::NextDisplay:
  case LayoutAction::PreviousDisplay:
  case LayoutAction::Restore:
    return std::nullopt;
  }

  return std::nullopt;
}

} // namespace wm
