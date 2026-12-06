#pragma once
#include <QObject>
#include <concepts>
#include <utility>
#include "ui/image/image-url.hpp"
#include "ui/views/qml-view-host.hpp"
#include <QVariantList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

/**
 * What StoreDetailView shows of an extension of a store. It also sets the actions of its view.
 */
class StoreDetail : public QObject {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")
  Q_PROPERTY(QString navigationTitle READ navigationTitle NOTIFY extensionChanged)
  Q_PROPERTY(ImageUrl navigationIcon READ navigationIcon NOTIFY extensionChanged)
  Q_PROPERTY(QString title READ title NOTIFY extensionChanged)
  Q_PROPERTY(QString description READ description NOTIFY extensionChanged)
  Q_PROPERTY(QString iconSource READ iconSource NOTIFY extensionChanged)
  Q_PROPERTY(QString authorName READ authorName NOTIFY extensionChanged)
  Q_PROPERTY(QString authorAvatar READ authorAvatar NOTIFY extensionChanged)
  Q_PROPERTY(QString downloadCount READ downloadCount NOTIFY extensionChanged)
  Q_PROPERTY(QStringList platforms READ platforms NOTIFY extensionChanged)
  Q_PROPERTY(bool isInstalled READ isInstalled NOTIFY extensionChanged)
  Q_PROPERTY(bool hasScreenshots READ hasScreenshots NOTIFY extensionChanged)
  Q_PROPERTY(QStringList screenshots READ screenshots NOTIFY extensionChanged)
  Q_PROPERTY(QVariantList commands READ commands NOTIFY extensionChanged)
  Q_PROPERTY(QString readmeUrl READ readmeUrl NOTIFY extensionChanged)
  Q_PROPERTY(QString sourceUrl READ sourceUrl NOTIFY extensionChanged)
  Q_PROPERTY(QString lastUpdate READ lastUpdate NOTIFY extensionChanged)
  Q_PROPERTY(QVariantList contributors READ contributors NOTIFY extensionChanged)
  Q_PROPERTY(QStringList categories READ categories NOTIFY extensionChanged)
  Q_PROPERTY(QVariantMap alert READ alert NOTIFY extensionChanged)
  Q_PROPERTY(bool isReady READ isReady NOTIFY extensionChanged)

public:
  Q_INVOKABLE virtual void openUrl(const QString &url) = 0;

signals:
  void extensionChanged();

public:
  /// The view of an extension, ready to be pushed. The arguments are those of the detail after its view.
  template <std::derived_from<StoreDetail> T, typename... Args>
  static QmlViewHost *createView(Args &&...args) {
    auto *view = new QmlViewHost(u"StoreDetailView");
    view->setViewProperty(QStringLiteral("detail"),
                          QVariant::fromValue<StoreDetail *>(new T(view, std::forward<Args>(args)...)));
    return view;
  }

  const QString &navigationTitle() const { return m_navigationTitle; }
  ImageUrl navigationIcon() const { return ImageUrl(m_navigationIcon); }

  virtual QString title() const = 0;
  virtual QString description() const = 0;
  virtual QString iconSource() const = 0;
  virtual QString authorName() const = 0;
  virtual QString authorAvatar() const = 0;
  virtual QString downloadCount() const = 0;
  virtual QStringList platforms() const = 0;
  virtual bool isReady() const = 0;
  virtual bool isInstalled() const = 0;
  virtual bool hasScreenshots() const = 0;
  virtual QStringList screenshots() const = 0;
  virtual QVariantList commands() const = 0;
  virtual QString readmeUrl() const = 0;
  virtual QString sourceUrl() const = 0;
  virtual QString lastUpdate() const = 0;
  virtual QVariantList contributors() const = 0;
  virtual QStringList categories() const = 0;
  virtual QVariantMap alert() const { return {}; }

protected:
  explicit StoreDetail(QmlViewHost *view) : QObject(view), m_view(view) {
    connect(view, &QmlViewHost::loaded, this, &StoreDetail::load);
  }

  /// Called once the view is shown.
  virtual void load() = 0;

  QmlViewHost *view() const { return m_view; }
  void setNavigationTitle(const QString &title) { m_navigationTitle = title; }
  void setNavigationIcon(const ImageURL &icon) { m_navigationIcon = icon; }

private:
  QmlViewHost *m_view;
  QString m_navigationTitle;
  ImageURL m_navigationIcon;
};
