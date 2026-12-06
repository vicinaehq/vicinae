#pragma once
#include <string>
#include <vector>
#include "ui/views/fuzzy-section.hpp"
#include "fuzzy/fuzzy-searchable.hpp"
#include "services/extension-store/vicinae-store.hpp"
#include "ui/views/section-list-model.hpp"
#include "builtins/vicinae/vicinae-store-model.hpp"
#include "ui/image/url.hpp"
#include <QFutureWatcher>

class ExtensionRegistry;

struct VicinaeStoreEntry {
  VicinaeStore::Extension extension;
  bool installed = false;
};

template <> struct fuzzy::FuzzySearchable<VicinaeStoreEntry> {
  static fuzzy::Match score(const VicinaeStoreEntry &entry, const fuzzy::Query &query) {
    auto title = entry.extension.title.toStdString();
    auto author = entry.extension.author.name.toStdString();
    auto desc = entry.extension.description.toStdString();
    return fuzzy::scoreWeighted({{title, 1.0}, {author, 0.5}, {desc, 0.3}}, query);
  }
};

class VicinaeStoreSection : public FuzzySection<VicinaeStoreEntry> {
public:
  enum ExtraRole {
    DownloadCount = 100,
    AuthorAvatar,
    IsInstalled,
    CompatTierRole,
  };

  void setEntries(const std::vector<VicinaeStore::Extension> &extensions, ExtensionRegistry *registry,
                  const QString &sectionName);

  QString sectionName() const override { return m_sectionName; }

  QVariant customData(int i, int role) const override;
  QHash<int, QByteArray> customRoleNames() const override {
    return {{DownloadCount, "downloadCount"},
            {AuthorAvatar, "authorAvatar"},
            {IsInstalled, "isInstalled"},
            {CompatTierRole, "compatTier"}};
  }

protected:
  QString displayTitle(const VicinaeStoreEntry &entry) const override;
  QString displaySubtitle(const VicinaeStoreEntry &entry) const override;
  std::optional<ImageURL> displayIcon(const VicinaeStoreEntry &entry) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const VicinaeStoreEntry &entry) const override;

private:
  QString m_sectionName;
};

class VicinaeStoreModel : public SectionListModel {
  Q_OBJECT
  QML_ELEMENT

public:
  VicinaeStoreModel();

  void setFilter(const QString &text) override;

protected:
  void onAttached() override;

private:
  void fetchExtensions();
  void handleFinished();
  void refresh();

  VicinaeStoreSection m_section;
  VicinaeStoreService *m_store = nullptr;
  QFutureWatcher<VicinaeStore::ListResult> m_watcher;
};
