#include "extension/views/extension-view-host.hpp"
#include "common/context.hpp"
#include "extension/extension-action-list-view.hpp"
#include "extension/extension-command.hpp"
#include "extension/extension-render-tap.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "services/search-index/search-index-service.hpp"
#include "ui/views/view-utils.hpp"
#include <QGuiApplication>
#include <QKeyEvent>
#include <QWindow>
#include <chrono>
#include <utility>

static const std::chrono::milliseconds THROTTLE_DEBOUNCE_DURATION(300);

ExtensionViewHost::ExtensionViewHost(ExtensionActionPanelBuilder::NotifyFn notify, QObject *parent)
    : ViewHostBase(), m_notify(std::move(notify)), m_searchDebounce(new QTimer(this)) {
  m_searchDebounce->setSingleShot(true);
  connect(m_searchDebounce, &QTimer::timeout, this, &ExtensionViewHost::handleDebouncedSearch);
}

QUrl ExtensionViewHost::qmlComponentUrl() const { return qml::componentUrl(u"ExtensionView"); }

QUrl ExtensionViewHost::qmlSearchAccessoryUrl() const {
  if (m_dropdownModel.rowCount() > 0) return qml::componentUrl(u"ExtensionDropdownAccessory");
  if (!m_linkAccessoryText.isEmpty()) return qml::componentUrl(u"FormLinkAccessory");
  return {};
}

QVariantMap ExtensionViewHost::qmlProperties() {
  return {{QStringLiteral("host"), QVariant::fromValue(this)}};
}

void ExtensionViewHost::loadInitialData() {
  setLoading(true);
  setSearchInteractive(false);
}

void ExtensionViewHost::onReactivated() {
  if (auto *list = activeModel<ExtensionListModel>()) {
    list->refreshActionPanel();
  } else if (auto *grid = activeModel<ExtensionGridModel>()) {
    grid->refreshActionPanel();
  } else if (auto *detail = std::get_if<DetailState>(&m_model)) {
    if (detail->actions) {
      auto notify = [this](const QString &handler, const QJsonArray &args) {
        notifyExtension(handler, args);
      };
      setActions(ExtensionActionPanelBuilder::build(*detail->actions, notify));
    }
  } else if (activeModel<ExtensionFormModel>() && m_formActions) {
    auto *form = activeModel<ExtensionFormModel>();
    auto notify = [this](const QString &handler, const QJsonArray &args) { notifyExtension(handler, args); };
    auto submit = [this, form]() -> std::expected<QJsonObject, QString> { return form->submit(); };
    setActions(ExtensionActionPanelBuilder::build(*m_formActions, notify,
                                                  ActionPanelState::ShortcutPreset::Form, submit));
  }
}

void ExtensionViewHost::setActions(std::unique_ptr<ActionPanelState> actions) {
  auto *root = actionPanelRoot();

  if (root && !actions->id().isEmpty() && root->id() == actions->id()) {
    static_cast<ActionListView *>(root)->adoptState(std::move(actions));
    if (context()) { context()->navigation->notifyActionPanelChanged(this); }
    return;
  }

  auto *view = new ExtensionActionListView(
      [this](const QString &handler, const QJsonArray &args) { notifyExtension(handler, args); }, QString(),
      this);
  view->adoptState(std::move(actions));
  BaseView::setActions(static_cast<ActionPanelView *>(view));
}

void ExtensionViewHost::render(const RenderModel &model) {
  bool const wasFirstRender = m_firstRender;

  auto needsSwitch = [&]() -> bool {
    if (m_firstRender) return true;
    if (std::holds_alternative<ListModel>(model)) return !activeModel<ExtensionListModel>();
    if (std::holds_alternative<GridModel>(model)) return !activeModel<ExtensionGridModel>();
    if (std::holds_alternative<RootDetailModel>(model)) return !std::holds_alternative<DetailState>(m_model);
    if (std::holds_alternative<FormModel>(model)) return !activeModel<ExtensionFormModel>();
    return false;
  };

  if (needsSwitch()) {
    m_firstRender = false;
    switchViewType(model);
  }

  QString currentText = searchText();

  if (auto *listModel = std::get_if<ListModel>(&model)) {
    renderList(*listModel);
  } else if (auto *gridModel = std::get_if<GridModel>(&model)) {
    renderGrid(*gridModel);
  } else if (auto *detailModel = std::get_if<RootDetailModel>(&model)) {
    renderDetail(*detailModel);
  } else if (auto *formModel = std::get_if<FormModel>(&model)) {
    renderForm(*formModel);
  } else {
    qWarning() << "Extension sent unrecognized model type";
  }

  // make sure we forward the fallback text correctly, even when the target List/Grid is controlled
  // it is important to take a snapshot of the search text BEFORE we do the first render because a controlled
  // component will change the search text as part of its render.
  if (wasFirstRender && m_onSearchTextChange.has_value() && !currentText.isEmpty()) {
    qDebug() << "sending initial text" << currentText;
    setSearchText(currentText);
    ++m_searchEventCount;
  }
}

void ExtensionViewHost::switchViewType(const RenderModel &model) {
  std::visit(
      [](auto &v) {
        using T = std::decay_t<decltype(v)>;
        if constexpr (std::is_pointer_v<T>) delete v;
      },
      m_model);

  auto notify = [this](const QString &handler, const QJsonArray &args) { notifyExtension(handler, args); };

  if (std::holds_alternative<ListModel>(model)) {
    auto *m = new ExtensionListModel(notify, this);
    m->setScope(ViewScope(context(), this));
    watchDeferredActions(m->deferredActions());
    m_model = m;
    setSearchInteractive(true);
  } else if (std::holds_alternative<GridModel>(model)) {
    auto *m = new ExtensionGridModel(notify, this);
    m->setScope(ViewScope(context(), this));
    watchDeferredActions(m->deferredActions());
    m_model = m;
    setSearchInteractive(true);
  } else if (std::holds_alternative<RootDetailModel>(model)) {
    m_model = DetailState{};
    setSearchInteractive(false);
  } else if (std::holds_alternative<FormModel>(model)) {
    m_model = new ExtensionFormModel(notify, this);
    setSearchInteractive(false);
  }

  emit viewTypeChanged();
}

static std::optional<extension_render_tap::TapCommandContext> tapContextFor(const ExtensionViewHost &host) {
  auto *controller = host.command();
  if (!controller) return std::nullopt;

  auto *extCmd = dynamic_cast<const ExtensionCommand *>(&controller->info());
  if (!extCmd) return std::nullopt;

  auto *ctx = host.context();
  if (!ctx || !ctx->services) return std::nullopt;

  auto *rootManager = ctx->services->rootItemManager();
  if (!rootManager || !rootManager->isIndexedInRootSearch(extCmd->uniqueId())) return std::nullopt;

  extension_render_tap::TapCommandContext tap;
  tap.entrypointId = std::string{extCmd->uniqueId()};
  tap.commandTitle = extCmd->name().toStdString();
  tap.assetDir = extCmd->assetPath();

  if (auto iconUrl = extCmd->iconUrl(); iconUrl.type() != ImageURLType::Invalid) {
    auto icon = iconUrl.url().toString().toStdString();
    if (!icon.empty()) tap.icon = std::move(icon);
  }

  return tap;
}

void ExtensionViewHost::maybeTapList(const ListModel &model, const QString &currentSearchText) {
  if (!m_isRootView || model.isLoading || !currentSearchText.isEmpty() || m_dropdownModifiedByUser) return;

  auto tap = tapContextFor(*this);
  if (!tap) return;

  auto *ctx = context();
  if (!ctx || !ctx->services) return;
  auto *searchIndex = ctx->services->searchIndex();
  if (!searchIndex) return;

  auto req = extension_render_tap::buildListUpsertRequest(model, *tap, currentSearchText.toStdString(),
                                                          m_isRootView);
  if (!req) return;

  const auto fingerprint = extension_render_tap::fingerprintUpsertRequest(*req);
  if (m_lastTapFingerprint && *m_lastTapFingerprint == fingerprint) return;

  auto result = searchIndex->upsert(*req);
  if (!result) {
    qWarning() << "Extension render tap upsert failed:" << QString::fromStdString(result.error());
    return;
  }

  m_lastTapFingerprint = fingerprint;
}

void ExtensionViewHost::maybeTapGrid(const GridModel &model, const QString &currentSearchText) {
  if (!m_isRootView || model.isLoading || !currentSearchText.isEmpty() || m_dropdownModifiedByUser) return;

  auto tap = tapContextFor(*this);
  if (!tap) return;

  auto *ctx = context();
  if (!ctx || !ctx->services) return;
  auto *searchIndex = ctx->services->searchIndex();
  if (!searchIndex) return;

  auto req = extension_render_tap::buildGridUpsertRequest(model, *tap, currentSearchText.toStdString(),
                                                          m_isRootView);
  if (!req) return;

  const auto fingerprint = extension_render_tap::fingerprintUpsertRequest(*req);
  if (m_lastTapFingerprint && *m_lastTapFingerprint == fingerprint) return;

  auto result = searchIndex->upsert(*req);
  if (!result) {
    qWarning() << "Extension render tap upsert failed:" << QString::fromStdString(result.error());
    return;
  }

  m_lastTapFingerprint = fingerprint;
}

void ExtensionViewHost::renderList(const ListModel &model) {
  auto *list = activeModel<ExtensionListModel>();
  m_onSearchTextChange = model.onSearchTextChange;
  m_filtering = model.filtering;
  m_pagination = model.pagination;

  if (model.throttle != m_throttle) {
    m_throttle = model.throttle;
    m_searchDebounce->stop();
    m_searchDebounce->setInterval(m_throttle ? THROTTLE_DEBOUNCE_DURATION : std::chrono::milliseconds(0));
  }

  if (!model.navigationTitle.empty()) { setNavigationTitle(model.navigationTitle.c_str()); }
  if (!model.searchPlaceholderText.empty()) { setSearchPlaceholderText(model.searchPlaceholderText.c_str()); }
  if (model.searchText) { applyControlledSearchText(*model.searchText); }

  bool const wasLoading = m_isLoading;
  m_isLoading = model.isLoading;
  if (wasLoading != m_isLoading) {
    emit isLoadingChanged();
    emit suppressEmptyViewChanged();
  }
  setLoading(model.isLoading);

  if (model.searchBarAccessory) {
    auto *dropdown = std::get_if<DropdownModel>(&*model.searchBarAccessory);
    updateDropdown(dropdown);
  } else {
    updateDropdown(nullptr);
  }

  emit paginationChanged();

  if (model.dirty) {
    m_selectFirstOnReset = m_shouldResetSelection;
    emit selectFirstOnResetChanged();
    list->setExtensionData(model, m_shouldResetSelection);
    m_selectFirstOnReset = true;
    emit selectFirstOnResetChanged();
    m_shouldResetSelection = false;
  }

  maybeTapList(model, searchText());
}

void ExtensionViewHost::onLoadMore() {
  if (auto p = m_pagination; p && p->hasMore) {
    qDebug() << "Trying to load more data, send to " << p->onLoadMore.c_str();
    m_notify(p->onLoadMore.c_str(), {});
  }
}

void ExtensionViewHost::renderGrid(const GridModel &model) {
  auto *grid = activeModel<ExtensionGridModel>();
  m_onSearchTextChange = model.onSearchTextChange;
  m_filtering = model.filtering;
  m_pagination = model.pagination;

  if (model.throttle != m_throttle) {
    m_throttle = model.throttle;
    m_searchDebounce->stop();
    m_searchDebounce->setInterval(m_throttle ? THROTTLE_DEBOUNCE_DURATION : std::chrono::milliseconds(0));
  }

  if (!model.navigationTitle.empty()) { setNavigationTitle(model.navigationTitle.c_str()); }
  if (!model.searchPlaceholderText.empty()) { setSearchPlaceholderText(model.searchPlaceholderText.c_str()); }
  if (model.searchText) { applyControlledSearchText(*model.searchText); }

  bool const wasLoading = m_isLoading;
  m_isLoading = model.isLoading;
  if (wasLoading != m_isLoading) {
    emit isLoadingChanged();
    emit suppressEmptyViewChanged();
  }
  setLoading(model.isLoading);

  if (model.searchBarAccessory) {
    auto *dropdown = std::get_if<DropdownModel>(&*model.searchBarAccessory);
    updateDropdown(dropdown);
  } else {
    updateDropdown(nullptr);
  }

  emit paginationChanged();

  if (model.dirty) {
    grid->setExtensionData(model, m_shouldResetSelection);
    m_shouldResetSelection = false;
  }

  maybeTapGrid(model, searchText());
}

void ExtensionViewHost::textChanged(const QString &text) {
  if (m_settingSearchText) return;

  // counted per edit rather than per notification, so that a controlled search text rendered
  // while a throttled notification is still pending is recognized as stale.
  ++m_searchEventCount;

  bool const had = m_hasSearchText;
  m_hasSearchText = !text.isEmpty();
  if (had != m_hasSearchText) emit suppressEmptyViewChanged();

  if (m_throttle) {
    m_searchDebounce->start();
  } else {
    handleDebouncedSearch();
  }
}

void ExtensionViewHost::applyControlledSearchText(const EventCounted<std::string> &incoming) {
  QString value = QString::fromStdString(incoming.value);
  if (value == searchText()) return;

  if (incoming.eventCount < m_searchEventCount) return;

  m_settingSearchText = true;
  setSearchText(value);
  m_settingSearchText = false;
}

void ExtensionViewHost::handleDebouncedSearch() {
  auto text = searchText();

  if (auto *list = activeModel<ExtensionListModel>()) {
    list->setFilter(text);
  } else if (auto *grid = activeModel<ExtensionGridModel>()) {
    grid->setFilter(text);
  }

  if (m_onSearchTextChange) {
    m_shouldResetSelection = !m_filtering;
    notifyExtension(m_onSearchTextChange->c_str(), {text, static_cast<int>(m_searchEventCount)});
  }
}

static bool actsOnActionPanel(const QKeyEvent &event) {
  switch (event.key()) {
  case Qt::Key_Return:
  case Qt::Key_Enter:
    return true;
  case Qt::Key_Control:
  case Qt::Key_Shift:
  case Qt::Key_Alt:
  case Qt::Key_Meta:
    return false;
  default:
    return event.modifiers().testAnyFlags(Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier);
  }
}

void ExtensionViewHost::watchDeferredActions(const DeferredActionsLoader &loader) {
  connect(&loader, &DeferredActionsLoader::requested, this, &ExtensionViewHost::deferredRequested);
  connect(&loader, &DeferredActionsLoader::pendingChanged, this, &ExtensionViewHost::replayHeldKeys);
}

bool ExtensionViewHost::actionsPending() const {
  if (const auto *list = activeModel<ExtensionListModel>()) return list->deferredActions().pending();
  if (const auto *grid = activeModel<ExtensionGridModel>()) return grid->deferredActions().pending();
  return false;
}

// a press that acts on the action panel waits for the one of the selected item to be loaded
bool ExtensionViewHost::inputFilter(QKeyEvent *event) {
  if (actionsPending() && actsOnActionPanel(*event)) {
    m_heldKeys.emplace_back(event->clone());
    return true;
  }

  return ViewHostBase::inputFilter(event);
}

void ExtensionViewHost::replayHeldKeys() {
  if (actionsPending()) return;

  auto *window = QGuiApplication::focusWindow();
  for (const auto &key : std::exchange(m_heldKeys, {})) {
    if (window) QCoreApplication::sendEvent(window, key.get());
  }
}

void ExtensionViewHost::beforePop() {
  if (auto *list = activeModel<ExtensionListModel>()) {
    list->beforePop();
  } else if (auto *grid = activeModel<ExtensionGridModel>()) {
    grid->beforePop();
  }
}

QString ExtensionViewHost::viewType() const {
  if (activeModel<ExtensionListModel>()) return QStringLiteral("list");
  if (activeModel<ExtensionGridModel>()) return QStringLiteral("grid");
  if (activeModel<ExtensionFormModel>()) return QStringLiteral("form");
  if (std::holds_alternative<DetailState>(m_model)) return QStringLiteral("detail");
  return QStringLiteral("loading");
}

bool ExtensionViewHost::isExtLoading() const { return m_isLoading; }

QString ExtensionViewHost::detailMarkdown() const {
  auto *detail = std::get_if<DetailState>(&m_model);
  return detail ? detail->markdown : QString();
}

QVariantList ExtensionViewHost::detailMetadata() const {
  auto *detail = std::get_if<DetailState>(&m_model);
  return detail ? detail->metadata : QVariantList{};
}

void ExtensionViewHost::renderDetail(const RootDetailModel &model) {
  auto *detail = std::get_if<DetailState>(&m_model);

  bool const wasLoading = m_isLoading;
  m_isLoading = model.isLoading;
  if (wasLoading != m_isLoading) {
    emit isLoadingChanged();
    emit suppressEmptyViewChanged();
  }
  setLoading(model.isLoading);

  if (model.navigationTitle) { setNavigationTitle(QString::fromStdString(*model.navigationTitle)); }

  detail->markdown = QString::fromStdString(model.markdown);
  detail->metadata = model.metadata ? qml::metadataToVariantList(*model.metadata) : QVariantList{};
  emit detailContentChanged();

  detail->actions = model.actions;
  if (model.actions) {
    auto notify = [this](const QString &handler, const QJsonArray &args) { notifyExtension(handler, args); };
    setActions(
        ExtensionActionPanelBuilder::build(*model.actions, notify, ActionPanelState::ShortcutPreset::List));
  }
}

QString ExtensionViewHost::linkAccessoryText() const { return m_linkAccessoryText; }

QString ExtensionViewHost::linkAccessoryHref() const { return m_linkAccessoryHref; }

void ExtensionViewHost::renderForm(const FormModel &model) {
  auto *form = activeModel<ExtensionFormModel>();

  bool const wasLoading = m_isLoading;
  m_isLoading = model.isLoading;
  if (wasLoading != m_isLoading) {
    emit isLoadingChanged();
    emit suppressEmptyViewChanged();
  }
  setLoading(model.isLoading);

  if (model.navigationTitle) { setNavigationTitle(QString::fromStdString(*model.navigationTitle)); }

  form->setFormData(model);

  QString newLinkText, newLinkHref;
  if (model.searchBarAccessory) {
    if (auto *link = std::get_if<FormModel::LinkAccessoryModel>(&*model.searchBarAccessory)) {
      newLinkText = QString::fromStdString(link->text);
      newLinkHref = QString::fromStdString(link->target);
    }
  }
  if (newLinkText != m_linkAccessoryText || newLinkHref != m_linkAccessoryHref) {
    bool const hadAccessory = !m_linkAccessoryText.isEmpty();
    m_linkAccessoryText = newLinkText;
    m_linkAccessoryHref = newLinkHref;
    emit linkAccessoryChanged();
    if (hadAccessory != !m_linkAccessoryText.isEmpty()) { emit searchAccessoryUrlChanged(); }
  }

  m_formActions = model.actions;
  if (model.actions) {
    auto notify = [this](const QString &handler, const QJsonArray &args) { notifyExtension(handler, args); };
    auto submit = [this, form]() -> std::expected<QJsonObject, QString> { return form->submit(); };
    setActions(ExtensionActionPanelBuilder::build(*model.actions, notify,
                                                  ActionPanelState::ShortcutPreset::Form, submit));
  }
}

void ExtensionViewHost::updateDropdown(const DropdownModel *dropdown) {
  bool const hadDropdown = m_dropdownModel.rowCount() > 0;

  if (!dropdown) {
    if (hadDropdown) {
      m_dropdownModel.setSections({});
      m_dropdownCurrentItem.clear();
      m_dropdownPlaceholder.clear();
      m_dropdownOnChange.reset();
      m_initialDropdownValue.clear();
      m_dropdownModifiedByUser = false;
      emit dropdownChanged();
      emit searchAccessoryUrlChanged();
    }
    return;
  }

  m_dropdownOnChange = dropdown->onChange;
  m_dropdownPlaceholder = dropdown->placeholder ? QString::fromStdString(*dropdown->placeholder) : QString();

  if (dropdown->dirty) { m_dropdownModel.setSections(qml::convertDropdownChildren(dropdown->children)); }

  QString resolvedValue;
  if (dropdown->value) {
    resolvedValue = QString::fromStdString(*dropdown->value);
  } else if (!m_dropdownValue.isEmpty()) {
    resolvedValue = m_dropdownValue;
  } else if (dropdown->defaultValue) {
    resolvedValue = QString::fromStdString(*dropdown->defaultValue);
  } else {
    auto first = qml::firstDropdownItemValue(dropdown->children);
    if (first) resolvedValue = *first;
  }

  m_dropdownValue = resolvedValue;
  if (!hadDropdown && m_initialDropdownValue.isEmpty() && !resolvedValue.isEmpty()) {
    m_initialDropdownValue = resolvedValue;
  }

  auto newCurrentItem = m_dropdownModel.itemDataById(resolvedValue);
  m_dropdownCurrentItem = newCurrentItem.isEmpty() ? QVariant{} : QVariant(newCurrentItem);

  emit dropdownChanged();
  if (hadDropdown != (m_dropdownModel.rowCount() > 0)) { emit searchAccessoryUrlChanged(); }

  if (!hadDropdown && !resolvedValue.isEmpty() && m_dropdownOnChange) {
    notifyExtension(QString::fromStdString(*m_dropdownOnChange), {resolvedValue});
  }
}

void ExtensionViewHost::setDropdownValue(const QString &value) {
  m_dropdownValue = value;
  m_dropdownModifiedByUser = !m_initialDropdownValue.isEmpty() && value != m_initialDropdownValue;

  auto item = m_dropdownModel.itemDataById(value);
  if (item.isEmpty()) return;

  m_dropdownCurrentItem = item;
  emit dropdownChanged();
  if (m_dropdownOnChange) { notifyExtension(QString::fromStdString(*m_dropdownOnChange), {value}); }
}

void ExtensionViewHost::notifyExtension(const QString &handler, const QJsonArray &args) {
  m_notify(handler, args);
}
