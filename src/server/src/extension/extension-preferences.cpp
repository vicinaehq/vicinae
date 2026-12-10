#include "extension/extension-preferences.hpp"
#include "services/app-service/app-service.hpp"

namespace preferences {

PreferenceValues forLaunch(PreferenceValues values, std::span<const Preference> definitions,
                           const AppService &apps) {
  auto resolved =
      resolveApplications(std::move(values), definitions, [&](const std::string &id) -> glz::generic {
        const auto app = apps.findById(QString::fromStdString(id));
        if (!app) return {};
        return glz::generic::object_t{
            {"id", app->id().toStdString()},
            {"name", app->displayName().toStdString()},
            {"icon", app->iconUrl().toString().toStdString()},
            {"path", app->path().string()},
        };
      });

  for (auto it = resolved.begin(); it != resolved.end();) {
    it = it->second.is_null() ? resolved.erase(it) : std::next(it);
  }
  return resolved;
}

} // namespace preferences
