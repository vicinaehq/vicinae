#include "builtins/calculator/calc-history-model.hpp"
#include "actions/calculator-actions.hpp"
#include "actions/clipboard-actions.hpp"
#include "navigation-controller.hpp"
#include "services/calculator-service/abstract-calculator-backend.hpp"
#include "service-registry.hpp"

void CalcHistorySection::setRecords(const QString &groupName, std::vector<CalculatorRecord> records) {
  m_groupName = groupName;
  m_records = std::move(records);
}

QString CalcHistorySection::itemTitle(int i) const { return m_records[i].question; }

std::optional<ImageURL> CalcHistorySection::itemIcon(int i) const {
  const auto &record = m_records[i];
  switch (record.typeHint) {
  case AbstractCalculatorBackend::CONVERSION:
    return ImageURL::builtin(BuiltinIcon::Switch);
  default:
    return ImageURL::builtin(BuiltinIcon::Calculator);
  }
}

AccessoryList CalcHistorySection::itemAccessories(int i) const { return {{.text = m_records[i].answer}}; }

std::unique_ptr<ActionPanelState> CalcHistorySection::actionPanel(int i) const {
  const auto &record = m_records[i];

  auto panel = std::make_unique<ListActionPanelState>();

  auto *pinSection = panel->createSection();
  if (record.pinnedAt) {
    pinSection->addAction(new UnpinCalculatorHistoryRecordAction(record.id));
  } else {
    pinSection->addAction(new PinCalculatorHistoryRecordAction(record.id));
  }

  auto *copySection = panel->createSection();
  auto *copyAnswer = new CopyToClipboardAction(Clipboard::Text(record.answer), tr("Copy answer"));
  copyAnswer->setPrimary(true);
  copySection->addAction(copyAnswer);
  copySection->addAction(new CopyToClipboardAction(Clipboard::Text(record.question), tr("Copy question")));
  copySection->addAction(
      new CopyToClipboardAction(Clipboard::Text(record.expression()), tr("Copy question and answer")));

  auto *dangerSection = panel->createSection();
  dangerSection->addAction(new RemoveCalculatorHistoryRecordAction(record.id));
  dangerSection->addAction(new RemoveAllCalculatorHistoryRecordsAction());

  return panel;
}

using namespace std::chrono_literals;

constexpr auto CALCULATOR_MIN_CHARS = 3;

void CalcLiveSection::setResult(std::optional<AbstractCalculatorBackend::CalculatorResult> result) {
  m_result = std::move(result);
  notifyChanged();
}

void CalcLiveSection::clear() {
  if (!m_result) return;
  m_result.reset();
  notifyItemsRefreshed();
}

QString CalcLiveSection::itemTitle(int) const {
  if (!m_result) return {};
  return m_result->question.text + QStringLiteral(" = ") + m_result->answer.text;
}

std::optional<ImageURL> CalcLiveSection::itemIcon(int) const {
  return ImageURL::builtin(BuiltinIcon::Calculator);
}

QHash<int, QByteArray> CalcLiveSection::customRoleNames() const {
  return {
      {IsCalculator, "isCalculator"},         {CalcQuestion, "calcQuestion"},
      {CalcQuestionUnit, "calcQuestionUnit"}, {CalcAnswer, "calcAnswer"},
      {CalcAnswerUnit, "calcAnswerUnit"},
  };
}

QHash<int, QVariant> CalcLiveSection::customRoleDefaults() const {
  return {
      {IsCalculator, false},   {CalcQuestion, QString()},   {CalcQuestionUnit, QString()},
      {CalcAnswer, QString()}, {CalcAnswerUnit, QString()},
  };
}

QVariant CalcLiveSection::customData(int, int role) const {
  if (!m_result) {
    if (role == IsCalculator) return false;
    return {};
  }
  switch (role) {
  case IsCalculator:
    return true;
  case CalcQuestion:
    return m_result->question.text;
  case CalcQuestionUnit:
    return m_result->question.unit ? m_result->question.unit->displayName : QString();
  case CalcAnswer:
    return m_result->answer.text;
  case CalcAnswerUnit:
    return m_result->answer.unit ? m_result->answer.unit->displayName : QString();
  default:
    return {};
  }
}

std::unique_ptr<ActionPanelState> CalcLiveSection::actionPanel(int) const {
  if (!m_result) return nullptr;

  auto panel = std::make_unique<ListActionPanelState>();
  auto *main = panel->createSection();
  auto *copyAnswer = new CopyCalculatorAnswerAction(*m_result);
  copyAnswer->setPrimary(true);
  main->addAction(copyAnswer);
  main->addAction(new CopyCalculatorQuestionAndAnswerAction(*m_result));

  if (auto s = m_result->answer.unformatted) {
    auto copy = new CopyToClipboardAction(Clipboard::Text{*s}, tr("Copy unformatted answer"));
    copy->setShortcut(Keybind::CopyAction);
    main->addAction(copy);
  }

  return panel;
}

void CalcHistoryModel::onAttached() {

  m_calc = scope().services()->calculatorService();

  connect(m_calc, &CalculatorService::recordPinned, this, &CalcHistoryModel::refresh);
  connect(m_calc, &CalculatorService::recordUnpinned, this, &CalcHistoryModel::refresh);
  connect(m_calc, &CalculatorService::recordRemoved, this, &CalcHistoryModel::refresh);
  connect(m_calc, &CalculatorService::allRecordsRemoved, this, &CalcHistoryModel::refresh);

  addSource(&m_liveSection);
  setFilter(searchText());
}

void CalcHistoryModel::setFilter(const QString &text) {
  m_query = text;
  m_liveSection.clear();

  auto data = m_calc->groupRecordsByTime(m_calc->query(text));
  applyGroupedData(std::move(data));

  bool explicitCalc = text.startsWith("=");

  if (explicitCalc || text.size() >= CALCULATOR_MIN_CHARS) {
    QString calcQuery = explicitCalc ? text.mid(1) : text;

    if (auto res = m_calc->backend()->compute(calcQuery, {})) {
      m_liveSection.setResult(std::move(res.value()));
    }
  }
}

void CalcHistoryModel::refresh() { setFilter(m_query); }

void CalcHistoryModel::applyGroupedData(CalculatorService::GroupedRecordList data) {
  clearSources();
  m_sections.clear();
  m_sections.reserve(data.size());

  addSource(&m_liveSection);

  for (auto &[name, records] : data) {
    if (records.empty()) continue;
    auto section = std::make_unique<CalcHistorySection>();
    section->setRecords(name, std::move(records));
    addSource(section.get());
    m_sections.emplace_back(std::move(section));
  }

  rebuild();
}
