#pragma once
#include "services/input-source/abstract-input-source-backend.hpp"

class MacosInputSourceBackend : public AbstractInputSourceBackend {
public:
  bool isSupported() const override { return true; }
  std::vector<InputSource> sources() const override;
  std::optional<std::string> current() const override;
  std::optional<std::string> asciiCapable() const override;
  bool select(std::string_view id) override;
};
