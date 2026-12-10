#pragma once
#include <span>
#include "command/argument.hpp"
#include "fuzzy/fuzzy-searchable.hpp"
#include "command/command-types.hpp"
#include "config/config.hpp"
#include "common/entrypoint.hpp"
#include "navigation-controller.hpp"
#include "services/local-storage/local-storage-service.hpp"
#include "services/local-storage/scoped-local-storage.hpp"
#include "services/root-item-manager/search-history.hpp"
#include "services/root-item-manager/visit-tracker.hpp"
#include "ui/image/url.hpp"
#include "command/preference.hpp"
#include "command/settings-page.hpp"
#include "services/ai/tool-contribution.hpp"
#include "ui/views/list-accessory.hpp"
#include <cstdint>
#include <qdnslookup.h>
#include <qlogging.h>
#include <qmimedata.h>
#include <qnamespace.h>
#include <qobject.h>
#include <qobjectdefs.h>
#include <qstring.h>
#include <qhash.h>
#include <qtmetamacros.h>

struct RootItemMetadata;
class ExtensionRootProvider;

struct RootItemPrefixSearchOptions {
  bool includeDisabled = false;
  bool includeFavorites = true;
  bool prioritizeAliased = true;
  std::optional<std::string> providerId;
};

class RootItem {
public:
  virtual ~RootItem() = default;

  virtual EntrypointId uniqueId() const = 0;

  /**
   * If true, the 'space' key can be used to activate the item in the root search
   * if the alias starts with the current search text.
   */
  virtual bool supportsAliasSpaceShortcut() const { return false; }

  /**
   * The name of the item as it will be shown in the root menu.
   * This name is indexed by splitting it in multiple tokens at
   * word boundaries (assuming latin text).
   *
   * Note that camel case names are indexed as multiple tokens and not a single word.
   */
  virtual QString title() const = 0;

  virtual ImageURL iconUrl() const = 0;

  virtual bool isDraggable() const { return false; }
  virtual std::unique_ptr<QMimeData> dragMimeData() const { return {}; }

  /**
   * Whether the item can be selected as a fallback command or not
   */
  virtual bool isSuitableForFallback() const { return false; }

  /**
   * What type of item this is. For instance an application will return
   * "Application". This is used in the settings view.
   */
  virtual QString typeDisplayName() const = 0;

  /**
   * An optional list of arguments to be filled in before launching the command.
   * For each argument, a small input field appears next to the search query.
   * Arguments can either be marked as required or optional.
   * The primary action defined for the item will only activate if all the required
   * arguments have been provided.
   */
  virtual ArgumentList arguments() const { return {}; };

  /**
   * An optional list of preferences that can be set in the settings to
   * customize the behaviour of this item.
   */
  virtual PreferenceList preferences() const { return {}; }

  virtual double baseScoreWeight() const { return 1; }

  /**
   * An optional subtitle shown to the left of the `displayName`.
   * Indexed the same as the `displayName`.
   */
  virtual QString subtitle() const { return {}; }

  /**
   * A list of accessories that are shown to the right of
   * the list item.
   */
  virtual AccessoryList accessories() const { return {}; }

  /**
   * List of item-specific actions to display in the action pannel
   * when selected. The first action returned will become the default
   * action.
   */
  virtual std::unique_ptr<ActionPanelState> newActionPanel(ApplicationContext *ctx,
                                                           const RootItemMetadata &metadata) const {
    return {};
  }

  /**
   * Action panel shown when this item is used as a fallback command.
   */
  virtual std::unique_ptr<ActionPanelState> fallbackActionPanel(ApplicationContext *ctx,
                                                                const RootItemMetadata &metadata) const {
    return {};
  }

  virtual bool isDefaultDisabled() const { return false; }

  /**
   * Additional strings that will be indexed and prefix searchable.
   */
  virtual std::vector<QString> keywords() const { return {}; }

  /**
   * Untranslated version of the title, if it differs from the displayed one.
   * Scored with the same weight as the title so that localized items stay searchable in English.
   */
  virtual std::optional<QString> unlocalizedTitle() const { return std::nullopt; }

  virtual void preferenceValuesChanged(const PreferenceValues &values) const {}

  virtual QString settingsDescription() const { return {}; }
  virtual std::vector<std::pair<QString, QString>> settingsMetadata() const { return {}; }

  /**
   * Whether the itme should be marked as currently active. All this does is add a small dot as an
   * right below the icon.
   * This is typically used by apps that currently have active windows opened.
   */
  virtual bool isActive() const { return false; }
};

class RootProvider : public QObject {
  Q_OBJECT

signals:
  void itemsChanged() const;
  void itemRemoved(const QString &id) const;

public:
  enum Type : std::uint8_t {
    ExtensionProvider, // a collection of commands
    GroupProvider,     // a collection of other things
  };

  RootProvider() = default;
  ~RootProvider() override = default;

  /**
   * A provider flagged as transient will not list its items in the settings window
   * because the items are considered to be volatile by nature.
   * This applies to windows, browser tabs...
   */
  virtual bool isTransient() const { return false; }

  virtual QString uniqueId() const = 0;
  virtual QString displayName() const = 0;
  virtual QString description() const { return {}; }
  virtual ImageURL icon() const = 0;
  virtual Type type() const = 0;

  QString typeAsString() {
    switch (type()) {
    case ExtensionProvider:
      return "Extension";
    case GroupProvider:
      return "Group";
    default:
      return "Unknown";
    }
  }

  bool isExtension() const { return type() == Type::ExtensionProvider; }
  bool isGroup() const { return type() == Type::GroupProvider; }

  /**
   * Called when the provider preferences are changed.
   */
  virtual void preferencesChanged(const PreferenceValues &preferences) {}

  virtual void itemPreferencesChanged(const QString &itemId, const PreferenceValues &preferences) {}

  // Called the first time the root provider is loaded by the root item manager, right after the first
  // `preferencesChanged` call.
  virtual void initialized(const PreferenceValues &preference) {}

  virtual std::vector<std::shared_ptr<RootItem>> loadItems() const = 0;
  virtual PreferenceList preferences() const { return {}; }
  virtual std::vector<SettingsPage> settingsPages() const { return {}; }
  virtual std::vector<AI::ToolContribution> tools() const { return {}; }

  virtual QString toolNamespace() const { return uniqueId(); }
};

struct RootItemMetadata {
  int visitCount = 0;
  bool enabled = true;
  std::optional<std::size_t> favoriteIdx;
  bool fallback = false;
  std::optional<std::uint64_t> lastVisitedAt;
  std::optional<std::string> alias;
  std::optional<std::string> shortcut;
  std::string providerId;
  std::shared_ptr<RootItem> item;
};

class RootItemManager : public QObject {
  Q_OBJECT

signals:
  void itemsChanged() const;
  // a preference of the provider, or of one of its entrypoints, tools or widgets, was saved
  void preferenceValuesSaved(const std::string &providerId) const;
  void itemRankingReset(const EntrypointId &id) const;
  void itemFavoriteChanged(const EntrypointId &id, bool favorite) const;
  void favoriteOrderChanged(const EntrypointId &id) const;
  void fallbackEnabled(const EntrypointId &id) const;
  void fallbackOrderChanged(const EntrypointId &id) const;
  void fallbackDisabled(const EntrypointId &id) const;

  /**
   * Some item metadata changed.
   */
  void metadataChanged() const;

  // An item subtitle was modified, which means a refresh of the widget may be
  // required to pick up on the change.
  void subtitleChanged() const;

public:
  using ItemPtr = std::shared_ptr<RootItem>;
  using ItemList = std::vector<ItemPtr>;

  struct SearchableRootItem {
    std::shared_ptr<RootItem> item;
    std::string title;
    std::string unlocalizedTitle;
    std::string subtitle;
    std::vector<std::string> keywords;
    RootItemMetadata *meta = nullptr;

    double frecency() const;
    double fuzzyScore(const fuzzy::Query &query) const;
  };

  struct ScoredItem {
    RootItemMetadata *meta = nullptr;
    double score = 0;
    // we return the shared ptr so that callers can keep a ref to it if needed,
    // but we don't want to increment the ref count as part of the search process.
    std::reference_wrapper<ItemPtr> item;
  };

  // A provider together with the items that matched a query, used by views that
  // present results grouped under their provider (e.g. the settings sidebar).
  struct ProviderSearchItem {
    ItemPtr item;
    bool enabled = true;
  };
  struct ProviderSearchGroup {
    RootProvider *provider = nullptr;
    double score = 0;
    std::vector<ProviderSearchItem> items;
  };

  RootItemManager(config::Manager &config, LocalStorageService &storage);

  RootProvider *findProviderById(const QString &id) const;
  bool setProviderPreferenceValues(const QString &id, const PreferenceValues &preferences);

  bool setItemEnabled(const EntrypointId &id, bool value);
  bool setItemPreferenceValues(const EntrypointId &id, const PreferenceValues &preferences);

  void setPreferenceValues(const EntrypointId &id, const PreferenceValues &preferences);

  bool setAlias(const EntrypointId &id, std::string_view alias);
  bool setShortcut(const EntrypointId &id, std::string_view shortcut);

  PreferenceValues getProviderPreferenceValues(const QString &id) const;
  PreferenceValues getItemPreferenceValues(const EntrypointId &id) const;
  PreferenceValues getToolPreferenceValues(const EntrypointId &id,
                                           std::span<const Preference> preferences) const;
  bool setToolPreferenceValues(const EntrypointId &id, std::span<const Preference> preferences,
                               const PreferenceValues &values);
  PreferenceValues getWidgetPreferenceValues(const EntrypointId &id,
                                             std::span<const Preference> preferences) const;
  bool setWidgetPreferenceValues(const EntrypointId &id, std::span<const Preference> preferences,
                                 const PreferenceValues &values);

  /**
   * Merge the item preferences with the provider preferences.
   */
  std::vector<Preference> getMergedItemPreferences(const EntrypointId &id) const;
  PreferenceValues getPreferenceValues(const EntrypointId &id) const;
  RootItemMetadata itemMetadata(const EntrypointId &id) const;
  bool isFallback(const EntrypointId &id) const;
  bool disableFallback(const EntrypointId &id);
  bool moveFallbackDown(const EntrypointId &id);
  bool moveFallbackUp(const EntrypointId &id);
  bool enableFallback(const EntrypointId &id);
  std::vector<std::shared_ptr<RootItem>> queryFavorites(std::optional<int> limit = {});
  bool moveFavoriteDown(const EntrypointId &id);
  bool moveFavoriteUp(const EntrypointId &id);
  bool resetRanking(const EntrypointId &id);
  bool registerVisit(const EntrypointId &id);
  SearchHistory &searchHistory() { return m_searchHistory; }
  bool setItemAsFavorite(const EntrypointId &item, bool value = true);
  bool setProviderEnabled(const QString &providerId, bool value);
  bool disableItem(const EntrypointId &id);
  bool enableItem(const EntrypointId &id);
  std::size_t favoriteCount() const;

  std::vector<RootProvider *> providers() const;
  std::vector<ExtensionRootProvider *> extensions() const;

  void updateIndex();

  /**
   * DESTRUCTIVE!
   * This will unload the provider AND wipe persisted data such as aliases, preferences, etc...
   */
  void uninstallProvider(const QString &id);

  /**
   * Unload provider from the tracked list of providers.
   * You need to call reloadProviders() once you are done making changes in order
   * to cleanup the old items from the index.
   */
  void unloadProvider(const QString &id);

  void loadProvider(std::unique_ptr<RootProvider> provider);

  RootProvider *provider(std::string_view id) const;
  std::vector<SearchableRootItem> allItems() const { return m_items; }
  std::vector<std::shared_ptr<RootItem>> fallbackItems() const;

  /**
   * Fuzzy search across all available root items, if option to include explicitly disabled items
   * as part of the results.
   */
  void search(const QString &query, std::vector<ScoredItem> &results,
              const RootItemPrefixSearchOptions &opts = {});
  std::vector<ScoredItem> search(const QString &query, const RootItemPrefixSearchOptions &opts = {});

  /**
   * Like search(), but grouped by provider: an item also matches when its
   * provider's name does, so a provider name lists all its commands.
   */
  std::vector<ProviderSearchGroup> searchGroupedByProvider(const QString &query,
                                                           const RootItemPrefixSearchOptions &opts = {});

  RootItem *findItemById(const EntrypointId &id) const;
  bool pruneProvider(const QString &id);

private:
  static QString getEntrypointSecretPreferenceKey(const EntrypointId &id, const QString &prefName);

  template <auto Member>
  PreferenceValues getScopedPreferenceValues(const EntrypointId &id,
                                             std::span<const Preference> preferences) const;
  template <auto Member>
  bool setScopedPreferenceValues(const EntrypointId &id, std::span<const Preference> preferences,
                                 const PreferenceValues &values);
  void setEntrypointSecretPreference(const EntrypointId &id, const QString &prefName,
                                     const glz::generic &value);
  glz::generic getEntrypointSecretPreference(const EntrypointId &entrypoint, const QString &prefName) const;
  glz::generic getProviderSecretPreference(const QString &providerId, const QString &prefName) const;
  void setProviderSecretPreference(const QString &id, const QString &prefName, const glz::generic &value);

  ScopedLocalStorage getProviderSecretStorage(const QString &providerId) const;

  void mergeConfigWithMetadata(const config::ConfigValue &cfg);
  void syncPreferences();
  void syncProviderPreferences(RootProvider &provider);
  void syncItemPreferences(const RootItem &item);
  PreferenceValues dispatchProviderPreferences(RootProvider &provider);
  static bool samePreferences(const PreferenceValues &a, const PreferenceValues &b);

  std::vector<std::shared_ptr<RootItem>>
  getFromSerializedEntrypointIds(std::span<const std::string> ids) const;

  std::unordered_map<EntrypointId, RootItemMetadata> m_metadata;
  std::unordered_map<std::string, PreferenceValues> m_dispatchedProviderPreferences;
  std::unordered_map<EntrypointId, PreferenceValues> m_dispatchedItemPreferences;
  std::vector<std::unique_ptr<RootProvider>> m_providers;
  config::Manager &m_cfg;
  LocalStorageService &m_storage;
  std::vector<SearchableRootItem> m_items;
  VisitTracker m_visitTracker;
  SearchHistory m_searchHistory;
};
