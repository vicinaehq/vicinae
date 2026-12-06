#pragma once
#include <QtQml/qqmlregistration.h>
#include "ui/views/view-utils.hpp"
#include <QAbstractListModel>
#include <QPointer>
#include <QQmlListProperty>
#include <QQmlParserStatus>

#include <memory>
#include <vector>

#include "ui/views/list-section.hpp"
#include "ui/views/qml-view-host.hpp"
#include "ui/views/section-source.hpp"
#include "theme/theme.hpp"
#include "ui/views/view-scope.hpp"
/**
 * The model of a list made of sections. A QML view declares it with its sections as children and
 * gives it its host: the model then follows the search text of the view and shows the actions and
 * the detail of the selected item.
 */
class SectionListModel : public QAbstractListModel, public QQmlParserStatus {
  Q_OBJECT
  Q_INTERFACES(QQmlParserStatus)
  QML_NAMED_ELEMENT(SectionListModel)
  Q_CLASSINFO("DefaultProperty", "sections")
  Q_PROPERTY(QmlViewHost *host READ host WRITE setHost NOTIFY hostChanged)
  Q_PROPERTY(QQmlListProperty<ListSection> sections READ sections CONSTANT)
  Q_PROPERTY(bool selectFirstOnReset READ selectFirstOnReset NOTIFY selectFirstOnResetChanged)
  Q_PROPERTY(bool awaitingData READ awaitingData NOTIFY awaitingDataChanged)
  Q_PROPERTY(int selectedIndex READ selectedIndex NOTIFY selectedIndexChanged)
  Q_PROPERTY(bool hasDetail READ hasDetail NOTIFY detailChanged)
  Q_PROPERTY(QString detailMarkdown READ detailMarkdown NOTIFY detailChanged)
  Q_PROPERTY(QString detailText READ detailText NOTIFY detailChanged)
  Q_PROPERTY(QUrl detailBaseUrl READ detailBaseUrl NOTIFY detailChanged)
  Q_PROPERTY(QVariantList detailMetadata READ detailMetadata NOTIFY detailChanged)

signals:
  void hostChanged();
  void detailChanged();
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
  };

  explicit SectionListModel(QObject *parent = nullptr);

  void classBegin() override { m_declared = true; }
  void componentComplete() override;

  QmlViewHost *host() const { return m_host; }
  QString searchText() const { return m_host ? m_host->searchText() : QString(); }
  void setHost(QmlViewHost *host);
  QQmlListProperty<ListSection> sections();

  bool hasDetail() const { return m_detail.has_value(); }
  QString detailMarkdown() const { return m_detail ? m_detail->markdown : QString(); }
  QString detailText() const { return m_detail ? m_detail->text : QString(); }
  QUrl detailBaseUrl() const { return m_detail ? m_detail->baseUrl : QUrl(); }
  QVariantList detailMetadata() const { return m_detail ? m_detail->metadata : QVariantList(); }

  void setScope(const ViewScope &scope) { m_scope = scope; }
  void addSource(SectionSource *source);
  void clearSources();

  void rebuild();
  virtual void setFilter(const QString &text);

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

  void refreshActionPanel();
  virtual void beforePop();

  virtual QUrl qmlComponentUrl() const { return qml::componentUrl(u"CommandListView"); }

protected:
  /// Called once the model belongs to a view, before its sections are initialized.
  virtual void onAttached() {}
  /// Key presses of the view go through here first. The default activates items by Ctrl+digit.
  virtual bool handleKey(QKeyEvent *event);
  virtual void onSelectionCleared();
  /// The actions to offer while nothing is selected. The default asks the sections.
  virtual std::unique_ptr<ActionPanelState> emptyActionPanel();

  const ViewScope &scope() const { return m_scope; }
  bool dataItemAt(int row, int &sourceIdx, int &itemIdx) const;
  const std::vector<SectionSource *> &sources() const { return m_sources; }

private:
  void attach();
  void refreshDetail();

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
  QPointer<QmlViewHost> m_host;
  bool m_declared = false;
  bool m_complete = false;
  bool m_attached = false;
  std::optional<ListItemDetail> m_detail;
  std::vector<ListSection *> m_declaredSections;
  std::vector<SectionSource *> m_sources;
  std::vector<FlatItem> m_flat;
  QHash<int, QVariant> m_customRoleDefaults;
  int m_selectedIndex = -1;
  QString m_lastSelectedItemId;
  bool m_selectFirstOnReset = true;
  bool m_awaitingData = true;
};
