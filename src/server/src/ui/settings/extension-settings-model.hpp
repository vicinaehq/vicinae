#pragma once
#include <QtQml/qqmlregistration.h>
#include "common/entrypoint.hpp"
#include "ui/settings/preference-form-model.hpp"
#include "ui/settings/provider-command-model.hpp"
#include <QAbstractListModel>
#include <QVariantList>
#include <set>

class RootProvider;

class RootItemManager;
namespace AI {
class ToolRegistry;
}

class ExtensionSettingsModel : public QAbstractListModel {
  Q_OBJECT
  QML_ANONYMOUS

  Q_PROPERTY(QString selectedTitle READ selectedTitle NOTIFY selectedChanged)
  Q_PROPERTY(QString selectedIconSource READ selectedIconSource NOTIFY selectedChanged)
  Q_PROPERTY(QString selectedDescription READ selectedDescription NOTIFY selectedChanged)
  Q_PROPERTY(bool hasSelection READ hasSelection NOTIFY selectedChanged)
  Q_PROPERTY(bool hasPreferences READ hasPreferences NOTIFY selectedChanged)
  Q_PROPERTY(bool selectedIsProvider READ selectedIsProvider NOTIFY selectedChanged)
  Q_PROPERTY(bool selectedEnabled READ selectedEnabled NOTIFY selectedChanged)
  Q_PROPERTY(QString selectedAlias READ selectedAlias NOTIFY selectedChanged)
  Q_PROPERTY(PreferenceFormModel *preferenceModel READ preferenceModel CONSTANT)
  Q_PROPERTY(PreferenceFormModel *commandPreferenceModel READ commandPreferenceModel CONSTANT)
  Q_PROPERTY(PreferenceFormModel *toolPreferenceModel READ toolPreferenceModel CONSTANT)
  Q_PROPERTY(int selectedRow READ selectedRow NOTIFY selectedChanged)
  Q_PROPERTY(QString selectedProviderId READ selectedProviderId NOTIFY selectedChanged)
  Q_PROPERTY(QString selectedProvenance READ selectedProvenance NOTIFY selectedChanged)
  Q_PROPERTY(bool selectedIndexInRootSearch READ selectedIndexInRootSearch NOTIFY selectedChanged)
  Q_PROPERTY(bool selectedSupportsRootIndex READ selectedSupportsRootIndex NOTIFY selectedChanged)
  Q_PROPERTY(ProviderCommandModel *commandModel READ commandModel CONSTANT)
  Q_PROPERTY(QVariantList settingsPages READ settingsPages NOTIFY selectedChanged)
  Q_PROPERTY(QVariantList tools READ tools NOTIFY toolsChanged)
  Q_PROPERTY(bool toolsAvailable READ toolsAvailable NOTIFY toolsChanged)
  Q_PROPERTY(QVariantList toolPolicyItems READ toolPolicyItems CONSTANT)

signals:
  void selectedChanged();
  void providerEnabledChanged(const QString &providerId, bool enabled);
  void toolsChanged();

public:
  enum Role {
    NameRole = Qt::UserRole + 1,
    TypeRole,
    IconSourceRole,
    IsProviderRole,
    IndentRole,
    EnabledRole,
    AliasRole,
    EntrypointIdRole,
    ExpandedRole,
    ExpandableRole,
    DescriptionRole,
    ProvenanceRole,
    IndexInRootSearchRole,
    SupportsRootIndexRole
  };

  explicit ExtensionSettingsModel(AI::ToolRegistry &tools, QObject *parent = nullptr);

  int rowCount(const QModelIndex &parent = {}) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  QString selectedTitle() const;
  QString selectedIconSource() const;
  QString selectedDescription() const;
  bool hasSelection() const;
  bool hasPreferences() const;
  bool selectedIsProvider() const;
  bool selectedEnabled() const;
  QString selectedAlias() const;
  int selectedRow() const { return m_selectedRow; }
  PreferenceFormModel *preferenceModel() const { return m_prefModel; }
  PreferenceFormModel *commandPreferenceModel() const { return m_cmdPrefModel; }
  PreferenceFormModel *toolPreferenceModel() const { return m_toolPrefModel; }
  QString selectedProviderId() const;
  QString selectedProvenance() const;
  bool selectedIndexInRootSearch() const;
  bool selectedSupportsRootIndex() const;
  ProviderCommandModel *commandModel() const { return m_commandModel; }
  QVariantList settingsPages() const;
  QVariantList tools() const;
  bool toolsAvailable() const;
  QVariantList toolPolicyItems() const;

  Q_INVOKABLE void setFilter(const QString &text);
  Q_INVOKABLE void select(int row);
  Q_INVOKABLE void setEnabled(int row, bool value);
  Q_INVOKABLE void setAlias(int row, const QString &alias);
  Q_INVOKABLE void toggleExpanded(int row);
  Q_INVOKABLE void moveUp();
  Q_INVOKABLE void moveDown();
  Q_INVOKABLE void activate();
  Q_INVOKABLE void selectProviderById(const QString &providerId);
  Q_INVOKABLE void setEnabledByEntrypointId(const QString &id, bool value);
  Q_INVOKABLE void setIndexInRootSearchByEntrypointId(const QString &id, bool value);
  Q_INVOKABLE void setSelectedIndexInRootSearch(bool value);
  Q_INVOKABLE void setAliasByEntrypointId(const QString &id, const QString &alias);
  Q_INVOKABLE void setShortcutByEntrypointId(const QString &id, const QString &shortcut);
  Q_INVOKABLE void clearShortcutByEntrypointId(const QString &id);
  Q_INVOKABLE void loadCommandPreferences(const QString &entrypointId);
  Q_INVOKABLE void loadToolPreferences(const QString &toolId);
  Q_INVOKABLE void setToolPolicy(const QString &toolId, const QString &policy);

private:
  struct Entry {
    QString name;
    QString type;
    QString iconSource;
    QString description;
    bool isProvider;
    bool enabled;
    QString alias;
    QString shortcut;
    EntrypointId entrypointId;
    QString providerId;
    int indent;
    QString provenance;
    bool expanded = true;
    int childCount = 0;
    bool indexInRootSearch = false;
    bool supportsRootIndex = false;
  };

  void rebuild(const QString &filter);
  void rebuildVisible();
  void loadCommandsForProvider(const QString &providerId);
  int findVisibleEntryByEntrypointId(const QString &id) const;
  void applyIndexInRootSearch(const EntrypointId &id, bool value);
  void setIndexInRootSearch(int row, bool value);

public:
  static QString provenanceForProvider(RootProvider *provider);

private:
  std::vector<Entry> m_allEntries;
  std::vector<int> m_visibleIndices;
  int m_selectedRow = -1;
  QString m_filter;
  PreferenceFormModel *m_prefModel;
  PreferenceFormModel *m_cmdPrefModel;
  PreferenceFormModel *m_toolPrefModel;
  ProviderCommandModel *m_commandModel;
  std::set<QString> m_expandedProviders;
  AI::ToolRegistry &m_tools;
};
