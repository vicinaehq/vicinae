#pragma once
#include "builtins/root/root-search-sources.hpp"
#include "ui/views/section-list-model.hpp"
#include "services/calculator-service/abstract-calculator-backend.hpp"
#include "services/files-service/abstract-file-indexer.hpp"
#include <QFutureWatcher>
#include <QTimer>
#include <string>

class AppService;
class CalendarService;
class NewsService;
class RootItemManager;
class UpdateService;

namespace config {
class Manager;
}

class RootSearchModel : public SectionListModel {
  Q_OBJECT

public:
  using CalculatorWatcher = QFutureWatcher<AbstractCalculatorBackend::ComputeResult>;
  using FileSearchWatcher = QFutureWatcher<std::vector<IndexerFileResult>>;

  explicit RootSearchModel(const ViewScope &scope, QObject *parent = nullptr);

  Q_INVOKABLE void setFilter(const QString &text);
  void setSelectedIndex(int index) override;

  const RootItem *selectedRootItem() const;

private:
  void refresh();
  bool rerunSearch();
  void startCalculator();
  void startFileSearch();
  void handleFileSearchFinished();
  bool fileSearchApplicable() const;
  void refreshCalculator();
  void refreshColor();

  static constexpr int MIN_FS_TEXT_LENGTH = 3;

  RootItemManager *m_manager;
  AppService *m_appDb;
  CalendarService *m_calendarService;
  NewsService *m_newsService;
  UpdateService *m_updateService;
  CalculatorService *m_calculator;
  FileService *m_fileService;
  config::Manager *m_config;

  RootUpdateSection *m_updateSource;
  RootLinkSection *m_linkSource;
  RootCalculatorSection *m_calcSource;
  RootColorSection *m_colorSource;
  RootNewsSection *m_newsSource;
  RootCalendarSection *m_calendarSource;
  RootFavoritesSection *m_favoritesSource;
  RootResultsSection *m_resultsSource;
  RootFilesSection *m_filesSource;
  RootFallbackSection *m_fallbackSource;

  std::string m_query;
  QString m_lastCompleterItemId;

  QTimer m_fileSearchDebounce;
  FileSearchWatcher m_fileWatcher;
  std::string m_calculatorSearchQuery;
  std::string m_fileSearchQuery;
  bool m_fileSearchEnabled = false;
  bool m_hasFileResults = false;
};
