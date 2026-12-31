#include <QtGlobal>
#include <utility>
#include "services/input-source/input-source-service.hpp"
#ifdef Q_OS_MACOS
#include "services/input-source/macos/macos-input-source-backend.hpp"
#endif

static std::unique_ptr<AbstractInputSourceBackend> createBackend() {
#ifdef Q_OS_MACOS
  return std::make_unique<MacosInputSourceBackend>();
#else
  return std::make_unique<DummyInputSourceBackend>();
#endif
}

InputSourceService::InputSourceService() : m_backend(createBackend()) {}

InputSourceService::InputSourceService(std::unique_ptr<AbstractInputSourceBackend> backend)
    : m_backend(std::move(backend)) {}

void InputSourceService::activate(std::string_view target) {
  if (target.empty() || target == NONE) return;

  auto id = target == ASCII ? m_backend->asciiCapable() : std::optional{std::string{target}};
  auto current = m_backend->current();
  if (!id || id->empty() || id == current) return;
  if (!m_backend->select(*id)) return;

  if (!m_previous) m_previous = std::move(current);
  m_activated = std::move(id);
}

void InputSourceService::deactivate(bool restore) {
  if (restore && m_previous && m_activated && m_backend->current() == m_activated) {
    m_backend->select(*m_previous);
  }
  m_previous.reset();
  m_activated.reset();
}
