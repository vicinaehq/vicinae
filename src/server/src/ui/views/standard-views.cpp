#include "ui/views/standard-views.hpp"
#include "ui/image/image-url.hpp"
#include "ui/views/qml-view-host.hpp"
#include "ui/views/view-utils.hpp"

namespace {

QmlViewHost *introPage(QVariantMap properties, const ImageURL &icon, const QString &actionLabel,
                       std::function<void()> action) {
  properties.insert(QStringLiteral("image"), QVariant::fromValue(ImageUrl(icon)));
  properties.insert(QStringLiteral("actionLabel"), actionLabel);

  auto *view = new QmlViewHost(u"IntroView", std::move(properties));
  view->handle(QStringLiteral("continue"), [action = std::move(action)](const QVariant &) {
    action();
    return QVariant();
  });
  return view;
}

} // namespace

namespace views {

QmlViewHost *empty(const QString &title, const QString &description, const ImageURL &icon) {
  QVariantMap properties{{QStringLiteral("heading"), title}, {QStringLiteral("description"), description}};
  if (icon.isValid()) properties.insert(QStringLiteral("image"), QVariant::fromValue(ImageUrl(icon)));
  return new QmlViewHost(u"EmptyPage", std::move(properties));
}

QmlViewHost *intro(const QString &markdown, const ImageURL &icon, const QString &actionLabel,
                   std::function<void()> action) {
  const auto image = qml::imageSourceFor(icon) + QStringLiteral("&raycast-width=50&raycast-height=50");
  return introPage({{QStringLiteral("markdown"), QStringLiteral("![](%1)\n\n").arg(image) + markdown}}, icon,
                   actionLabel, std::move(action));
}

QmlViewHost *intro(const QString &title, const QString &description, const ImageURL &icon,
                   const QString &actionLabel, std::function<void()> action) {
  return introPage({{QStringLiteral("heading"), title}, {QStringLiteral("description"), description}}, icon,
                   actionLabel, std::move(action));
}

QmlViewHost *editKeywords(const QString &keywords, std::function<bool(const QString &)> save,
                          const QString &infoText) {
  auto *view = new QmlViewHost(u"EditKeywordsFormView", {{QStringLiteral("keywords"), keywords},
                                                         {QStringLiteral("infoText"), infoText}});
  view->handle(QStringLiteral("save"),
               [save = std::move(save)](const QVariant &text) { return QVariant(save(text.toString())); });
  return view;
}

} // namespace views
