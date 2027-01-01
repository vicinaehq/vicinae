#include <QTest>
#include "builtins/wm/window-layout.hpp"

using Screen = AbstractWindowManager::Screen;
using WindowBounds = AbstractWindowManager::WindowBounds;
using wm::LayoutAction;

namespace {

Screen makeScreen(QString name, QRect bounds, QRect availableBounds = {}, bool active = false) {
  return Screen{.name = std::move(name),
                .bounds = bounds,
                .availableBounds = availableBounds,
                .physicalResolution = bounds.size(),
                .active = active};
}

} // namespace

class WindowLayoutTest : public QObject {
  Q_OBJECT

private slots:
  void halvesCoverAvailableBoundsWithoutGaps() {
    const std::vector<Screen> screens = {
        makeScreen("Main", QRect(0, 0, 1441, 901), QRect(0, 25, 1441, 801), true)};
    const WindowBounds current{100, 100, 800, 600};

    auto left = wm::computeLayoutBounds(LayoutAction::LeftHalf, current, screens);
    auto right = wm::computeLayoutBounds(LayoutAction::RightHalf, current, screens);
    auto top = wm::computeLayoutBounds(LayoutAction::TopHalf, current, screens);
    auto bottom = wm::computeLayoutBounds(LayoutAction::BottomHalf, current, screens);

    QVERIFY(left && right && top && bottom);
    QCOMPARE(*left, (WindowBounds{0, 25, 720, 801}));
    QCOMPARE(*right, (WindowBounds{720, 25, 721, 801}));
    QCOMPARE(left->width + right->width, 1441);

    QCOMPARE(*top, (WindowBounds{0, 25, 1441, 400}));
    QCOMPARE(*bottom, (WindowBounds{0, 425, 1441, 401}));
    QCOMPARE(top->height + bottom->height, 801);
  }

  void quartersCoverAvailableBounds() {
    const std::vector<Screen> screens = {
        makeScreen("Main", QRect(0, 0, 1600, 1000), QRect(0, 30, 1600, 920), true)};

    auto tl = wm::computeLayoutBounds(LayoutAction::TopLeftQuarter, std::nullopt, screens);
    auto tr = wm::computeLayoutBounds(LayoutAction::TopRightQuarter, std::nullopt, screens);
    auto bl = wm::computeLayoutBounds(LayoutAction::BottomLeftQuarter, std::nullopt, screens);
    auto br = wm::computeLayoutBounds(LayoutAction::BottomRightQuarter, std::nullopt, screens);

    QVERIFY(tl && tr && bl && br);
    QCOMPARE(*tl, (WindowBounds{0, 30, 800, 460}));
    QCOMPARE(*tr, (WindowBounds{800, 30, 800, 460}));
    QCOMPARE(*bl, (WindowBounds{0, 490, 800, 460}));
    QCOMPARE(*br, (WindowBounds{800, 490, 800, 460}));
  }

  void thirdsAndTwoThirdsPartitionExactWidth() {
    const std::vector<Screen> screens = {
        makeScreen("Main", QRect(0, 0, 1920, 1080), QRect(0, 28, 1920, 1000), true)};

    auto first = wm::computeLayoutBounds(LayoutAction::FirstThird, std::nullopt, screens);
    auto center = wm::computeLayoutBounds(LayoutAction::CenterThird, std::nullopt, screens);
    auto last = wm::computeLayoutBounds(LayoutAction::LastThird, std::nullopt, screens);
    auto firstTwo = wm::computeLayoutBounds(LayoutAction::FirstTwoThirds, std::nullopt, screens);
    auto lastTwo = wm::computeLayoutBounds(LayoutAction::LastTwoThirds, std::nullopt, screens);

    QVERIFY(first && center && last && firstTwo && lastTwo);
    QCOMPARE(*first, (WindowBounds{0, 28, 640, 1000}));
    QCOMPARE(*center, (WindowBounds{640, 28, 640, 1000}));
    QCOMPARE(*last, (WindowBounds{1280, 28, 640, 1000}));
    QCOMPARE(*firstTwo, (WindowBounds{0, 28, 1280, 1000}));
    QCOMPARE(*lastTwo, (WindowBounds{640, 28, 1280, 1000}));
  }

  void maximizeAlmostMaximizeAndCenter() {
    const std::vector<Screen> screens = {
        makeScreen("Main", QRect(0, 0, 1000, 800), QRect(0, 20, 1000, 700), true)};

    auto max = wm::computeLayoutBounds(LayoutAction::Maximize, std::nullopt, screens);
    auto almost = wm::computeLayoutBounds(LayoutAction::AlmostMaximize, std::nullopt, screens);
    auto centered = wm::computeLayoutBounds(LayoutAction::Center, WindowBounds{10, 20, 400, 300}, screens);
    auto clampedCenter =
        wm::computeLayoutBounds(LayoutAction::Center, WindowBounds{10, 20, 1500, 900}, screens);

    QVERIFY(max && almost && centered && clampedCenter);
    QCOMPARE(*max, (WindowBounds{0, 20, 1000, 700}));
    QCOMPARE(*almost, (WindowBounds{50, 55, 900, 630}));
    QCOMPARE(*centered, (WindowBounds{300, 220, 400, 300}));
    QCOMPARE(*clampedCenter, (WindowBounds{0, 20, 1000, 700}));
  }

  void fallsBackToBoundsWhenAvailableBoundsEmpty() {
    const std::vector<Screen> screens = {makeScreen("Main", QRect(0, 0, 1200, 800))};
    auto left = wm::computeLayoutBounds(LayoutAction::LeftHalf, std::nullopt, screens);
    QVERIFY(left.has_value());
    QCOMPARE(*left, (WindowBounds{0, 0, 600, 800}));
  }

  void movesProportionallyAcrossDisplaysAndWraps() {
    const std::vector<Screen> screens = {
        makeScreen("Right", QRect(1440, 0, 2560, 1440), QRect(1440, 25, 2560, 1415)),
        makeScreen("Left", QRect(0, 0, 1440, 900), QRect(0, 25, 1440, 825)),
    };

    // Window occupies left half of Left display.
    const WindowBounds onLeft{0, 25, 720, 825};
    auto movedNext = wm::computeLayoutBounds(LayoutAction::NextDisplay, onLeft, screens);
    QVERIFY(movedNext.has_value());
    QCOMPARE(*movedNext, (WindowBounds{1440, 25, 1280, 1415}));

    // Wrapping previous from Left display lands on Right display.
    auto movedPrev = wm::computeLayoutBounds(LayoutAction::PreviousDisplay, onLeft, screens);
    QVERIFY(movedPrev.has_value());
    QCOMPARE(*movedPrev, (WindowBounds{1440, 25, 1280, 1415}));

    // Moving next from Right display wraps back to Left display.
    auto wrappedBack = wm::computeLayoutBounds(LayoutAction::NextDisplay, *movedNext, screens);
    QVERIFY(wrappedBack.has_value());
    QCOMPARE(*wrappedBack, onLeft);
  }

  void singleDisplayMoveAndEmptyScreensReturnNullopt() {
    const std::vector<Screen> oneScreen = {makeScreen("Only", QRect(0, 0, 1440, 900))};
    QVERIFY(!wm::computeLayoutBounds(LayoutAction::NextDisplay, WindowBounds{0, 0, 500, 500}, oneScreen));
    QVERIFY(!wm::computeLayoutBounds(LayoutAction::PreviousDisplay, WindowBounds{0, 0, 500, 500}, oneScreen));
    QVERIFY(!wm::computeLayoutBounds(LayoutAction::Restore, WindowBounds{0, 0, 500, 500}, oneScreen));

    const std::vector<Screen> noScreens;
    QVERIFY(!wm::computeLayoutBounds(LayoutAction::LeftHalf, WindowBounds{0, 0, 500, 500}, noScreens));
  }

  void selectsScreenByLargestOverlapArea() {
    const std::vector<Screen> screens = {
        makeScreen("Left", QRect(0, 0, 1000, 800), QRect(0, 0, 1000, 800)),
        makeScreen("Right", QRect(1000, 0, 1000, 800), QRect(1000, 0, 1000, 800)),
    };

    // Window straddles both displays with 300px on Left and 700px on Right.
    const WindowBounds straddling{700, 100, 1000, 500};
    const Screen *chosen = wm::findScreenForBounds(screens, straddling);
    QVERIFY(chosen != nullptr);
    QCOMPARE(chosen->name, QString("Right"));
  }
};

QTEST_MAIN(WindowLayoutTest)
#include "window-layout.moc"
