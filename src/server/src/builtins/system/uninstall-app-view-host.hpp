#pragma once
#include "services/app-service/abstract-app-db.hpp"
#include "ui/views/fuzzy-section.hpp"
#include "ui/views/list-view-host.hpp"
#include <QCoreApplication>
#include <QFutureWatcher>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

struct UninstallItem {
  std::filesystem::path path;
  std::optional<std::uint64_t> size;
  bool selected = true;
  bool isApp = false;
};

template <> struct fuzzy::FuzzySearchable<UninstallItem> {
  static fuzzy::Match score(const UninstallItem &item, const fuzzy::Query &query) {
    return fuzzy::scoreWeighted(
        {{item.path.filename().string(), 1.0}, {item.path.parent_path().string(), 0.3}}, query);
  }
};

class UninstallAppViewHost;

class UninstallItemsSection : public FuzzySection<UninstallItem> {
  Q_DECLARE_TR_FUNCTIONS(UninstallItemsSection)

public:
  explicit UninstallItemsSection(UninstallAppViewHost &host) : m_host(host) {}

  QString sectionName() const override;

  void setSize(std::size_t index, std::uint64_t size);
  void toggle(const std::filesystem::path &path);
  std::vector<std::filesystem::path> selectedData() const;
  const std::vector<UninstallItem> &items() const { return m_items; }

protected:
  QString displayId(const UninstallItem &item) const override;
  QString displayTitle(const UninstallItem &item) const override;
  QString displaySubtitle(const UninstallItem &item) const override;
  std::optional<ImageURL> displayIcon(const UninstallItem &item) const override;
  AccessoryList displayAccessories(const UninstallItem &item) const override;
  std::unique_ptr<ActionPanelState> buildActionPanel(const UninstallItem &item) const override;

private:
  UninstallAppViewHost &m_host;
};

class UninstallAppViewHost : public ListViewHost {
  Q_OBJECT

public:
  explicit UninstallAppViewHost(std::shared_ptr<AbstractApplication> app);
  ~UninstallAppViewHost() override;

  void initialize() override;
  void loadInitialData() override;
  QString initialNavigationTitle() const override;
  ImageURL initialNavigationIcon() const override;

  void toggle(const std::filesystem::path &path);
  void uninstall();

private:
  void setData(std::vector<std::filesystem::path> data);

  std::shared_ptr<AbstractApplication> m_app;
  UninstallItemsSection m_section{*this};
  QFutureWatcher<std::vector<std::filesystem::path>> m_discovery;
  QFutureWatcher<std::pair<std::size_t, std::uint64_t>> m_sizes;
};
