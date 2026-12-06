#pragma once
#include <QObject>
#include <QPointer>
#include <QQmlComponent>
#include <QVariantList>
#include <QQmlListProperty>
#include <QtQml/qqmlregistration.h>
#include <cstdint>
#include <memory>
#include <vector>
#include "ui/action-panel/action-panel-state.hpp"
#include "ui/image/image-url.hpp"

class QmlActionPanelItem : public QObject {
  Q_OBJECT
  QML_ANONYMOUS

signals:
  void changed();

public:
  using QObject::QObject;
};

template <typename Owner, typename T> class QmlActionList {
public:
  static QQmlListProperty<T> make(Owner *owner, std::vector<T *> *items) {
    return {owner, items, &append, &count, &at, &clear};
  }

private:
  static std::vector<T *> &items(QQmlListProperty<T> *list) {
    return *static_cast<std::vector<T *> *>(list->data);
  }

  static void notify(QQmlListProperty<T> *list) {
    if (auto *owner = qobject_cast<Owner *>(list->object)) emit owner->changed();
  }

  static void append(QQmlListProperty<T> *list, T *item) {
    if (!item) return;
    items(list).emplace_back(item);
    if (auto *owner = qobject_cast<Owner *>(list->object)) {
      QObject::connect(item, &QmlActionPanelItem::changed, owner, &Owner::changed);
    }
    notify(list);
  }

  static qsizetype count(QQmlListProperty<T> *list) { return static_cast<qsizetype>(items(list).size()); }
  static T *at(QQmlListProperty<T> *list, qsizetype index) { return items(list).at(index); }

  static void clear(QQmlListProperty<T> *list) {
    for (auto *item : items(list)) {
      QObject::disconnect(item, nullptr, list->object, nullptr);
    }
    items(list).clear();
    notify(list);
  }
};

class QmlAction : public QmlActionPanelItem {
  Q_OBJECT
  QML_NAMED_ELEMENT(ViewAction)
  Q_PROPERTY(QString title MEMBER m_title NOTIFY changed)
  Q_PROPERTY(ImageUrl icon MEMBER m_icon NOTIFY changed)
  Q_PROPERTY(bool danger MEMBER m_danger NOTIFY changed)
  Q_PROPERTY(bool primary MEMBER m_primary NOTIFY changed)
  /// A disabled action is left out of the panel.
  Q_PROPERTY(bool enabled MEMBER m_enabled NOTIFY changed)
  /// The id of a keybind ("action.remove"), or a key sequence ("ctrl+i").
  Q_PROPERTY(QString shortcut MEMBER m_shortcut NOTIFY changed)

signals:
  void triggered();

public:
  using QmlActionPanelItem::QmlActionPanelItem;

  std::shared_ptr<AbstractAction> build();
  void trigger() { emit triggered(); }
  bool enabled() const { return m_enabled; }

private:
  QString m_title;
  QString m_shortcut;
  ImageUrl m_icon;
  bool m_danger = false;
  bool m_primary = false;
  bool m_enabled = true;
};

class QmlActionSection : public QmlActionPanelItem {
  Q_OBJECT
  QML_NAMED_ELEMENT(ActionSection)
  Q_CLASSINFO("DefaultProperty", "actions")
  Q_PROPERTY(QString title MEMBER m_title NOTIFY changed)
  Q_PROPERTY(QQmlListProperty<QmlAction> actions READ actions CONSTANT)
  /// With a delegate, one more action per entry, which the delegate receives as `modelData`.
  Q_PROPERTY(QVariantList model READ model WRITE setModel NOTIFY changed)
  Q_PROPERTY(QQmlComponent *delegate READ delegate WRITE setDelegate NOTIFY changed)

public:
  using QmlActionPanelItem::QmlActionPanelItem;

  const QVariantList &model() const { return m_model; }
  QQmlComponent *delegate() const { return m_delegate; }
  void setModel(const QVariantList &model);
  void setDelegate(QQmlComponent *delegate);
  const std::vector<QmlAction *> &generated() const { return m_generated; }

  QQmlListProperty<QmlAction> actions() {
    return QmlActionList<QmlActionSection, QmlAction>::make(this, &m_actions);
  }
  const QString &title() const { return m_title; }
  const std::vector<QmlAction *> &items() const { return m_actions; }

private:
  void generate();

  QString m_title;
  std::vector<QmlAction *> m_actions;
  QVariantList m_model;
  QPointer<QQmlComponent> m_delegate;
  std::vector<QmlAction *> m_generated;
};

/**
 * An action panel declared in QML. Its children are actions, or sections of actions.
 * It is turned into a regular ActionPanelState, so the panel UI and shortcut handling are shared with
 * panels built in C++.
 */
class QmlActionPanel : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(ActionPanel)
  Q_CLASSINFO("DefaultProperty", "items")
  Q_PROPERTY(Preset preset MEMBER m_preset NOTIFY changed)
  Q_PROPERTY(QQmlListProperty<QmlActionPanelItem> items READ items CONSTANT)

signals:
  void changed();

public:
  // quint8 and not std::uint8_t: the QML type registrar does not know the latter, and qmlcachegen
  // crashes on a QML file that assigns such an enum
  enum Preset : quint8 { None, List, Form };
  Q_ENUM(Preset)

  using QObject::QObject;

  QQmlListProperty<QmlActionPanelItem> items() {
    return QmlActionList<QmlActionPanel, QmlActionPanelItem>::make(this, &m_items);
  }

  std::unique_ptr<ActionPanelState> build() const;

private:
  Preset m_preset = None;
  std::vector<QmlActionPanelItem *> m_items;
};
