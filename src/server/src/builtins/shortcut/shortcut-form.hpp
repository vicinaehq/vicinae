#pragma once
#include <QtQml/qqmlregistration.h>
#include "ui/views/app-selector-model.hpp"
#include <QObject>
#include <QQmlParserStatus>
#include "ui/quick/completion-model.hpp"
#include <QUrl>
#include <QVariantList>
#include <QVariantMap>
#include <memory>

class ShortcutService;
class Shortcut;

class ShortcutForm : public QObject, public QQmlParserStatus {
  Q_OBJECT
  QML_ELEMENT
  Q_INTERFACES(QQmlParserStatus)
  /// The shortcut to edit, or to start from with `duplicate`. Empty to create one.
  Q_PROPERTY(QString shortcutId MEMBER m_shortcutId)
  Q_PROPERTY(bool duplicate MEMBER m_duplicate)
  /// The app and icon a new shortcut starts with.
  Q_PROPERTY(QString app MEMBER m_prefilledApp)
  Q_PROPERTY(QString icon MEMBER m_prefilledIcon)
  Q_PROPERTY(QString title READ title NOTIFY formChanged)
  Q_PROPERTY(QString name READ name WRITE setName NOTIFY formChanged)
  Q_PROPERTY(QString link READ link WRITE setLink NOTIFY formChanged)
  Q_PROPERTY(QVariantMap selectedApp READ selectedApp NOTIFY formChanged)
  Q_PROPERTY(QVariantMap selectedIcon READ selectedIcon NOTIFY formChanged)

  Q_PROPERTY(QString linkError READ linkError NOTIFY errorsChanged)
  Q_PROPERTY(QString appError READ appError NOTIFY errorsChanged)
  Q_PROPERTY(QString iconError READ iconError NOTIFY errorsChanged)

  Q_PROPERTY(AppSelectorModel *appSelectorModel READ appSelectorModel CONSTANT)
  Q_PROPERTY(CompletionModel *iconModel READ iconModel CONSTANT)
  Q_PROPERTY(QVariantList linkCompletions READ linkCompletions CONSTANT)

public:
  /// Tells whether the form was valid and could be saved.
  Q_INVOKABLE bool submit();
  Q_INVOKABLE void handleLinkBlurred();
  Q_INVOKABLE void selectApp(const QVariantMap &item);
  Q_INVOKABLE void selectIcon(const QVariantMap &item);

signals:
  void formChanged();
  void errorsChanged();

public:
  explicit ShortcutForm(QObject *parent = nullptr);

  QString title() const;

  void classBegin() override {}
  void componentComplete() override;

  QString name() const { return m_name; }
  QString link() const { return m_link; }
  QVariantMap selectedApp() const { return m_selectedApp; }
  QVariantMap selectedIcon() const { return m_selectedIcon; }

  QString linkError() const { return m_linkError; }
  QString appError() const { return m_appError; }
  QString iconError() const { return m_iconError; }

  AppSelectorModel *appSelectorModel() const { return m_appSelectorModel; }
  CompletionModel *iconModel() { return &m_iconModel; }
  QVariantList linkCompletions() const { return m_linkCompletions; }

  void setName(const QString &v) {
    if (m_name != v) {
      m_name = v;
      emit formChanged();
    }
  }
  void setLink(const QString &v) {
    if (m_link != v) {
      m_link = v;
      emit formChanged();
    }
  }

private:
  void buildIconItems();
  void buildLinkCompletions();
  void updateDefaultIconInItems();

  bool editing() const { return m_initialShortcut && !m_duplicate; }

  QString m_shortcutId;
  bool m_duplicate = false;
  std::shared_ptr<Shortcut> m_initialShortcut;
  ShortcutService *m_service = nullptr;
  AppSelectorModel *m_appSelectorModel = nullptr;

  QString m_name;
  QString m_link;
  QString m_lastDetectedLink;
  QVariantMap m_selectedApp;
  QVariantMap m_selectedIcon;

  QString m_linkError;
  QString m_appError;
  QString m_iconError;

  CompletionModel m_iconModel{this};
  QVariantList m_linkCompletions;
  QVariantMap m_defaultIconEntry;
  QString m_resolvedDefaultIcon;

  QString m_prefilledApp;
  QString m_prefilledIcon;
};
