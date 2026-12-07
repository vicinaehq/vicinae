#pragma once
#include <cstddef>
#include <filesystem>
#include <optional>

// moveToTrash, itemCount and empty may block: call them off the UI thread. open is called from the UI thread.
class AbstractTrash {
public:
  virtual bool moveToTrash(const std::filesystem::path &path) const = 0;
  virtual std::optional<std::size_t> itemCount() const = 0;
  virtual bool empty() const = 0;
  virtual bool open() const = 0;

  virtual ~AbstractTrash() = default;
};
