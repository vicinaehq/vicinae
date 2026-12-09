#include "xdg-app.hpp"
#include <QStandardPaths>
#include "services/app-service/xdg/xdg-app-action.hpp"

bool XdgApplication::displayable() const {
  if (!m_entry.shouldBeShownInCurrentContext()) return false;

  auto const tryExec = m_entry.tryExec();
  return !tryExec || !QStandardPaths::findExecutable(qStringFromStdView(*tryExec)).isEmpty();
}

std::vector<std::shared_ptr<AbstractApplication>> XdgApplication::actions() const {
  std::vector<std::shared_ptr<AbstractApplication>> apps;
  apps.reserve(m_entry.actions().size());

  for (const auto &action : m_entry.actions()) {
    apps.emplace_back(std::make_shared<XdgApplicationAction>(m_entry, action));
  }

  return apps;
}
