#include "ui/bridges/snippets-bridge.hpp"
#include <optional>
#include <string>
#include "common/types.hpp"
#include "service-registry.hpp"
#include "services/snippet/snippet-service.hpp"

namespace {

QString toQString(const std::optional<std::string> &text) {
  return text ? QString::fromStdString(*text) : QString();
}

} // namespace

SnippetSaveResult SnippetsBridge::save(const SnippetValue &snippet) const {
  auto *service = ServiceRegistry::instance()->snippetService();

  snippet::SnippetPayload payload;
  payload.name = snippet.name.toStdString();
  payload.data = snippet::TextSnippet(snippet.content.toStdString());

  if (!snippet.keyword.isEmpty()) {
    snippet::Expansion expansion;
    expansion.keyword = snippet.keyword.toStdString();
    expansion.word = snippet.expandAsWord;
    payload.expansion = expansion;
  }

  if (const auto voicePhrase = snippet.voicePhrase.trimmed(); !voicePhrase.isEmpty()) {
    payload.voicePhrase = voicePhrase.toStdString();
  }

  if (payload.expansion || payload.voicePhrase) {
    payload.apps.reserve(snippet.apps.size());
    for (const auto &wmClass : snippet.apps) {
      payload.apps.emplace_back(wmClass.toStdString());
    }
  }

  const auto id = snippet.id.isEmpty() ? std::nullopt : std::optional(snippet.id.toStdString());
  const auto errors = service->validate(payload, id);

  SnippetSaveResult result{.nameError = toQString(errors.name),
                           .contentError = toQString(errors.content),
                           .keywordError = toQString(errors.keyword),
                           .voicePhraseError = toQString(errors.voicePhrase)};
  if (!errors.valid()) return result;

  if (id) {
    if (const auto updated = service->updateSnippet(*id, payload); !updated) {
      result.failure = QString::fromStdString(updated.error());
      return result;
    }
  } else if (const auto created = service->createSnippet(payload); !created) {
    result.failure = QString::fromStdString(created.error());
    return result;
  }

  result.ok = true;
  return result;
}

bool SnippetsBridge::serverRunning() const {
  return ServiceRegistry::instance()->snippetService()->isServerRunning();
}

SnippetValue SnippetsBridge::toValue(const snippet::SerializedSnippet &snippet) {
  SnippetValue value;
  value.id = QString::fromStdString(snippet.id);
  value.name = QString::fromStdString(snippet.name);
  value.content =
      QString::fromStdString(std::visit(overloads{[](const snippet::TextSnippet &text) { return text.text; },
                                                  [](const snippet::FileSnippet &file) { return file.file; }},
                                        snippet.data));

  if (snippet.expansion) {
    value.keyword = QString::fromStdString(snippet.expansion->keyword);
    value.expandAsWord = snippet.expansion->word;
  }

  if (snippet.voicePhrase) value.voicePhrase = QString::fromStdString(*snippet.voicePhrase);

  value.apps.reserve(static_cast<qsizetype>(snippet.apps.size()));
  for (const auto &wmClass : snippet.apps) {
    value.apps.append(QString::fromStdString(wmClass));
  }

  return value;
}
