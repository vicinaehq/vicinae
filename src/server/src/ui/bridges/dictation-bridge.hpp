#pragma once
#include <QDateTime>
#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>
#include <ranges>
#include "service-registry.hpp"
#include "services/dictation/dictation-service.hpp"
#include "ui/qml-engine-scope.hpp"

class DictationBridge : public QObject {
  Q_OBJECT
  QML_NAMED_ELEMENT(Dictation)
  QML_SINGLETON
  /// Most recent first. Each entry: word, hint, createdAt.
  Q_PROPERTY(QVariantList vocabulary READ vocabulary NOTIFY vocabularyChanged)

signals:
  void vocabularyChanged();

public:
  static DictationBridge *create(QQmlEngine *, QJSEngine *) {
    return QmlEngineScope::global<DictationBridge>();
  }

  explicit DictationBridge(QObject *parent) : QObject(parent) {
    connect(words(), &DictationVocabulary::changed, this, &DictationBridge::vocabularyChanged);
  }

  QVariantList vocabulary() const {
    const auto entries = words()->entries();
    QVariantList list;
    list.reserve(static_cast<qsizetype>(entries.size()));

    for (const auto &entry : entries | std::views::reverse) {
      list.emplace_back(QVariantMap{
          {QStringLiteral("word"), QString::fromStdString(entry.word)},
          {QStringLiteral("hint"), QString::fromStdString(entry.hint.value_or(""))},
          {QStringLiteral("createdAt"), QDateTime::fromSecsSinceEpoch(static_cast<qint64>(entry.createdAt))},
      });
    }

    return list;
  }

  /**
   * Adds the word, or updates the one named by `original`. The result holds `ok`, and when it is
   * not: `wordError` and `hintError` for invalid fields, or `failure` when the word could not be stored.
   */
  Q_INVOKABLE QVariantMap saveWord(const QString &original, const QString &word, const QString &hint) const {
    const auto newWord = word.trimmed();
    const auto newHint = hint.simplified();
    const bool editing = !original.isEmpty();
    const bool renamed = !editing || newWord.compare(original, Qt::CaseInsensitive) != 0;
    QVariantMap result;

    if (newWord.isEmpty()) {
      result[QStringLiteral("wordError")] = tr("Enter a word");
    } else if (renamed && words()->contains(newWord.toStdString())) {
      result[QStringLiteral("wordError")] = tr("Already in your vocabulary");
    }

    if (newHint.size() > MAX_HINT_LENGTH) {
      result[QStringLiteral("hintError")] =
          tr("Keep the hint under %n character(s)", nullptr, MAX_HINT_LENGTH);
    }

    if (!result.isEmpty()) return result;

    const auto storedHint = newHint.isEmpty() ? std::nullopt : std::optional(newHint.toStdString());
    const bool saved = editing ? words()->update(original.toStdString(), newWord.toStdString(), storedHint)
                               : words()->add(newWord.toStdString(), storedHint);

    if (saved) {
      result[QStringLiteral("ok")] = true;
    } else {
      result[QStringLiteral("failure")] = editing ? tr("Failed to save word") : tr("Failed to add word");
    }

    return result;
  }

  Q_INVOKABLE bool removeWord(const QString &word) const { return words()->remove(word.toStdString()); }
  Q_INVOKABLE void clearVocabulary() const { words()->clear(); }

private:
  static constexpr qsizetype MAX_HINT_LENGTH = 200;

  static DictationVocabulary *words() { return ServiceRegistry::instance()->dictation()->vocabulary(); }
};
