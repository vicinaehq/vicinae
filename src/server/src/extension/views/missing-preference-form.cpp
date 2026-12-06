#include "extension/views/missing-preference-form.hpp"

#include "internal/glaze-qt.hpp"
#include <common/enumerate.hpp>
#include <utility>
#include "extension/extension-command.hpp"
#include "navigation-controller.hpp"
#include "ui/views/view-utils.hpp"
#include "service-registry.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/views/qml-view-host.hpp"
#include <QCoreApplication>

static QString preferenceType(const Preference &p) {
  return std::visit(
      [](const auto &d) -> QString {
        using T = std::decay_t<decltype(d)>;
        if constexpr (std::is_same_v<T, Preference::TextData>)
          return QStringLiteral("text");
        else if constexpr (std::is_same_v<T, Preference::PasswordData>)
          return QStringLiteral("password");
        else if constexpr (std::is_same_v<T, Preference::CheckboxData>)
          return QStringLiteral("checkbox");
        else if constexpr (std::is_same_v<T, Preference::DropdownData>)
          return QStringLiteral("dropdown");
        else if constexpr (std::is_same_v<T, Preference::FilePickerData>)
          return QStringLiteral("filepicker");
        else if constexpr (std::is_same_v<T, Preference::DirectoryPickerData>)
          return QStringLiteral("directorypicker");
        else if constexpr (std::is_same_v<T, Preference::AppPickerData>)
          return QStringLiteral("apppicker");
        else if constexpr (std::is_same_v<T, Preference::CustomData>)
          return QStringLiteral("custom");
        else
          return QStringLiteral("text");
      },
      p.data());
}

static QVariantMap dropdownItem(const Preference::DropdownData::Option &opt) {
  return qml::makeDropdownItem(opt.value, opt.title, opt.icon ? qml::imageSourceFor(*opt.icon) : QString());
}

static bool populateDropdown(CompletionModel *model, const Preference &p) {
  auto d = p.data();
  auto *dd = std::get_if<Preference::DropdownData>(&d);
  if (!dd) return false;

  if (!dd->sections.empty()) {
    QVariantList sections;
    for (const auto &section : dd->sections) {
      QVariantList items;
      for (const auto &opt : section.options)
        items.append(dropdownItem(opt));
      sections.append(
          QVariantMap{{QStringLiteral("title"), section.title}, {QStringLiteral("items"), items}});
    }
    model->setSections(sections);
    return true;
  }

  if (dd->options.empty()) return false;
  QVariantList items;
  for (const auto &opt : dd->options)
    items.append(dropdownItem(opt));
  model->setItems(items);
  return true;
}

static void applyPickerFlags(const Preference &p, bool &multiple, bool &canChooseFiles,
                             bool &canChooseDirectories) {
  auto d = p.data();
  if (auto *ap = std::get_if<Preference::AppPickerData>(&d)) { multiple = ap->multiple; }
  if (auto *fp = std::get_if<Preference::FilePickerData>(&d)) {
    multiple = fp->multiple;
    canChooseFiles = true;
    canChooseDirectories = false;
  }
  if (auto *dp = std::get_if<Preference::DirectoryPickerData>(&d)) {
    multiple = dp->multiple;
    canChooseFiles = false;
    canChooseDirectories = true;
  }
}

static QString checkboxLabel(const Preference &p) {
  auto d = p.data();
  if (auto *cb = std::get_if<Preference::CheckboxData>(&d)) return cb->label.value_or(QString());
  return {};
}

MissingPreferenceFormModel::MissingPreferenceFormModel(QObject *parent) : QAbstractListModel(parent) {}

int MissingPreferenceFormModel::rowCount(const QModelIndex &) const {
  return static_cast<int>(m_fields.size());
}

QVariant MissingPreferenceFormModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid() || index.row() < 0 || index.row() >= static_cast<int>(m_fields.size())) return {};
  const auto &f = m_fields[index.row()];
  switch (role) {
  case TypeRole:
    return f.type;
  case FieldIdRole:
    return f.id;
  case LabelRole:
    return f.label;
  case CheckboxLabelRole:
    return f.checkboxLabel;
  case DescriptionRole:
    return f.description;
  case PlaceholderRole:
    return f.placeholder;
  case ValueRole:
    return f.value;
  case DropdownModelRole:
    return QVariant::fromValue(static_cast<QObject *>(f.dropdownModel));
  case CurrentDropdownItemRole: {
    if (!f.dropdownModel) return {};
    auto option = f.dropdownModel->itemDataById(f.value.toString());
    return option.isEmpty() ? QVariant{} : QVariant(option);
  }
  case ReadOnlyRole:
    return false;
  case MultipleRole:
    return f.multiple;
  case CanChooseFilesRole:
    return f.canChooseFiles;
  case CanChooseDirectoriesRole:
    return f.canChooseDirectories;
  default:
    return {};
  }
}

QHash<int, QByteArray> MissingPreferenceFormModel::roleNames() const {
  return {{TypeRole, "type"},
          {FieldIdRole, "fieldId"},
          {LabelRole, "label"},
          {CheckboxLabelRole, "checkboxLabel"},
          {DescriptionRole, "description"},
          {PlaceholderRole, "placeholder"},
          {ValueRole, "value"},
          {DropdownModelRole, "dropdownModel"},
          {CurrentDropdownItemRole, "currentDropdownItem"},
          {ReadOnlyRole, "readOnly"},
          {MultipleRole, "multiple"},
          {CanChooseFilesRole, "canChooseFiles"},
          {CanChooseDirectoriesRole, "canChooseDirectories"}};
}

void MissingPreferenceFormModel::load(const std::vector<Preference> &preferences,
                                      const PreferenceValues &existingValues) {
  beginResetModel();
  for (const auto &f : m_fields) {
    if (f.dropdownModel && f.dropdownModel != appModel()) f.dropdownModel->deleteLater();
  }
  m_fields.clear();
  m_values = {};

  for (const auto &pref : preferences) {
    const auto *value = preferences::find(existingValues, pref.name().toStdString());
    bool const hasValue = value && !value->is_null();
    bool const isMissing = pref.required() && !hasValue && !pref.hasDefaultValue();

    if (!isMissing) continue;

    Field f;
    f.type = preferenceType(pref);
    f.id = pref.name();
    f.label = pref.title();
    f.checkboxLabel = checkboxLabel(pref);
    f.description = pref.description();
    f.placeholder = pref.placeholder();
    if (std::holds_alternative<Preference::DropdownData>(pref.data())) {
      f.dropdownModel = new CompletionModel(this);
      if (!populateDropdown(f.dropdownModel, pref)) {
        f.dropdownModel->deleteLater();
        f.dropdownModel = nullptr;
      }
    } else if (std::holds_alternative<Preference::AppPickerData>(pref.data())) {
      f.dropdownModel = appModel();
    }
    applyPickerFlags(pref, f.multiple, f.canChooseFiles, f.canChooseDirectories);

    if (f.type == QStringLiteral("checkbox")) {
      f.value = false;
      m_values[f.id.toStdString()] = false;
    }

    m_fields.push_back(std::move(f));
  }
  endResetModel();
}

CompletionModel *MissingPreferenceFormModel::appModel() {
  if (!m_appModel) m_appModel = new AppSelectorModel(this);
  return m_appModel->model();
}

void MissingPreferenceFormModel::setFieldValue(int row, const QVariant &value) {
  if (row < 0 || std::cmp_greater_equal(row, m_fields.size())) return;
  m_fields[row].value = value;
  m_values[m_fields[row].id.toStdString()] = qVariantToGlazeGeneric(value);
  auto idx = index(row);
  emit dataChanged(idx, idx, {ValueRole, CurrentDropdownItemRole});
}

MissingPreferenceFormModel::ValidateResult MissingPreferenceFormModel::validate() const {
  for (const auto &[i, f] : m_fields | vicinae::enumerate) {
    const auto *value = preferences::find(m_values, f.id.toStdString());
    if (!value || preferences::isEmpty(*value)) return {false, static_cast<int>(i)};
  }
  return {true, -1};
}

QmlViewHost *MissingPreferenceFormModel::createView(std::shared_ptr<ExtensionCommand> command,
                                                    const std::vector<Preference> &preferences,
                                                    const PreferenceValues &preferenceValues) {
  auto *view = new QmlViewHost(u"MissingPreferenceView",
                               {{QStringLiteral("commandName"), command->repositoryDisplayName()},
                                {QStringLiteral("commandIcon"), qml::imageSourceFor(command->iconUrl())}});
  auto *model = new MissingPreferenceFormModel(view);

  model->load(preferences, preferenceValues);
  view->setViewProperty(QStringLiteral("prefModel"), QVariant::fromValue(model));
  view->handle(QStringLiteral("submit"), [view, model, command = std::move(command)](const QVariant &) {
    auto *ctx = view->context();

    if (!model->validate().valid) {
      ctx->services->toastService()->failure(
          QCoreApplication::translate("MissingPreferenceView", "Please fill in all required fields"));
      return QVariant(false);
    }

    ServiceRegistry::instance()->rootItemManager()->setPreferenceValues(command->uniqueId(), model->values());

    // the view owns this handler: what is needed after the pop is taken out first
    const auto launched = command;
    view->pop();
    ctx->navigation->launch(launched);
    return QVariant(true);
  });

  return view;
}
