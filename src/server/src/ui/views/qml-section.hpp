#pragma once
#include <QJSValue>
#include <QPointer>
#include <QQmlComponent>
#include <QtQml/qqmlregistration.h>
#include <optional>
#include <vector>
#include "fuzzy/fuzzy-searchable.hpp"
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-section.hpp"

class QmlActionPanel;

/// A row of a section declared in QML. It is described once, when the items are set.
struct QmlSectionRow {
  QJSValue item;
  QString id;
  QString title;
  QString subtitle;
  std::optional<ImageURL> icon;
  AccessoryList accessories;
  std::vector<fuzzy::OwnedWeightedField> keywords;
};

template <> struct fuzzy::FuzzySearchable<QmlSectionRow> {
  static fuzzy::Match score(const QmlSectionRow &row, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted(row.keywords, query);
  }
};

/**
 * A list section written entirely in QML, for data sets small enough to be listed at once:
 *
 *   Section {
 *       name: qsTr("Players ({count})")
 *       items: Media.players
 *       row: player => ({ title: player.title, subtitle: player.artist, icon: player.icon })
 *       actions: ActionPanel { required property var item; ... }
 *   }
 *
 * `row` describes an item: id, title, subtitle, icon, accessories and the keywords it is searched by
 * (title and subtitle by default). Without it the items are taken as their own description.
 * The rows are filtered and ranked by the same fuzzy matcher as every other section.
 */
class QmlSection : public ListSection, public FuzzySection<QmlSectionRow> {
  Q_OBJECT
  QML_NAMED_ELEMENT(Section)
  Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
  Q_PROPERTY(QJSValue items READ items WRITE setSourceItems NOTIFY itemsChanged)
  Q_PROPERTY(QJSValue row READ row WRITE setRow NOTIFY rowChanged)
  Q_PROPERTY(QJSValue detail READ detail WRITE setDetail NOTIFY detailChanged)
  Q_PROPERTY(QQmlComponent *actions MEMBER m_actions NOTIFY actionsChanged)

signals:
  void nameChanged();
  void itemsChanged();
  void rowChanged();
  void detailChanged();
  void actionsChanged();

public:
  void initialize() override;
  QString sectionName() const override { return m_name; }

  const QString &name() const { return m_name; }
  QJSValue items() const { return m_sourceItems; }
  QJSValue row() const { return m_row; }
  QJSValue detail() const { return m_detail; }

  void setName(const QString &name);
  void setSourceItems(const QJSValue &items);
  void setRow(const QJSValue &row);
  void setDetail(const QJSValue &detail);

protected:
  QString displayId(const QmlSectionRow &row) const override { return row.id; }
  QString displayTitle(const QmlSectionRow &row) const override { return row.title; }
  QString displaySubtitle(const QmlSectionRow &row) const override { return row.subtitle; }
  std::optional<ImageURL> displayIcon(const QmlSectionRow &row) const override { return row.icon; }
  AccessoryList displayAccessories(const QmlSectionRow &row) const override { return row.accessories; }
  std::optional<ListItemDetail> displayDetail(const QmlSectionRow &row) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const QmlSectionRow &row) const override;

private:
  void reload();
  QmlSectionRow describe(const QJSValue &item) const;

  QString m_name;
  QJSValue m_sourceItems;
  QJSValue m_row;
  QJSValue m_detail;
  QQmlComponent *m_actions = nullptr;
  // one panel serves every item: it is pointed at the selected one
  mutable QPointer<QmlActionPanel> m_panel;
};
