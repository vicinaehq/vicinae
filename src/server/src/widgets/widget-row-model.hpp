#pragma once
#include <QAbstractListModel>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>
#include <unordered_map>

class WidgetController;

/**
 * The cards of the widget row, for QML: what each card shows, its width in units and the items of its current
 * page.
 */
class WidgetRowModel : public QAbstractListModel {
  Q_OBJECT
  QML_NAMED_ELEMENT(WidgetRowModel)
  QML_UNCREATABLE("provided by the launcher and the settings")
  Q_PROPERTY(int count READ rowCount NOTIFY rowChanged)
  Q_PROPERTY(bool shown READ shown NOTIFY shownChanged)
  Q_PROPERTY(int selectedIndex READ selectedIndex NOTIFY selectionChanged)
  Q_PROPERTY(QVariantList sizes READ sizes NOTIFY rowChanged)
  Q_PROPERTY(bool dragging READ dragging WRITE setDragging NOTIFY draggingChanged)

signals:
  void rowChanged();
  void shownChanged();
  void selectionChanged();
  void draggingChanged();
  // the row goes back to how it was before the drag: Escape, the launcher hiding, or the row changing
  // underneath
  void dragCancelled();

public:
  enum Role {
    UnitsRole = Qt::UserRole + 1,
    CardStateRole,
    ContentRole,
    PageItemsRole,
    PageRole,
    PageCountRole,
    PerPageRole,
    SelectedRole,
    WidgetTitleRole,
    IconRole,
  };

  // `listsHidden`: the cards stay listed when the user hides the widgets, as the settings show them
  explicit WidgetRowModel(WidgetController &controller, QObject *parent = nullptr, bool listsHidden = false);

  int rowCount(const QModelIndex &parent = {}) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  bool shown() const { return m_shown; }
  void setShown(bool shown);
  int selectedIndex() const;
  QVariantList sizes() const;
  bool dragging() const { return m_dragging; }
  void setDragging(bool dragging);
  Q_INVOKABLE void cancelDrag();

  Q_INVOKABLE void select(int index);
  Q_INVOKABLE void clearSelection();
  Q_INVOKABLE void activateItem(int index, int position);
  Q_INVOKABLE void activate(int index);
  Q_INVOKABLE void togglePlayback(int index);
  Q_INVOKABLE void setPage(int index, int page);
  Q_INVOKABLE void moveTo(int from, int to);
  // a widget dropped at `position`, before the card there or after the last
  Q_INVOKABLE void insert(const QString &widgetId, int position);
  Q_INVOKABLE void remove(int index);
  // the ⌥⌘ numbers of each card: `card` for a card without items, `items` along its current page; 0 is none
  Q_INVOKABLE QVariantList numbers();
  // the sizes of the row with the card at the valid size closest to `units`
  Q_INVOKABLE QVariantList nearestSizes(int index, double units) const;
  Q_INVOKABLE void setSize(int index, int size);

private:
  const QVariantMap &content(int card) const;
  // the controller's index of the card at a row of this model
  int cardIndex(int row) const;
  // follows the controller's row with removes, moves and inserts, so that cards keep their delegates
  void sync();

  WidgetController &m_controller;
  std::vector<std::string> m_ids;
  // presenting a card computes its charts: done once per render
  mutable std::unordered_map<std::string, QVariantMap> m_content;
  bool m_listsHidden = false;
  bool m_shown = false;
  bool m_dragging = false;
};
