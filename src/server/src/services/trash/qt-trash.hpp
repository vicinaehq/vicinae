#pragma once
#include "services/trash/abstract-trash.hpp"

class QtTrash : public AbstractTrash {
public:
  bool moveToTrash(const std::filesystem::path &path) const override;
  std::optional<std::size_t> itemCount() const override { return std::nullopt; }
  bool empty() const override { return false; }
  bool open() const override { return false; }
};
