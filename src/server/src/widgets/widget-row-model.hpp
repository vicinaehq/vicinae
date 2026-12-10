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

signals:
  void rowChanged();
  void shownChanged();
  void selectionChanged();

public:
  enum Role {
    CardIdRole = Qt::UserRole + 1,
    UnitsRole,
    CardStateRole,
    ContentRole,
    PageItemsRole,
    PageRole,
    PageCountRole,
    PerPageRole,
    SelectedRole,
    WidgetTitleRole,
    IconRole,
    OffsetRole,
  };

  static constexpr int ROW_UNITS = 12;

  explicit WidgetRowModel(WidgetController &controller, QObject *parent = nullptr);

  int rowCount(const QModelIndex &parent = {}) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  bool shown() const { return m_shown; }
  void setShown(bool shown);
  int selectedIndex() const;

  Q_INVOKABLE void select(int index);
  Q_INVOKABLE void activateItem(int index, int position);
  Q_INVOKABLE void activate(int index);
  Q_INVOKABLE void togglePlayback(int index);
  Q_INVOKABLE void setPage(int index, int page);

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
  bool m_shown = false;
};
