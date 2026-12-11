#pragma once
#include <filesystem>
#include <QObject>
#include <QPointer>
#include <QTimer>
#include <QVariantMap>
#include <chrono>
#include <deque>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>
#include "common/entrypoint.hpp"
#include "extension/model/widget-model.hpp"
#include "widgets/widget-layout.hpp"

struct ApplicationContext;
class ActionPanelState;
class ExtensionWidgetCommand;
class WidgetSession;

/**
 * The widgets of the root search: which ones are in the row and how wide, and the cards they show.
 *
 * A card's widget runs while the card is on screen and stops a few seconds after it is hidden. Widgets with
 * an interval are refreshed in the background while the row is hidden. The last complete render of every card
 * is saved, so that it shows at once, also after a restart.
 */
class WidgetController : public QObject {
  Q_OBJECT

signals:
  // which cards are in the row, their order or their sizes changed, or the row was hidden or shown
  void rowChanged();
  void cardChanged(int index);
  void catalogChanged();
  void selectionChanged();
  // the preferences of an extension (no entrypoint) or of one of its widgets were saved
  void preferencesSaved(const EntrypointId &id);

public:
  enum class CardState : std::uint8_t { Loading, Ready, Failed, Setup };
  static QString stateName(CardState state);

  static constexpr std::chrono::seconds STOP_GRACE{5};

  struct Card {
    std::string id;
    int size = 12;
    std::shared_ptr<ExtensionWidgetCommand> widget;
    CardState state = CardState::Loading;
    // what the card shows: the last complete render, or what came before the first one
    std::optional<WidgetModel> shown;
    // the latest render, whose handlers the actions run
    std::optional<WidgetModel> live;
    // a render saved by a previous run, shown until the widget renders again
    QVariantMap saved;
    QString error;
    int page = 0;
    QPointer<WidgetSession> session;
    QPointer<QTimer> stopTimer;
    QPointer<QTimer> refreshTimer;
    int failedRefreshes = 0;
    std::chrono::system_clock::time_point completedAt;
    // when the widget's bundle was built, to tell a rebuilt extension from a reloaded registry
    std::filesystem::file_time_type builtAt;
    // a complete render not saved yet: it is saved when the run stops
    bool unsaved = false;
  };

  // when a widget's bundle was built: a reloaded registry hands out new commands for the same build
  static std::filesystem::file_time_type builtAt(const ExtensionWidgetCommand &widget);
  // whether saving the preferences of `saved` changes what the widget runs with
  static bool usesPreferences(const ExtensionWidgetCommand &widget, const EntrypointId &saved);

  explicit WidgetController(ApplicationContext &ctx);
  ~WidgetController() override;

  // every widget of every installed extension
  std::vector<std::shared_ptr<ExtensionWidgetCommand>> catalog() const;
  std::shared_ptr<ExtensionWidgetCommand> findWidget(const std::string &id) const;

  const std::vector<std::unique_ptr<Card>> &cards() const { return m_cards; }
  bool isVisible() const;
  void setVisible(bool visible);
  bool isFull() const;
  bool contains(const std::string &id) const;

  // `position` is where it goes among the cards shown, the end when past them
  bool add(const std::string &id, int position = -1);
  bool remove(const std::string &id);
  bool move(int index, int offset);
  bool canMove(int index, int offset) const;
  bool resize(int index, bool larger);
  // dragging with the mouse: a card goes straight to a position, or takes a size
  bool moveTo(int from, int to);
  std::optional<std::vector<int>> sizesWith(int index, int size) const;
  bool setSize(int index, int size);
  bool canResize(int index, bool larger) const;

  // whether the row is on screen: widgets run while it is
  void setShown(bool shown);
  bool isShown() const { return m_shown; }

  int itemsPerPage(int index) const;
  int pageCount(int index) const;
  void setPage(int index, int page);
  // items of the card's current page
  std::vector<const WidgetItemModel *> visibleItems(int index) const;

  // selection of a card with the keyboard
  int selectedIndex() const { return m_selected; }
  void select(int index);
  void selectLastOrFirst();
  void clearSelection();

  std::unique_ptr<ActionPanelState> actionPanel(int index);
  // runs the first action of the item at `position` (0-based) on the card's current page
  bool activateItem(int index, int position);
  // runs what Enter would: the primary action of the card
  void activatePrimary(int index);

  // what ⌥⌘1 to ⌥⌘0 run, as in Raycast: the items with actions on each card's current page, cards left to
  // right, and for a card without items its primary action. `position` is -1 for the primary action.
  struct RowNumber {
    int card;
    int position;
  };
  static constexpr std::size_t ROW_NUMBERS = 10;
  std::vector<RowNumber> rowNumbers();
  // `number` is 1 to 10; past the last one nothing runs
  bool activateRowNumber(int number);
  void togglePlayback(int index);
  void showError(int index);

  // a run of a widget for a card that isn't in the row, such as a preview in the settings, to start
  WidgetSession *preview(const std::string &id, QObject *owner);
  bool missingRequiredPreference(const ExtensionWidgetCommand &widget) const;

private:
  void syncRow();
  // the row as configured, with the widgets that aren't installed at the moment
  widget_layout::Row configuredRow() const;
  void saveRow(widget_layout::Row row);
  std::vector<int> sizes() const;
  void saveSizes(std::span<const int> sizes);
  // whether the widgets of the catalog changed
  bool rebuildCatalog();
  void removeExtension(const QString &extensionId);
  void destroy(Card &card);
  Card *findCard(const std::string &id);
  int indexOf(const Card *card) const;
  void start(Card &card, bool visible);
  void stop(Card &card);
  void restart(Card &card);
  void scheduleRefresh(Card &card);
  void handleRender(Card &card, const WidgetModel &model);
  void handleFailure(Card &card, const QString &error);
  void notify(Card &card);
  void persist(const Card &card);
  void restore(Card &card) const;
  QTimer *makeTimer(const std::string &id, const std::function<void(Card &)> &fn);

  struct PendingAction {
    std::string cardId;
    std::optional<QString> itemId;
    QString path;
  };
  void runAction(const PendingAction &action);
  void runPendingActions(Card &card);
  void addWidgetActions(ActionPanelState &panel, Card &card, const ActionPannelModel &model,
                        const std::optional<QString> &itemId);

  ApplicationContext &m_ctx;
  std::vector<std::unique_ptr<Card>> m_cards;
  std::vector<std::shared_ptr<ExtensionWidgetCommand>> m_catalog;
  // what the catalog was built from: a reloaded registry with the same widgets changes nothing
  std::vector<std::pair<std::string, std::filesystem::file_time_type>> m_catalogBuilds;
  std::deque<PendingAction> m_pending;
  bool m_shown = false;
  bool m_started = false;
  int m_selected = -1;
  std::string m_lastSelected;
};
