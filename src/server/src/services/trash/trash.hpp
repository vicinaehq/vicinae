#pragma once
#include <memory>
#include "services/trash/abstract-trash.hpp"

std::unique_ptr<AbstractTrash> createTrash();
