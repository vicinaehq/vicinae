#pragma once
#include "ui/views/section-list-model.hpp"
#include "ui/views/section-source.hpp"
#include "services/calculator-service/calculator-service.hpp"
#include <QCoreApplication>
#include <vector>
#include "builtins/calculator/calc-history-model.hpp"
#include "ui/views/view-utils.hpp"
#include "services/calculator-service/abstract-calculator-backend.hpp"
#include <QFutureWatcher>
#include <QTimer>
#include <memory>

using CalculatorRecord = CalculatorService::CalculatorRecord;

class CalcHistorySection : public SectionSource {
  Q_DECLARE_TR_FUNCTIONS(CalcHistorySection)
public:
  void setRecords(const QString &groupName, std::vector<CalculatorRecord> records);

  QString sectionName() const override { return m_groupName; }
  int count() const override { return static_cast<int>(m_records.size()); }

protected:
  QString itemTitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  AccessoryList itemAccessories(int i) const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

private:
  QString m_groupName;
  std::vector<CalculatorRecord> m_records;
};

class CalculatorService;

class CalcLiveSection : public SectionSource, QObject {
public:
  enum CustomRole {
    IsCalculator = Qt::UserRole + 100,
    CalcQuestion,
    CalcQuestionUnit,
    CalcAnswer,
    CalcAnswerUnit,
  };

  void setResult(std::optional<AbstractCalculatorBackend::CalculatorResult> result);
  void clear();

  QString sectionName() const override {
    return QCoreApplication::translate("CalcLiveSection", "Calculator");
  }
  int count() const override { return m_result ? 1 : 0; }

  QHash<int, QByteArray> customRoleNames() const override;
  QHash<int, QVariant> customRoleDefaults() const override;
  QVariant customData(int i, int role) const override;

protected:
  QString itemTitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

private:
  std::optional<AbstractCalculatorBackend::CalculatorResult> m_result;
};

class CalcHistoryModel : public SectionListModel {
  Q_OBJECT
  QML_ELEMENT

public:
  void onAttached() override;
  void setFilter(const QString &text) override;

private:
  void refresh();
  void applyGroupedData(CalculatorService::GroupedRecordList data);
  void startCalculator();
  void handleCalculatorFinished();

  CalculatorService *m_calc = nullptr;
  QString m_query;
  std::vector<std::unique_ptr<CalcHistorySection>> m_sections;

  CalcLiveSection m_liveSection;
};
