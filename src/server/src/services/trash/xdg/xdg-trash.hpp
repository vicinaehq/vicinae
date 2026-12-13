#pragma once
#include "services/trash/abstract-trash.hpp"

class AppService;

class XdgTrash : public AbstractTrash {
public:
  explicit XdgTrash(const AppService &appDb) : m_appDb(appDb) {}

  bool moveToTrash(const std::filesystem::path &path) const override;
  std::optional<std::size_t> itemCount() const override;
  bool empty() const override;
  bool open() const override;

private:
  const AppService &m_appDb;
};
