#include "ai-command-form.hpp"
#include <QUrl>
#include "builtins/ai/ai-commands.hpp"
#include "service-registry.hpp"
#include "services/ai/ai-model-selector-utils.hpp"
#include "services/ai/ai-preferences.hpp"
#include "services/ai/ai-service.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "services/toast/toast-service.hpp"
#include "ui/action-panel/action-panel-state.hpp"
#include "ui/action-panel/action.hpp"
#include "ui/views/view-utils.hpp"

namespace {

const auto DEFAULT_ICON_ID = QStringLiteral("default");

QString outputId(AiCommandStore::Output output) {
  switch (output) {
  case AiCommandStore::Output::Paste:
    return QStringLiteral("paste");
  case AiCommandStore::Output::Copy:
    return QStringLiteral("copy");
  case AiCommandStore::Output::Chat:
    return QStringLiteral("chat");
  }
  return {};
}

} // namespace

AiCommandForm::AiCommandForm(QObject *parent) : QObject(parent) {
  buildIconItems();
  m_selectedIcon = m_defaultIconEntry;
}

QString AiCommandForm::title() const {
  if (!m_initial) return tr("Create AI Command");
  return (m_duplicate ? tr("Duplicate \"%1\"") : tr("Edit \"%1\""))
      .arg(QString::fromStdString(m_initial->name));
}

ImageUrl AiCommandForm::icon() const {
  if (const auto *edited = editedCommand()) return ImageUrl(AiCommands::iconUrl(*edited));
  return ImageUrl(AiCommands::defaultIconUrl().setBadge(BuiltinIcon::Plus));
}

QString AiCommandForm::submitTitle() const {
  return editedCommand() ? tr("Save Command") : tr("Create Command");
}

const AiCommandStore::Command *AiCommandForm::editedCommand() const {
  return m_initial && !m_duplicate ? &*m_initial : nullptr;
}

void AiCommandForm::componentComplete() {

  auto *services = ServiceRegistry::instance();

  if (const auto *command = services->aiCommands()->find(m_commandId.toStdString())) m_initial = *command;

  if (m_initial) {
    m_name = m_duplicate ? tr("Copy of %1").arg(QString::fromStdString(m_initial->name))
                         : QString::fromStdString(m_initial->name);
    m_prompt = QString::fromStdString(m_initial->prompt);
    m_modelId = QString::fromStdString(m_initial->model);
    m_output = m_initial->output;
    if (auto item = m_iconModel.itemDataById(QString::fromStdString(m_initial->icon)); !item.isEmpty()) {
      m_selectedIcon = item;
    }
  } else {
    const auto model = AI::defaultModel(*services->config());
    if (model && services->ai()->isAvailable(*model, AI::Capability::Completion)) {
      m_modelId = QString::fromStdString(model->toString());
    }
  }

  connect(services->ai(), &AI::Service::modelsChanged, this, &AiCommandForm::rebuildModels);
  rebuildModels();
  emit formChanged();
}

QVariantList AiCommandForm::promptCompletions() const {
  return {
      QVariantMap{
          {QStringLiteral("iconSource"), qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::TextCursor))},
          {QStringLiteral("title"), tr("Selected Text")},
          {QStringLiteral("value"), QString::fromLatin1(AiCommands::SELECTION_PLACEHOLDER)},
      },
      QVariantMap{
          {QStringLiteral("iconSource"), qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::CopyClipboard))},
          {QStringLiteral("title"), tr("Clipboard Text or Image")},
          {QStringLiteral("value"), QString::fromLatin1(AiCommands::CLIPBOARD_PLACEHOLDER)},
      },
      QVariantMap{
          {QStringLiteral("iconSource"), qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::TextCursor))},
          {QStringLiteral("title"), tr("Argument")},
          {QStringLiteral("value"), QStringLiteral("argument")},
          {QStringLiteral("template"), QStringLiteral("{argument name=\"\"}")},
          {QStringLiteral("cursorOffset"), 16},
      },
  };
}

void AiCommandForm::buildIconItems() {
  QVariantList icons;
  icons.reserve(static_cast<qsizetype>(BuiltinIconService::mapping().size()) + 1);

  m_defaultIconEntry = qml::makeDropdownItem(
      DEFAULT_ICON_ID, tr("Default"), qml::imageSourceFor(ImageURL::builtin(AiCommands::DEFAULT_ICON)));
  icons.append(m_defaultIconEntry);

  for (const auto &[icon, name] : BuiltinIconService::mapping()) {
    auto url = ImageURL::builtinByName(QString::fromLatin1(name));
    icons.append(qml::makeDropdownItem(url.toString(), QString::fromUtf8(name), qml::imageSourceFor(url)));
  }

  m_iconModel.setItems(icons);
}

void AiCommandForm::rebuildModels() {
  m_modelItems = buildGroupedModelList(ServiceRegistry::instance()->ai(), AI::Capability::Completion);
  m_currentModel.clear();

  for (const auto &section : std::as_const(m_modelItems)) {
    const auto items = section.toMap()[QStringLiteral("items")].toList();
    for (const auto &item : items) {
      const auto map = item.toMap();
      if (map[QStringLiteral("id")].toString() == m_modelId) m_currentModel = map;
    }
  }

  emit modelsChanged();
}

void AiCommandForm::selectModel(const QVariantMap &item) {
  m_modelId = item[QStringLiteral("id")].toString();
  m_currentModel = item;
  emit modelsChanged();
}

QVariantList AiCommandForm::outputItems() const {
  using enum AiCommandStore::Output;
  return {QVariantMap{
      {QStringLiteral("items"),
       QVariantList{
           qml::makeDropdownItem(outputId(Paste), AiCommands::outputLabel(Paste),
                                 qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::TextCursor))),
           qml::makeDropdownItem(outputId(Copy), AiCommands::outputLabel(Copy),
                                 qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::CopyClipboard))),
           qml::makeDropdownItem(outputId(Chat), AiCommands::outputLabel(Chat),
                                 qml::imageSourceFor(ImageURL::builtin(BuiltinIcon::SpeechBubble))),
       }},
  }};
}

QVariantMap AiCommandForm::currentOutput() const {
  const auto items = outputItems().first().toMap()[QStringLiteral("items")].toList();
  for (const auto &item : items) {
    if (item.toMap()[QStringLiteral("id")].toString() == outputId(m_output)) return item.toMap();
  }
  return {};
}

void AiCommandForm::selectOutput(const QVariantMap &item) {
  using enum AiCommandStore::Output;
  const auto id = item[QStringLiteral("id")].toString();
  for (const auto output : {Paste, Copy, Chat}) {
    if (id == outputId(output)) m_output = output;
  }
  emit formChanged();
}

void AiCommandForm::selectIcon(const QVariantMap &item) {
  m_selectedIcon = item;
  emit formChanged();
}

bool AiCommandForm::submit() {
  auto *services = ServiceRegistry::instance();
  auto *store = services->aiCommands();
  const auto *edited = editedCommand();
  const auto name = m_name.trimmed().toStdString();
  const auto prompt = m_prompt.trimmed().toStdString();

  m_nameError.clear();
  m_promptError.clear();
  m_modelError.clear();

  if (name.empty()) {
    m_nameError = tr("Enter a name");
  } else if (const auto *other = store->findByName(name); other && (!edited || other->id != edited->id)) {
    m_nameError = tr("Another command has this name");
  }
  if (prompt.empty()) m_promptError = tr("Enter a prompt");
  if (m_currentModel.isEmpty()) m_modelError = tr("Choose a model");

  emit errorsChanged();

  if (!m_nameError.isEmpty() || !m_promptError.isEmpty() || !m_modelError.isEmpty()) return false;

  const auto iconId = m_selectedIcon[QStringLiteral("id")].toString();
  AiCommandStore::Command command{
      .id = edited ? edited->id : std::string(),
      .name = name,
      .icon = iconId == DEFAULT_ICON_ID ? std::string() : iconId.toStdString(),
      .prompt = prompt,
      .model = m_modelId.toStdString(),
      .output = m_output,
  };

  if (edited) {
    if (!store->update(std::move(command))) {
      services->toastService()->failure(tr("Failed to save command"));
      return false;
    }
  } else {
    store->add(std::move(command));
  }

  services->toastService()->success(edited ? tr("Command saved") : tr("Command created"));
  return true;
}

void AiCommandForm::setName(const QString &value) {
  if (m_name == value) return;
  m_name = value;
  emit formChanged();
}

void AiCommandForm::setPrompt(const QString &value) {
  if (m_prompt == value) return;
  m_prompt = value;
  emit formChanged();
}
