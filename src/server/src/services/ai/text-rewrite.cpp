#include "text-rewrite.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <format>
#include <string_view>
#include "services/ai/ai-service.hpp"

namespace {

constexpr auto REWRITE_TIMEOUT = std::chrono::seconds(30);
// A reasoning effort chosen for the request can keep the model thinking for minutes.
constexpr auto REASONING_REWRITE_TIMEOUT = std::chrono::minutes(3);
constexpr auto QUICK_EFFORTS = std::to_array<std::string_view>({"none", "minimal", "low"});
constexpr qsizetype MIN_OUTPUT_TOKENS = 1024;

QString cleanOutput(const std::string &output, const std::optional<std::string> &tag) {
  auto text = QString::fromStdString(output).trimmed();
  if (!tag) return text;
  const auto opening = QString::fromStdString(std::format("<{}>", *tag));
  const auto closing = QString::fromStdString(std::format("</{}>", *tag));
  if (text.startsWith(opening) && text.endsWith(closing)) {
    text = text.sliced(opening.size(), text.size() - opening.size() - closing.size()).trimmed();
  }
  return text;
}

} // namespace

TextRewrite::TextRewrite(AI::Service &ai, QObject *parent) : QObject(parent), m_ai(ai) {
  m_timeout.setSingleShot(true);
  connect(&m_timeout, &QTimer::timeout, this, [this] { fail(tr("The model took too long to respond.")); });
}

TextRewrite::~TextRewrite() { abort(); }

bool TextRewrite::thinksLonger(const AI::ModelRef &model, const std::optional<std::string> &effort) const {
  if (!effort || std::ranges::contains(QUICK_EFFORTS, *effort)) return false;
  auto *provider = m_ai.getProviderById(model.provider);
  if (!provider || !provider->reasoningDiscovered(model.id)) return true;
  // The provider drops a preset it does not offer, and the request runs without it.
  const auto options = provider->reasoningOptions(model.id);
  return options && options->offers(*effort);
}

void TextRewrite::start(const Request &request) {
  abort();
  m_running = true;
  m_text.clear();
  m_echoTag = request.echoTag;

  const auto ref = AI::ModelRef::fromString(request.model);
  const auto models = m_ai.listModels(AI::Capability::Completion);
  const bool available = ref && std::ranges::any_of(models, [&](const AI::ProviderModel &model) {
                           return model.ref.provider == ref->provider && model.ref.id == ref->id;
                         });

  if (!available) {
    QTimer::singleShot(0, this, [this] {
      if (m_running) fail(tr("The model is not available."));
    });
    return;
  }

  if (!request.images.empty() && !m_ai.isAvailable(*ref, AI::Capability::Vision)) {
    QTimer::singleShot(0, this, [this] {
      if (m_running) fail(tr("This model can't read images."));
    });
    return;
  }

  const auto inputSize = static_cast<qsizetype>(request.prompt.size());
  AI::ChatCompletionPayload payload{.thinking = AI::ThinkingMode::None,
                                    .reasoningEffort = request.reasoningEffort,
                                    .reasoningEffortPreset = request.reasoningEffort.has_value(),
                                    .maxOutputTokens = std::max(MIN_OUTPUT_TOKENS, 2 * inputSize),
                                    .oneShot = true};
  payload.messages.reserve(2);
  payload.messages.emplace_back(AI::ChatMessage::fromText(AI::ChatRole::System, request.systemPrompt));
  auto &message =
      payload.messages.emplace_back(AI::ChatMessage::fromText(AI::ChatRole::User, request.prompt));
  message.parts.reserve(1 + request.images.size());
  for (const auto &image : request.images)
    message.parts.emplace_back(image);

  m_stream = m_ai.createChatCompletion(*ref, payload);
  if (!m_stream) {
    QTimer::singleShot(0, this, [this] {
      if (m_running) fail(tr("Could not start the rewrite."));
    });
    return;
  }

  connect(m_stream.get(), &AI::AbstractChatCompletionStream::dataAdded, this,
          [this](const std::string &text) { m_text += text; });
  connect(m_stream.get(), &AI::AbstractChatCompletionStream::errorOccurred, this,
          [this](const std::string &reason) { fail(QString::fromStdString(reason)); });
  connect(m_stream.get(), &AI::AbstractChatCompletionStream::finished, this, &TextRewrite::complete);

  m_timeout.start(thinksLonger(*ref, request.reasoningEffort)
                      ? std::chrono::milliseconds(REASONING_REWRITE_TIMEOUT)
                      : std::chrono::milliseconds(REWRITE_TIMEOUT));
  if (const auto stream = m_stream; !stream->start() && m_running) fail(tr("Could not start the rewrite."));
}

void TextRewrite::abort() {
  if (!m_running) return;
  m_running = false;
  if (m_stream) {
    disconnect(m_stream.get(), nullptr, this, nullptr);
    m_stream->abort();
  }
  release();
}

void TextRewrite::complete() {
  if (!m_running) return;
  const auto text = cleanOutput(m_text, m_echoTag);
  if (text.isEmpty()) {
    fail(tr("The model returned an empty response."));
    return;
  }
  m_running = false;
  release();
  emit finished(text);
}

void TextRewrite::fail(const QString &reason) {
  if (!m_running) return;
  m_running = false;
  if (m_stream) {
    disconnect(m_stream.get(), nullptr, this, nullptr);
    m_stream->abort();
  }
  release();
  emit failed(reason);
}

void TextRewrite::release() {
  m_timeout.stop();
  if (!m_stream) return;
  disconnect(m_stream.get(), nullptr, this, nullptr);
  // this can run from one of the stream's own signals, it can't be destroyed before returning
  QTimer::singleShot(0, this, [stream = std::move(m_stream)] {});
  m_stream.reset();
}
