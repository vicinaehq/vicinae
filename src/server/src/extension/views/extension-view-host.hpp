#pragma once
#include <QtQml/qqmlregistration.h>
#include "ui/quick/completion-model.hpp"
#include "extension/model/model-parser.hpp"
#include "extension/model/pagination-model.hpp"
#include "extension/extension-action-panel-builder.hpp"
#include "ui/views/bridge-view.hpp"
#include "extension/views/extension-form-model.hpp"
#include "extension/views/extension-grid-model.hpp"
#include "extension/views/extension-list-model.hpp"
#include <QKeyEvent>
#include <QTimer>
#include <cstdint>
#include <memory>
#include <optional>
#include <qtmetamacros.h>
#include <string>
#include <variant>
#include <vector>

class ExtensionViewHost : public ViewHostBase {
  Q_OBJECT
  QML_NAMED_ELEMENT(ExtensionViewHost)
  QML_UNCREATABLE("")
  Q_PROPERTY(QString viewType READ viewType NOTIFY viewTypeChanged)
  Q_PROPERTY(ExtensionListModel *listContent READ listContent NOTIFY viewTypeChanged)
  Q_PROPERTY(ExtensionGridModel *gridContent READ gridContent NOTIFY viewTypeChanged)
  Q_PROPERTY(ExtensionFormModel *formContent READ formContent NOTIFY viewTypeChanged)
  Q_PROPERTY(bool isExtLoading READ isExtLoading NOTIFY isLoadingChanged)
  Q_PROPERTY(bool selectFirstOnReset READ selectFirstOnReset NOTIFY selectFirstOnResetChanged)
  Q_PROPERTY(QString detailMarkdown READ detailMarkdown NOTIFY detailContentChanged)
  Q_PROPERTY(QVariantList detailMetadata READ detailMetadata NOTIFY detailContentChanged)
  Q_PROPERTY(bool suppressEmptyView READ suppressEmptyView NOTIFY suppressEmptyViewChanged)
  Q_PROPERTY(QString linkAccessoryText READ linkAccessoryText NOTIFY linkAccessoryChanged)
  Q_PROPERTY(QString linkAccessoryHref READ linkAccessoryHref NOTIFY linkAccessoryChanged)
  Q_PROPERTY(CompletionModel *dropdownModel READ dropdownModel CONSTANT)
  Q_PROPERTY(QVariant dropdownCurrentItem READ dropdownCurrentItem NOTIFY dropdownChanged)
  Q_PROPERTY(QString dropdownPlaceholder READ dropdownPlaceholder NOTIFY dropdownChanged)
  Q_PROPERTY(bool hasMorePages READ hasMorePages NOTIFY paginationChanged)

public:
  explicit ExtensionViewHost(ExtensionActionPanelBuilder::NotifyFn notify, QObject *parent = nullptr);

  QUrl qmlComponentUrl() const override;
  QUrl qmlSearchAccessoryUrl() const override;
  QVariantMap qmlProperties() override;
  void loadInitialData() override;
  void onReactivated() override;

  void render(const RenderModel &model);
  void setIsRootView(bool isRootView) { m_isRootView = isRootView; }
  bool isRootView() const { return m_isRootView; }
  void setActions(std::unique_ptr<ActionPanelState> actions) override;

  void textChanged(const QString &text) override;
  bool inputFilter(QKeyEvent *event) override;
  void beforePop() override;

  QString viewType() const;
  ExtensionListModel *listContent() const { return activeModel<ExtensionListModel>(); }
  SectionListModel *listModel() const override { return listContent(); }
  ExtensionGridModel *gridContent() const { return activeModel<ExtensionGridModel>(); }
  ExtensionFormModel *formContent() const { return activeModel<ExtensionFormModel>(); }
  bool isExtLoading() const;
  bool selectFirstOnReset() const { return m_selectFirstOnReset; }
  QString detailMarkdown() const;
  QVariantList detailMetadata() const;
  bool suppressEmptyView() const { return m_isLoading && !m_hasSearchText; }
  QString linkAccessoryText() const;
  QString linkAccessoryHref() const;
  CompletionModel *dropdownModel() { return &m_dropdownModel; }
  QVariant dropdownCurrentItem() const { return m_dropdownCurrentItem; }
  QString dropdownPlaceholder() const { return m_dropdownPlaceholder; }

  bool hasMorePages() const {
    return m_pagination.transform([](auto &&p) { return p.hasMore; }).value_or(false);
  }

  Q_INVOKABLE void setDropdownValue(const QString &value);
  Q_INVOKABLE void onLoadMore();

signals:
  void deferredRequested(const std::vector<std::string> &mount, const std::vector<std::string> &release);
  void selectFirstOnResetChanged();
  void viewTypeChanged();
  void isLoadingChanged();
  void detailContentChanged();
  void suppressEmptyViewChanged();
  void linkAccessoryChanged();
  void dropdownChanged();
  void paginationChanged();

private:
  struct DetailState {
    QString markdown;
    QVariantList metadata;
    std::optional<ActionPannelModel> actions;
  };

  using ViewModel = std::variant<std::monostate, ExtensionListModel *, ExtensionGridModel *,
                                 ExtensionFormModel *, DetailState>;

  void switchViewType(const RenderModel &model);
  void renderList(const ListModel &model);
  void renderGrid(const GridModel &model);
  void renderDetail(const RootDetailModel &model);
  void renderForm(const FormModel &model);
  void notifyExtension(const QString &handler, const QJsonArray &args);
  void handleDebouncedSearch();
  void updateDropdown(const DropdownModel *dropdown);
  void applyControlledSearchText(const EventCounted<std::string> &incoming);
  void watchDeferredActions(const DeferredActionsLoader &loader);
  void maybeTapList(const ListModel &model, const QString &currentSearchText);
  void maybeTapGrid(const GridModel &model, const QString &currentSearchText);
  bool actionsPending() const;
  void replayHeldKeys();

  template <typename T> T *activeModel() const {
    auto p = std::get_if<T *>(&m_model);
    return p ? *p : nullptr;
  }

  ExtensionActionPanelBuilder::NotifyFn m_notify;
  ViewModel m_model;
  int m_renderIndex = -1;
  QTimer *m_searchDebounce;
  bool m_isLoading = true;
  bool m_hasSearchText = false;
  bool m_firstRender = true;

  bool m_throttle = false;
  bool m_filtering = false;
  bool m_settingSearchText = false;
  uint32_t m_searchEventCount = 0;
  std::optional<std::string> m_onSearchTextChange;
  bool m_shouldResetSelection = false;
  bool m_selectFirstOnReset = true;

  std::optional<ActionPannelModel> m_formActions;
  QString m_linkAccessoryText;
  QString m_linkAccessoryHref;

  CompletionModel m_dropdownModel{this};
  QVariant m_dropdownCurrentItem;
  QString m_dropdownValue;
  QString m_initialDropdownValue;
  bool m_dropdownModifiedByUser = false;
  QString m_dropdownPlaceholder;
  std::optional<std::string> m_dropdownOnChange;
  std::optional<PaginationModel> m_pagination;
  bool m_isRootView = false;
  std::optional<std::uint64_t> m_lastTapFingerprint;
  // presses that act on the action panel, received while the panel of the selected item was loading
  std::vector<std::unique_ptr<QKeyEvent>> m_heldKeys;
};
