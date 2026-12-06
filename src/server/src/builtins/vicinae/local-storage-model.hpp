#pragma once
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-section.hpp"
#include <QCoreApplication>

class LocalStorageNamespaceSection : public ListSection, public FuzzySection<QString> {
  Q_OBJECT
  QML_ELEMENT

public:
  void initialize() override;
  QString sectionName() const override { return tr("Namespaces ({count})"); }

protected:
  QString displayTitle(const QString &item) const override { return item; }
  std::optional<ImageURL> displayIcon(const QString &item) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const QString &item) const override;
};

class LocalStorageItemSection : public ListSection, public FuzzySection<QString> {
  Q_OBJECT
  QML_ELEMENT
  Q_PROPERTY(QString storageNamespace MEMBER m_ns)

public:
  void initialize() override;
  QString sectionName() const override { return tr("Items ({count})"); }

protected:
  QString displayTitle(const QString &item) const override { return item; }
  std::optional<ImageURL> displayIcon(const QString &item) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const QString &item) const override;

private:
  QString m_ns;
};
