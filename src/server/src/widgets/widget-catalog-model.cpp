#include "widgets/widget-catalog-model.hpp"
#include "extension/extension-widget.hpp"
#include "theme/theme.hpp"
#include "ui/views/view-utils.hpp"
#include "widgets/widget-layout.hpp"
#include "widgets/widget-presenter.hpp"
#include "widgets/widget-session.hpp"
#include "ui/settings/preference-form-model.hpp"

WidgetCatalogModel::WidgetCatalogModel(WidgetController &controller, bool filtered, QObject *parent)
    : QAbstractListModel(parent), m_controller(controller), m_preferences(new PreferenceFormModel(this)),
      m_filtered(filtered) {
  connect(&controller, &WidgetController::catalogChanged, this, &WidgetCatalogModel::rebuild);
  connect(&controller, &WidgetController::rowChanged, this, [this] {
    if (rowCount() > 0) emit dataChanged(index(0), index(rowCount() - 1), {AddedRole});
    emit fullChanged();
    emit visibleChanged();
  });
  connect(&controller, &WidgetController::preferencesSaved, this, [this](const EntrypointId &id) {
    for (const auto &entry : m_entries) {
      if (!WidgetController::usesPreferences(*entry->widget, id)) continue;
      stopPreview(*entry);
      if (m_previewing) startPreview(*entry);
    }
  });
  connect(&ThemeService::instance(), &ThemeService::themeChanged, this, [this] {
    for (const auto &entry : m_entries) {
      if (!entry->model) continue;
      entry->content = widget_presenter::present(*entry->model);
      notify(*entry);
    }
  });
  rebuild();
}

WidgetCatalogModel::~WidgetCatalogModel() { stopPreviews(); }

void WidgetCatalogModel::rebuild() {
  const auto catalog = m_controller.catalog();
  std::vector<std::unique_ptr<Entry>> entries;
  entries.reserve(catalog.size());

  for (const auto &widget : catalog) {
    if (m_filtered && QString::fromStdString(widget->uniqueId().provider) != m_provider) continue;

    // an unchanged widget keeps its preview running
    const auto built = WidgetController::builtAt(*widget);
    const auto existing = std::ranges::find_if(m_entries, [&](const auto &entry) {
      return entry && entry->widget->uniqueId() == widget->uniqueId() && entry->builtAt == built;
    });

    auto entry = existing != m_entries.end() ? std::move(*existing) : std::make_unique<Entry>();
    entry->widget = widget;
    entry->builtAt = built;
    entries.emplace_back(std::move(entry));
  }

  for (const auto &entry : m_entries) {
    if (entry) stopPreview(*entry);
  }

  beginResetModel();
  m_entries = std::move(entries);
  endResetModel();
  emit countChanged();
  if (m_previewing) startPreviews();
}

int WidgetCatalogModel::rowCount(const QModelIndex &parent) const {
  return parent.isValid() ? 0 : static_cast<int>(m_entries.size());
}

QVariant WidgetCatalogModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid() || index.row() >= rowCount()) return {};
  const auto &entry = *m_entries.at(index.row());
  const auto &widget = *entry.widget;

  const auto perPage = [&] {
    const auto kind =
        widgetTemplateFromName(entry.content.value(QStringLiteral("kind")).toString().toStdString());
    return kind ? widget_layout::itemsPerPage(
                      *kind, entry.content.value(QStringLiteral("variant")).toString(), PREVIEW_UNITS)
                : 1;
  };

  switch (role) {
  case WidgetIdRole:
    return QString::fromStdString(widget.uniqueId());
  case WidgetTitleRole:
    return widget.name();
  case ExtensionTitleRole:
    return widget.repositoryDisplayName();
  case DescriptionRole:
    return widget.description();
  case IconRole:
    return qml::imageSourceFor(widget.iconUrl());
  case AddedRole:
    return m_controller.contains(widget.uniqueId());
  case UnitsRole:
    return PREVIEW_UNITS;
  case CardStateRole:
    return WidgetController::stateName(entry.state);
  case ContentRole:
    return entry.content;
  case PageItemsRole:
    return entry.content.value(QStringLiteral("items")).toList().mid(0, perPage());
  case PageRole:
    return 0;
  case PageCountRole:
    return widget_layout::pageCount(
        static_cast<std::size_t>(entry.content.value(QStringLiteral("items")).toList().size()), perPage());
  case PerPageRole:
    return perPage();
  case SelectedRole:
    return false;
  case HasPreferencesRole:
    return !widget.preferences().empty();
  default:
    return {};
  }
}

QHash<int, QByteArray> WidgetCatalogModel::roleNames() const {
  return {
      {WidgetIdRole, "widgetId"},
      {WidgetTitleRole, "widgetTitle"},
      {ExtensionTitleRole, "extensionTitle"},
      {DescriptionRole, "description"},
      {IconRole, "icon"},
      {AddedRole, "added"},
      {UnitsRole, "units"},
      {CardStateRole, "cardState"},
      {ContentRole, "content"},
      {PageItemsRole, "pageItems"},
      {PageRole, "page"},
      {PageCountRole, "pageCount"},
      {PerPageRole, "perPage"},
      {SelectedRole, "selected"},
      {HasPreferencesRole, "hasPreferences"},
  };
}

bool WidgetCatalogModel::full() const { return m_controller.isFull(); }

bool WidgetCatalogModel::visible() const { return m_controller.isVisible(); }

void WidgetCatalogModel::setVisible(bool visible) { m_controller.setVisible(visible); }

void WidgetCatalogModel::setPreviewing(bool previewing) {
  if (m_previewing == previewing) return;
  m_previewing = previewing;
  if (previewing) {
    startPreviews();
  } else {
    stopPreviews();
  }
  emit previewingChanged();
}

void WidgetCatalogModel::toggle(int index) {
  if (index < 0 || index >= rowCount()) return;
  const auto id = static_cast<std::string>(m_entries.at(index)->widget->uniqueId());
  if (m_controller.contains(id)) {
    m_controller.remove(id);
  } else {
    m_controller.add(id);
  }
}

void WidgetCatalogModel::setProvider(const QString &provider) {
  if (m_provider == provider) return;
  m_provider = provider;
  rebuild();
}

void WidgetCatalogModel::loadPreferences(int index) {
  if (index < 0 || index >= rowCount()) return;
  const auto &widget = *m_entries.at(index)->widget;
  m_preferences->loadWidget(widget.uniqueId(), widget.preferences());
}

int WidgetCatalogModel::indexOf(const QString &widgetId) const {
  const auto it = std::ranges::find_if(m_entries, [&](const auto &entry) {
    return QString::fromStdString(entry->widget->uniqueId()) == widgetId;
  });
  return it != m_entries.end() ? static_cast<int>(std::distance(m_entries.begin(), it)) : -1;
}

void WidgetCatalogModel::startPreviews() {
  for (const auto &entry : m_entries)
    startPreview(*entry);
}

void WidgetCatalogModel::stopPreviews() {
  for (const auto &entry : m_entries)
    stopPreview(*entry);
}

void WidgetCatalogModel::stopPreview(Entry &entry) {
  if (!entry.session) return;
  // its handlers point at the entry, which may be about to go
  entry.session->disconnect(this);
  entry.session->stop();
  entry.session->deleteLater();
  entry.session = nullptr;
}

void WidgetCatalogModel::startPreview(Entry &entry) {
  if (entry.session) return;

  if (m_controller.missingRequiredPreference(*entry.widget)) {
    entry.state = WidgetController::CardState::Setup;
    notify(entry);
    return;
  }

  auto *session = m_controller.preview(entry.widget->uniqueId(), this);
  if (!session) return;
  entry.session = session;
  entry.state = WidgetController::CardState::Loading;

  auto *raw = &entry;
  connect(session, &WidgetSession::rendered, this, [this, raw](const WidgetModel &model) {
    raw->model = model;
    raw->content = widget_presenter::present(model);
    if (!model.isLoading) raw->state = WidgetController::CardState::Ready;
    notify(*raw);
    // a preview shows one complete render: its worker stops there, as a background refresh does
    if (!model.isLoading) stopPreview(*raw);
  });
  connect(session, &WidgetSession::failed, this, [this, raw](const QString &) {
    // the next preview tries again
    stopPreview(*raw);
    raw->state = WidgetController::CardState::Failed;
    raw->model.reset();
    raw->content.clear();
    notify(*raw);
  });
  notify(entry);
  session->start(WidgetSession::VISIBLE_TIMEOUT);
}

void WidgetCatalogModel::notify(const Entry &entry) {
  const auto it = std::ranges::find(m_entries, &entry, [](const auto &e) { return e.get(); });
  if (it == m_entries.end()) return;
  const auto row = static_cast<int>(std::distance(m_entries.begin(), it));
  emit dataChanged(index(row), index(row));
}
