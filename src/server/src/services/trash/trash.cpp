#include <QtGlobal>
#include "services/trash/trash.hpp"
#ifdef Q_OS_LINUX
#include "services/trash/xdg/xdg-trash.hpp"
#elifdef Q_OS_WIN
#include "services/trash/windows/windows-trash.hpp"
#elifdef Q_OS_MACOS
#include "services/trash/macos/macos-trash.hpp"
#else
#include "services/trash/qt-trash.hpp"
#endif

std::unique_ptr<AbstractTrash> createTrash([[maybe_unused]] const AppService &appDb) {
#ifdef Q_OS_LINUX
  return std::make_unique<XdgTrash>(appDb);
#elifdef Q_OS_WIN
  return std::make_unique<WindowsTrash>();
#elifdef Q_OS_MACOS
  return std::make_unique<MacosTrash>();
#else
  return std::make_unique<QtTrash>();
#endif
}
