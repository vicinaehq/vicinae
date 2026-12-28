#pragma once
#include <QtQml/qqmlregistration.h>
#include "ui/views/view-utils.hpp"
#include <QAbstractListModel>

#include <memory>
#include <vector>

#include "ui/views/section-source.hpp"
#include "theme/theme.hpp"
#include "ui/views/view-scope.hpp"
class SectionListModel : public QAbstractListModel {
  Q_OBJECT
  QML_NAMED_ELEMENT(SectionListModel)
  QML_UNCREATABLE("")
  Q_PROPERTY(bool selectFirstOnReset READ selectFirstOnReset NOTIFY selectFirstOnResetChanged)
  Q_PROPERTY(bool awaitingData READ awaitingData NOTIFY awaitingDataChanged)
  Q_PROPERTY(int selectedIndex READ selectedIndex NOTIFY selectedIndexChanged)

signals:
  void selectFirstOnResetChanged();
  void awaitingDataChanged();
  void selectedIndexChanged();
  void itemSelected(SectionSource *source, int itemIdx);
  void selectionCleared();

public:
  enum Role {
    IsSection = Qt::UserRole + 1,
    IsSelectable,
    SectionName,
    Title,
    Subtitle,
    IconSource,
    Accessory,
    IsDraggable,
    ShortcutTokens,
    QuickAccessIndex,
    IsActive,
  };

  explicit SectionListModel(QObject *parent = nullptr);

  void setScope(const ViewScope &scope) { m_scope = scope; }
  void addSource(SectionSource *source);
  void clearSources();

  void rebuild();
  void setFilter(const QString &text);

  int rowCount(const QModelIndex &parent = {}) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  bool selectFirstOnReset() const { return m_selectFirstOnReset; }
  void setSelectFirstOnReset(bool value);
  bool awaitingData() const { return m_awaitingData; }
  int selectedIndex() const { return m_selectedIndex; }

  Q_INVOKABLE virtual void setSelectedIndex(int index);
  Q_INVOKABLE void startDrag(int index, QObject *source);
  Q_INVOKABLE void activateSelected();
  Q_INVOKABLE int nextSelectableIndex(int from, int direction) const;
  Q_INVOKABLE int nextSectionIndex(int from, int direction) const;
  Q_INVOKABLE int scrollTargetIndex(int index, int direction) const;
  bool activateQuickAccess(int shortcutIndex);
  bool selectItemById(const QString &id);

  void refreshActionPanel();
  void beforePop();

  virtual QUrl qmlComponentUrl() const { return qml::componentUrl(u"CommandListView"); }

protected:
  virtual void onSelectionCleared();

  const ViewScope &scope() const { return m_scope; }
  const QString &filterText() const { return m_filterText; }
  bool dataItemAt(int row, int &sourceIdx, int &itemIdx) const;
  const std::vector<SectionSource *> &sources() const { return m_sources; }

private:
  struct FlatItem {
    enum Kind { SectionHeader, DataItem } kind;
    int sourceIdx;
    int itemIdx;
  };

  void rebuildFlatList();
  void rebuildCustomRoleDefaults();
  int quickAccessRow(int shortcutIndex) const;
  int quickAccessIndexForRow(int row) const;
  int indexOfItemId(const QString &id) const;

  static constexpr int QUICK_ACCESS_COUNT = 10;

  ViewScope m_scope;
  std::vector<SectionSource *> m_sources;
  std::vector<FlatItem> m_flat;
  QHash<int, QVariant> m_customRoleDefaults;
  QString m_filterText;
  int m_selectedIndex = -1;
  QString m_lastSelectedItemId;
  bool m_selectFirstOnReset = true;
  bool m_awaitingData = true;
};
