#pragma once
#include <span>
#include "command/preference.hpp"

class AppService;

namespace preferences {

inline PreferenceValues resolveApplications(PreferenceValues values, std::span<const Preference> definitions,
                                            const auto &resolve) {
  for (const auto &pref : definitions) {
    const auto data = pref.data();
    const auto *picker = std::get_if<Preference::AppPickerData>(&data);
    if (!picker) continue;
    const auto it = values.find(pref.name().toStdString());
    if (it == values.end()) continue;

    if (picker->multiple) {
      glz::generic::array_t apps;
      if (it->second.is_array()) {
        const auto &ids = it->second.get_array();
        apps.reserve(ids.size());
        for (const auto &id : ids) {
          if (!id.is_string()) continue;
          if (auto app = resolve(id.get_string()); !app.is_null()) apps.emplace_back(std::move(app));
        }
      }
      it->second = std::move(apps);
    } else {
      it->second = it->second.is_string() ? resolve(it->second.get_string()) : glz::generic{};
    }
  }
  return values;
}

/**
 * The values an extension runs with: app pickers in the `Application` shape of the applications API, and
 * unset preferences left out rather than sent as null, because an extension reads them as
 * `const { pref = fallback } = getPreferenceValues()` and a default only applies to a missing key.
 */
PreferenceValues forLaunch(PreferenceValues values, std::span<const Preference> definitions,
                           const AppService &apps);

// the first required preference without a value, among values for launch
inline const Preference *missingRequired(std::span<const Preference> definitions,
                                         const PreferenceValues &values) {
  const auto it = std::ranges::find_if(definitions, [&](const Preference &pref) {
    const auto *value = find(values, pref.name().toStdString());
    return pref.required() && (!value || isEmpty(*value));
  });
  return it != definitions.end() ? &*it : nullptr;
}

} // namespace preferences
