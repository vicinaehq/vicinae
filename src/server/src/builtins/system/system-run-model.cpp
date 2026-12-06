#include "builtins/system/system-run-model.hpp"
#include "actions/app-actions.hpp"
#include "actions/clipboard-actions.hpp"
#include "service-registry.hpp"
#include "utils/utils.hpp"
#include <sstream>
#include "xdgpp/desktop-entry/exec.hpp"

// --- CommandLineSection ---

void CommandLineSection::setCommandLine(std::vector<std::string> cmdline, bool hasProgram) {
  m_cmdline = std::move(cmdline);
  m_hasProgram = hasProgram;
  notifyChanged();
}

QString CommandLineSection::itemTitle(int) const {
  auto query = m_cmdline | std::views::join_with(' ') | std::ranges::to<std::string>();
  return QString::fromStdString(query);
}

std::optional<ImageURL> CommandLineSection::itemIcon(int) const {
  return ImageURL::builtin(BuiltinIcon::Terminal);
}

std::unique_ptr<ActionPanelState> CommandLineSection::actionPanel(int) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *sec = panel->createSection();

  auto appDb = scope().services()->appDb();
  auto terminal = appDb->terminalEmulator();

  if (terminal) {
    auto args = Utils::toQStringVec(m_cmdline);

    auto hold = new OpenInTerminalAction(terminal, args);
    auto noHold = new OpenInTerminalAction(terminal, args, {.hold = false});
    auto runRaw = new OpenRawProgramAction(args);

    hold->setTitle(tr("Open in %1 (hold)").arg(terminal->displayName()));
    noHold->setTitle(tr("Open in %1").arg(terminal->displayName()));

    std::array<AbstractAction *, 3> actions = {hold, noHold, runRaw};

    switch (m_defaultAction) {
    case SystemRunDefaultAction::RunInTerminal:
      std::iter_swap(actions.begin(), std::ranges::find(actions, noHold));
      break;
    case SystemRunDefaultAction::Run:
      std::iter_swap(actions.begin(), std::ranges::find(actions, runRaw));
      break;
    default:
      break;
    }

    for (auto action : actions)
      sec->addAction(action);
  }

  return panel;
}

// --- ProgramsSection ---

void ProgramsSection::setPrograms(std::vector<Scored<std::filesystem::path>> programs) {
  m_programs = std::move(programs);
  notifyChanged();
}

QString ProgramsSection::itemTitle(int i) const {
  return QString::fromStdString(m_programs.at(i).data.filename().string());
}

QString ProgramsSection::itemSubtitle(int i) const {
  return QString::fromStdString(compressPath(m_programs.at(i).data).string());
}

std::unique_ptr<ActionPanelState> ProgramsSection::actionPanel(int i) const {
  auto panel = std::make_unique<ListActionPanelState>();
  auto *sec = panel->createSection();

  auto appDb = scope().services()->appDb();
  auto terminal = appDb->terminalEmulator();
  const auto &path = m_programs.at(i).data;

  if (terminal) {
    std::vector<QString> args = {QString::fromStdString(path.string())};

    auto hold = new OpenInTerminalAction(terminal, args);
    auto noHold = new OpenInTerminalAction(terminal, args, {.hold = false});
    auto runRaw = new OpenRawProgramAction(args);

    hold->setTitle(tr("Open in %1 (hold)").arg(terminal->displayName()));
    noHold->setTitle(tr("Open in %1").arg(terminal->displayName()));

    std::array<AbstractAction *, 3> actions = {hold, noHold, runRaw};

    switch (m_defaultAction) {
    case SystemRunDefaultAction::RunInTerminal:
      std::iter_swap(actions.begin(), std::ranges::find(actions, noHold));
      break;
    case SystemRunDefaultAction::Run:
      std::iter_swap(actions.begin(), std::ranges::find(actions, runRaw));
      break;
    default:
      break;
    }

    for (auto action : actions)
      sec->addAction(action);
  }

  sec->addAction(new CopyToClipboardAction(Clipboard::Text(QString::fromStdString(path.string())),
                                           tr("Copy exec path")));

  return panel;
}

void SystemRunModel::onAttached() {
  const auto defaultAction = scope().command()->preferences<SystemRunPreferences>().defaultAction;
  m_cmdSection.setDefaultAction(defaultAction);
  m_progSection.setDefaultAction(defaultAction);
  addSource(&m_cmdSection);
  addSource(&m_progSection);

  scope().setLoading(true);
  connect(&m_programDb, &ProgramDb::backgroundScanFinished, this, [this]() {
    scope().setLoading(false);
    setFilter(host()->searchText());
  });
  m_programDb.backgroundScan();
}

void SystemRunModel::setFilter(const QString &text) {
  const auto query = text.trimmed().toStdString();
#ifdef Q_OS_WIN
  std::vector<std::string> parsed;
  std::istringstream iss(query);
  for (std::string token; iss >> token;) {
    parsed.emplace_back(std::move(token));
  }
#else
  auto parsed = xdgpp::ExecParser("").parse(query);
#endif

  const bool hasProgram = !parsed.empty() && ProgramDb::programPath(parsed.front()).has_value();
  m_cmdSection.setCommandLine(std::move(parsed), hasProgram);
  m_progSection.setPrograms(m_programDb.search(query, 100));
}
