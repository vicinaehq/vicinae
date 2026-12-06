#pragma once
#include <QtQml/qqmlregistration.h>
#include "ui/image/url.hpp"
#include <QMetaType>
#include <QString>

class ImageUrl {
  Q_GADGET
  QML_VALUE_TYPE(imageUrl)
  Q_PROPERTY(bool valid READ isValid)
  Q_PROPERTY(bool isThemeSensitive READ isThemeSensitive)

public:
  ImageUrl() = default;
  explicit ImageUrl(ImageURL url);

  Q_INVOKABLE ImageUrl withFallback(const ImageUrl &fb) const;
  Q_INVOKABLE ImageUrl withBackgroundTint(const QString &tint) const;
  Q_INVOKABLE ImageUrl withFillColor(const QColor &color) const;
  Q_INVOKABLE ImageUrl withBadge(BuiltinIcon icon) const;
  Q_INVOKABLE QString toString() const { return m_url.toString(); }

  const ImageURL &imageUrl() const;
  bool isValid() const;
  bool isThemeSensitive() const;

  bool operator==(const ImageUrl &other) const { return m_url.toString() == other.m_url.toString(); }

private:
  ImageURL m_url;
};

Q_DECLARE_METATYPE(ImageUrl)
