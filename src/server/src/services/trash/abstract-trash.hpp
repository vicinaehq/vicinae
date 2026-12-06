#pragma once
#include <filesystem>

class AbstractTrash {
public:
  virtual bool moveToTrash(const std::filesystem::path &path) const = 0;

  virtual ~AbstractTrash() = default;
};
