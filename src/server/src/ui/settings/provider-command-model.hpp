#pragma once
#include "fuzzy/fuzzy-searchable.hpp"
#include <QAbstractListModel>
#include <QString>
#include <vector>

class ProviderCommandModel : public QAbstractListModel {
  Q_OBJECT
  Q_PROPERTY(int count READ rowCount NOTIFY countChanged)
  Q_PROPERTY(int totalCount READ totalCount NOTIFY totalCountChanged)

signals:
  void countChanged();
  void totalCountChanged();

public:
  enum Role {
    NameRole = Qt::UserRole + 1,
    TypeRole,
    IconSourceRole,
    EnabledRole,
    AliasRole,
    EntrypointIdRole,
    DescriptionRole,
    HasPreferencesRole,
    ShortcutRole,
    IndexInRootSearchRole,
    SupportsRootIndexRole
  };

  struct Command {
    QString name;
    QString type;
    QString iconSource;
    QString description;
    bool enabled;
    bool hasPreferences;
    QString alias;
    QString entrypointId;
    QString shortcut;
    bool indexInRootSearch = false;
    bool supportsRootIndex = false;

    bool operator==(const Command &) const = default;
  };

  explicit ProviderCommandModel(QObject *parent = nullptr);

  int rowCount(const QModelIndex &parent = {}) const override;
  int totalCount() const { return static_cast<int>(m_allCommands.size()); }
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  void load(std::vector<Command> commands);
  void clear();

  bool setEnabled(const QString &entrypointId, bool value);
  void setAllEnabled(bool value);
  bool setAlias(const QString &entrypointId, const QString &alias);
  bool setShortcut(const QString &entrypointId, const QString &shortcut);
  bool setIndexInRootSearch(const QString &entrypointId, bool value);

  Q_INVOKABLE int findByEntrypointId(const QString &id) const;
  Q_INVOKABLE void setFilter(const QString &text);

private:
  void rebuildVisible();
  int visibleRowFor(int allIdx) const;

  std::vector<Command> m_allCommands;
  std::vector<int> m_visibleIndices;
  std::vector<Scored<int>> m_scored;
  QString m_filter;
};

template <> struct fuzzy::FuzzySearchable<ProviderCommandModel::Command> {
  static fuzzy::Match score(const ProviderCommandModel::Command &cmd, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted({{cmd.name.toStdString(), 1.0}, {cmd.alias.toStdString(), 1.0}}, query);
  }
};
