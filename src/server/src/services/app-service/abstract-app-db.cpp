#include "services/app-service/abstract-app-db.hpp"
#include "command/preference-schema.hpp"
#include "services/app-service/app-preferences.hpp"

PreferenceList AbstractAppDatabase::preferences() const {
  auto list = describePreferences<AppPreferences>();

  for (auto &pref : list) {
    if (pref.name() != QStringLiteral("paths")) continue;
    auto data = pref.data();
    auto *picker = std::get_if<Preference::DirectoryPickerData>(&data);
    if (!picker) continue;
    picker->lockedPaths.clear();
    for (const auto &path : defaultSearchPaths()) {
#ifdef Q_OS_WIN
      picker->lockedPaths.emplace_back(QString::fromStdWString(path.wstring()));
#else
      picker->lockedPaths.emplace_back(QString::fromStdString(path.string()));
#endif
    }
    pref.setData(*picker);
  }

  return list;
}
