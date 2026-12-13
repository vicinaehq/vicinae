#pragma once
#include <memory>
#include "services/trash/abstract-trash.hpp"

class AppService;

std::unique_ptr<AbstractTrash> createTrash(const AppService &appDb);
