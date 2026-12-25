#pragma once
#include "ui/views/section-source.hpp"
#include "services/app-service/abstract-app-db.hpp"
#include "services/calculator-service/abstract-calculator-backend.hpp"
#include "services/files-service/abstract-file-indexer.hpp"
#include "services/root-item-manager/root-item-manager.hpp"
#include "services/search-index/search-index-types.hpp"
#include "services/update/update-service.hpp"
#include "utils/color.hpp"
#include <QCoreApplication>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class AppService;
class NewsService;
struct NewsItem;

enum RootSearchRole {
  Alias = Qt::UserRole + 50,
  AccessoryText,
  AccessoryColor,
  IsCalculator,
  CalcQuestion,
  CalcQuestionUnit,
  CalcAnswer,
  CalcAnswerUnit,
  IsFile,
  IsColor,
  ColorValue,
  ColorNotation,
};

struct OwnedResult {
  std::shared_ptr<RootItem> item;
  RootItemMetadata meta;
};

struct LinkItem {
  std::shared_ptr<AbstractApplication> app;
  QString url;
};

namespace root_search {

const QHash<int, QByteArray> &customRoleNames();
const QHash<int, QVariant> &customRoleDefaults();
QString resolveAccessoryColor(const std::optional<ColorLike> &color);

} // namespace root_search

class RootItemSection : public SectionSource {
public:
  virtual const RootItem *rootItem(int i) const = 0;

  bool isActive(int i) const override {
    const auto *item = rootItem(i);
    return item && item->isActive();
  }

  bool isDraggable(int i) const override {
    const auto *item = rootItem(i);
    return item && item->isDraggable();
  }

  std::unique_ptr<QMimeData> dragMimeData(int i) const override {
    const auto *item = rootItem(i);
    return item ? item->dragMimeData() : nullptr;
  }
};

class RootLinkSection : public SectionSource {
  Q_DECLARE_TR_FUNCTIONS(RootLinkSection)
public:
  QString sectionName() const override { return tr("Link"); }
  int count() const override { return m_link ? 1 : 0; }
  QString itemId(int) const override;
  QString itemTitle(int) const override;
  std::optional<ImageURL> itemIcon(int) const override;
  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  bool isDraggable(int) const override { return m_link.has_value(); }
  std::unique_ptr<QMimeData> dragMimeData(int) const override;
  std::unique_ptr<ActionPanelState> actionPanel(int) const override;

  void setLink(std::optional<LinkItem> link) { m_link = std::move(link); }
  const std::optional<LinkItem> &link() const { return m_link; }

private:
  std::optional<LinkItem> m_link;
};

class RootCalculatorSection : public SectionSource, QObject {
public:
  QString sectionName() const override {
    return QCoreApplication::translate("RootCalculatorSection", "Calculator");
  }
  int count() const override { return m_result ? 1 : 0; }
  QString itemId(int) const override;
  QString itemTitle(int) const override;
  std::optional<ImageURL> itemIcon(int) const override;
  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  std::unique_ptr<ActionPanelState> actionPanel(int) const override;

  void setResult(std::optional<AbstractCalculatorBackend::CalculatorResult> r) { m_result = std::move(r); }
  const auto &result() const { return m_result; }

private:
  std::optional<AbstractCalculatorBackend::CalculatorResult> m_result;
};

struct ColorResult {
  QString input;
  color::Parsed parsed;
};

class RootColorSection : public SectionSource {
  Q_DECLARE_TR_FUNCTIONS(RootColorSection)
public:
  QString sectionName() const override { return tr("Color"); }
  int count() const override { return m_result ? 1 : 0; }
  QString itemId(int) const override;
  QString itemTitle(int) const override;
  std::optional<ImageURL> itemIcon(int) const override;
  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  std::unique_ptr<ActionPanelState> actionPanel(int) const override;

  void setResult(std::optional<ColorResult> result);

private:
  std::optional<ColorResult> m_result;
};

class RootUpdateSection : public SectionSource {
  Q_DECLARE_TR_FUNCTIONS(RootUpdateSection)
public:
  explicit RootUpdateSection(UpdateService *updates) : m_updates(updates) {}

  QString sectionName() const override { return tr("Update"); }
  int count() const override { return m_update ? 1 : 0; }
  QString itemId(int) const override;
  QString itemTitle(int) const override;
  QString itemSubtitle(int) const override;
  std::optional<ImageURL> itemIcon(int) const override;
  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  std::unique_ptr<ActionPanelState> actionPanel(int) const override;

  void setUpdate(std::optional<UpdateService::AvailableUpdate> update) { m_update = std::move(update); }

private:
  UpdateService *m_updates;
  std::optional<UpdateService::AvailableUpdate> m_update;
};

class RootNewsSection : public SectionSource {
public:
  QString sectionName() const override {
    return QCoreApplication::translate("RootNewsSection", "What's New");
  }
  int count() const override { return static_cast<int>(m_items.size()); }
  QString itemId(int i) const override;
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

  void setItems(std::vector<const NewsItem *> items) { m_items = std::move(items); }

private:
  std::vector<const NewsItem *> m_items;
};

class RootFavoritesSection : public RootItemSection {
public:
  explicit RootFavoritesSection(RootItemManager *mgr) : m_manager(mgr) {}

  QString sectionName() const override {
    return QCoreApplication::translate("RootFavoritesSection", "Favorites");
  }
  int count() const override { return static_cast<int>(m_items.size()); }
  QString itemId(int i) const override;
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  QVariant customData(int i, int role) const override;
  Keyboard::Shortcut itemShortcut(int i) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

  void setItems(std::vector<std::shared_ptr<RootItem>> items) { m_items = std::move(items); }
  const RootItem *rootItem(int i) const override;

private:
  RootItemManager *m_manager;
  std::vector<std::shared_ptr<RootItem>> m_items;
};

class RootResultsSection : public RootItemSection {
  Q_DECLARE_TR_FUNCTIONS(RootResultsSection)
public:
  explicit RootResultsSection(RootItemManager *mgr) : m_manager(mgr) {}

  QString sectionName() const override;
  int count() const override { return static_cast<int>(m_items.size()); }
  QString itemId(int i) const override;
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  QVariant customData(int i, int role) const override;
  Keyboard::Shortcut itemShortcut(int i) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

  void setItems(std::vector<OwnedResult> items) { m_items = std::move(items); }
  void setQueryEmpty(bool empty) { m_queryEmpty = empty; }
  const RootItem *rootItem(int i) const override;

private:
  RootItemManager *m_manager;
  std::vector<OwnedResult> m_items;
  bool m_queryEmpty = true;
};

class RootIndexSection : public SectionSource {
  Q_DECLARE_TR_FUNCTIONS(RootIndexSection)
public:
  QString sectionName() const override { return tr("Indexed"); }
  int count() const override { return static_cast<int>(m_items.size()); }
  QString itemId(int i) const override;
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

  void setItems(std::vector<search_index::IndexedItem> items) { m_items = std::move(items); }

private:
  std::vector<search_index::IndexedItem> m_items;
};

class RootFilesSection : public SectionSource {
public:
  explicit RootFilesSection(AppService *appDb) : m_appDb(appDb) {}

  QString sectionName() const override { return QCoreApplication::translate("RootFilesSection", "Files"); }
  int count() const override { return static_cast<int>(m_files.size()); }
  QString itemId(int i) const override;
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  bool isDraggable(int i) const override { return i >= 0 && std::cmp_less(i, m_files.size()); }
  std::unique_ptr<QMimeData> dragMimeData(int i) const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

  void setFiles(std::vector<IndexerFileResult> files) { m_files = std::move(files); }

private:
  AppService *m_appDb;
  std::vector<IndexerFileResult> m_files;
};

class RootFallbackSection : public RootItemSection {
public:
  explicit RootFallbackSection(RootItemManager *mgr) : m_manager(mgr) {}

  QString sectionName() const override;
  int count() const override { return static_cast<int>(m_items.size()); }
  QString itemId(int i) const override;
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

  void setItems(std::vector<std::shared_ptr<RootItem>> items) { m_items = std::move(items); }
  void setQuery(std::string query) { m_query = std::move(query); }
  const RootItem *rootItem(int i) const override;

private:
  RootItemManager *m_manager;
  std::vector<std::shared_ptr<RootItem>> m_items;
  std::string m_query;
};
