#pragma once
#include <QObject>
#include <QString>
#include <QStringList>
#include <QtQml/qqmlregistration.h>
#include <cstdint>
#include "services/snippet/snippet-db.hpp"
#include "ui/qml-engine-scope.hpp"

struct SnippetValue {
  Q_GADGET
  QML_VALUE_TYPE(snippet)
  QML_STRUCTURED_VALUE
  Q_PROPERTY(QString id MEMBER id)
  Q_PROPERTY(QString name MEMBER name)
  Q_PROPERTY(QString content MEMBER content)
  Q_PROPERTY(QString keyword MEMBER keyword)
  Q_PROPERTY(bool expandAsWord MEMBER expandAsWord)
  Q_PROPERTY(QString voicePhrase MEMBER voicePhrase)
  Q_PROPERTY(QStringList apps MEMBER apps)

public:
  QString id;
  QString name;
  QString content;
  QString keyword;
  bool expandAsWord = true;
  QString voicePhrase;
  QStringList apps;
};

struct SnippetSaveResult {
  Q_GADGET
  QML_VALUE_TYPE(snippetSaveResult)
  Q_PROPERTY(bool ok MEMBER ok)
  Q_PROPERTY(QString failure MEMBER failure)
  Q_PROPERTY(QString nameError MEMBER nameError)
  Q_PROPERTY(QString contentError MEMBER contentError)
  Q_PROPERTY(QString keywordError MEMBER keywordError)
  Q_PROPERTY(QString voicePhraseError MEMBER voicePhraseError)

public:
  bool ok = false;
  // set when the snippet is valid but could not be stored
  QString failure;
  QString nameError;
  QString contentError;
  QString keywordError;
  QString voicePhraseError;
};

class SnippetsBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Snippets)
  QML_SINGLETON
  Q_PROPERTY(bool serverRunning READ serverRunning CONSTANT)

public:
  enum FormMode : quint8 { Create, Edit, Duplicate };
  Q_ENUM(FormMode)

  static SnippetsBridge *create(QQmlEngine *, QJSEngine *) {
    return QmlEngineScope::global<SnippetsBridge>();
  }

  explicit SnippetsBridge(QObject *parent) : QObject(parent) {}

  /**
   * Creates the snippet, or updates the one it has the id of.
   */
  Q_INVOKABLE SnippetSaveResult save(const SnippetValue &snippet) const;

  bool serverRunning() const;

  static SnippetValue toValue(const snippet::SerializedSnippet &snippet);
};
