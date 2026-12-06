#pragma once
#include <QObject>
#include <QtQml/qqmlregistration.h>
#include "ui/views/section-source.hpp"

/**
 * A section that can be declared in QML, as a child of a SectionListModel.
 * A fuzzy searched one derives from both this and FuzzySection<T>: QML tooling cannot resolve a type
 * whose QObject base is a template, hence the shared virtual SectionSource base.
 */
class ListSection : public QObject, public virtual SectionSource {
  Q_OBJECT
  QML_ANONYMOUS

public:
  using QObject::QObject;
};
