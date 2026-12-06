#pragma once
#include "services/trash/abstract-trash.hpp"

class XdgTrash : public AbstractTrash {
public:
  bool moveToTrash(const std::filesystem::path &path) const override;
};
