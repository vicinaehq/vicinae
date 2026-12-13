#pragma once
#include "services/trash/qt-trash.hpp"

class WindowsTrash : public QtTrash {
public:
  std::optional<std::size_t> itemCount() const override;
  bool empty() const override;
  bool open() const override;
};
