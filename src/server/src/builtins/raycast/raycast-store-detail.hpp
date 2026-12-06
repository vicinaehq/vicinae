#pragma once
#include "ui/views/store-detail.hpp"
#include "services/raycast/raycast-store.hpp"
#include <QVariantList>
#include <QVariantMap>

class RaycastStoreDetail : public StoreDetail {
  Q_OBJECT

public:
  RaycastStoreDetail(QmlViewHost *view, const Raycast::Extension &extension);
  RaycastStoreDetail(QmlViewHost *view, const QString &authorHandle, const QString &extensionName);

  QString title() const override;
  QString description() const override;
  QString iconSource() const override;
  QString authorName() const override;
  QString authorAvatar() const override;
  QString downloadCount() const override;
  QStringList platforms() const override;
  bool isReady() const override;
  bool isInstalled() const override;
  bool hasScreenshots() const override;
  QStringList screenshots() const override;
  QVariantList commands() const override;
  QString readmeUrl() const override;
  QString sourceUrl() const override;
  QString lastUpdate() const override;
  QVariantList contributors() const override;
  QStringList categories() const override;
  QVariantMap alert() const override;

  void openUrl(const QString &url) override;

private:
  void load() override;
  void createActions();
  void hydrate(const Raycast::Extension &extension);
  void buildAlert();

  Raycast::Extension m_ext;
  QString m_authorHandle;
  QString m_extensionName;
  bool m_isReady = false;
  bool m_isInstalled = false;
  QVariantMap m_alert;
};
