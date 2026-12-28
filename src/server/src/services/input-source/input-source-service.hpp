#pragma once
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "common/types.hpp"
#include "services/input-source/abstract-input-source-backend.hpp"

class InputSourceService : NonCopyable {
public:
  static constexpr std::string_view NONE = "none";
  static constexpr std::string_view ASCII = "ascii";

  InputSourceService();
  explicit InputSourceService(std::unique_ptr<AbstractInputSourceBackend> backend);

  bool isSupported() const { return m_backend->isSupported(); }
  std::vector<InputSource> sources() const { return m_backend->sources(); }

  /**
   * Switch to `target` (NONE, ASCII or a source id) and remember the source that was active.
   */
  void activate(std::string_view target);

  /**
   * End the activation. The remembered source is only restored if the one we switched to is still active.
   */
  void deactivate(bool restore);

private:
  std::unique_ptr<AbstractInputSourceBackend> m_backend;
  std::optional<std::string> m_previous;
  std::optional<std::string> m_activated;
};
