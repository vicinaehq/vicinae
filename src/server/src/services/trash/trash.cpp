#include <QtGlobal>
#include "services/trash/trash.hpp"
#ifdef Q_OS_LINUX
#include "services/trash/xdg/xdg-trash.hpp"
#else
#include "services/trash/qt-trash.hpp"
#endif

std::unique_ptr<AbstractTrash> createTrash() {
#ifdef Q_OS_LINUX
  return std::make_unique<XdgTrash>();
#else
  return std::make_unique<QtTrash>();
#endif
}
