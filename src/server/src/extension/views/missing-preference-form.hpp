#pragma once
#include <QtQml/qqmlregistration.h>
#include "common/entrypoint.hpp"
#include "ui/quick/completion-model.hpp"
#include "ui/views/app-selector-model.hpp"
#include "command/preference.hpp"
#include <QAbstractListModel>
#include <memory>
#include <vector>

class ExtensionCommand;
class QmlViewHost;

/**
 * The required preferences an extension command still misses, as form fields (MissingPreferenceView).
 */
class MissingPreferenceFormModel : public QAbstractListModel {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")

public:
  enum Role {
    TypeRole = Qt::UserRole + 1,
    FieldIdRole,
    LabelRole,
    CheckboxLabelRole,
    DescriptionRole,
    PlaceholderRole,
    ValueRole,
    DropdownModelRole,
    CurrentDropdownItemRole,
    ReadOnlyRole,
    MultipleRole,
    CanChooseFilesRole,
    CanChooseDirectoriesRole
  };

  /// The form asking for the missing preferences of a command, which is launched once they are saved.
  static QmlViewHost *createView(std::shared_ptr<ExtensionCommand> command,
                                 const std::vector<Preference> &preferences,
                                 const PreferenceValues &preferenceValues);

  explicit MissingPreferenceFormModel(QObject *parent = nullptr);

  int rowCount(const QModelIndex &parent = {}) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  void load(const std::vector<Preference> &preferences, const PreferenceValues &existingValues);
  Q_INVOKABLE void setFieldValue(int row, const QVariant &value);

  const PreferenceValues &values() const { return m_values; }

  struct ValidateResult {
    bool valid;
    int firstInvalidRow;
  };

  ValidateResult validate() const;

signals:
  void validationChanged();

private:
  struct Field {
    QString type;
    QString id;
    QString label;
    QString checkboxLabel;
    QString description;
    QString placeholder;
    QVariant value;
    CompletionModel *dropdownModel = nullptr;
    bool multiple = false;
    bool canChooseFiles = true;
    bool canChooseDirectories = false;
  };

  CompletionModel *appModel();

  std::vector<Field> m_fields;
  AppSelectorModel *m_appModel = nullptr;
  PreferenceValues m_values;
};
