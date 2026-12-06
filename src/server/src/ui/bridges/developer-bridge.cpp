#include "ui/bridges/developer-bridge.hpp"
#include <QDebug>
#include <array>
#include <filesystem>
#include <utility>
#include "services/extension-boilerplate-generator/extension-boilerplate-generator.hpp"
#include "ui/views/view-utils.hpp"
#include "utils/utils.hpp"

static const char MARKDOWN[] = QT_TRANSLATE_NOOP("DeveloperBridge", R"(
# Extension successfully created

Your new extension %1 has been succesfully created at `%2`.

For commands from this extension to be picked up by Vicinae, you need to run your extension in development mode at least once:

```bash
cd '%2'
npm install
npm run dev
```

You can learn more about extension development in the [Vicinae documentation](https://docs.vicinae.com/).
)");

QVariantList DeveloperBridge::extensionTemplates() const {
  const ExtensionBoilerplateGenerator generator;
  const auto &templates = generator.commandBoilerplates();
  QVariantList items;
  items.reserve(static_cast<qsizetype>(templates.size()));

  for (const auto &entry : templates) {
    items.emplace_back(qml::makeDropdownItem(entry.resource, entry.name));
  }

  return items;
}

QVariantMap DeveloperBridge::createExtension(const QVariantMap &fields) const {
  const auto field = [&](QStringView name) { return fields.value(name.toString()).toString(); };
  const std::filesystem::path location = expandPath(field(u"location").toStdString());
  QVariantMap errors;

  constexpr auto MIN_LENGTHS = std::to_array<std::pair<QStringView, qsizetype>>({{u"author", 3},
                                                                                 {u"title", 3},
                                                                                 {u"description", 16},
                                                                                 {u"commandTitle", 3},
                                                                                 {u"commandDescription", 3}});

  for (const auto &[name, length] : MIN_LENGTHS) {
    if (field(name).size() >= length) continue;
    errors[name.toString()] = length == 16 ? tr("Min. 16 chars") : tr("Min. 3 chars");
  }

  if (std::error_code ec; !std::filesystem::is_directory(location, ec)) {
    errors[QStringLiteral("location")] = tr("Must exist");
  }

  if (!errors.isEmpty()) return {{QStringLiteral("errors"), errors}};

  ExtensionBoilerplateConfig config{
      .author = field(u"author"), .title = field(u"title"), .description = field(u"description")};
  config.commands.emplace_back(ExtensionBoilerplateConfig::CommandConfig{
      .title = field(u"commandTitle"),
      .description = field(u"commandDescription"),
      .templateId = field(u"templateId"),
  });

  ExtensionBoilerplateGenerator generator;
  const auto created = generator.generate(location, config);

  if (!created) {
    qCritical() << "Failed to create extension with error" << created.error();
    return {{QStringLiteral("failed"), true}};
  }

  const auto path = QString::fromStdString(created.value().string());

  return {{QStringLiteral("path"), path}, {QStringLiteral("summary"), tr(MARKDOWN).arg(config.title, path)}};
}
