#pragma once
#include <optional>
#include <string>
#include <string_view>
#include <vector>

struct InputSource {
  std::string id;
  std::string name;
};

class AbstractInputSourceBackend {
public:
  virtual ~AbstractInputSourceBackend() = default;

  virtual bool isSupported() const = 0;
  virtual std::vector<InputSource> sources() const = 0;
  virtual std::optional<std::string> current() const = 0;
  // The current source if it can type ASCII, otherwise the one the platform would fall back to.
  virtual std::optional<std::string> asciiCapable() const = 0;
  virtual bool select(std::string_view id) = 0;
};

class DummyInputSourceBackend : public AbstractInputSourceBackend {
public:
  bool isSupported() const override { return false; }
  std::vector<InputSource> sources() const override { return {}; }
  std::optional<std::string> current() const override { return std::nullopt; }
  std::optional<std::string> asciiCapable() const override { return std::nullopt; }
  bool select(std::string_view) override { return false; }
};
