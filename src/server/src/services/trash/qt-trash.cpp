#include <QFile>
#include "services/trash/qt-trash.hpp"

bool QtTrash::moveToTrash(const std::filesystem::path &path) const {
  return QFile::moveToTrash(QString::fromStdU16String(path.u16string()));
}
