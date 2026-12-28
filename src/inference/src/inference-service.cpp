#include "inference-service.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <format>
#include <iostream>
#include <vector>
#include "transcribe.h"

namespace inference {

namespace {

std::vector<float> toF32(const std::vector<double> &samples) {
  std::vector<float> pcm;
  pcm.reserve(samples.size());
  for (const double sample : samples) {
    pcm.emplace_back(static_cast<float>(sample));
  }
  return pcm;
}

void log(std::string_view message) { std::cerr << message << '\n' << std::flush; }

class Stopwatch {
public:
  std::int64_t lapMs() {
    const auto now = std::chrono::steady_clock::now();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - m_last).count();
    m_last = now;
    return ms;
  }

private:
  std::chrono::steady_clock::time_point m_last = std::chrono::steady_clock::now();
};

bool supportsLanguage(const transcribe_model *model, std::string_view language) {
  transcribe_capabilities caps;
  transcribe_capabilities_init(&caps);
  if (transcribe_model_get_capabilities(model, &caps) != TRANSCRIBE_OK) return false;
  return std::ranges::contains(std::span(caps.languages, static_cast<std::size_t>(caps.n_languages)),
                               language, [](const char *code) { return std::string_view{code}; });
}

} // namespace

void InferenceService::SessionDeleter::operator()(transcribe_session *session) const {
  transcribe_session_free(session);
}

InferenceService::InferenceService(inference_gen::RpcTransport &transport, bool useGpu)
    : AbstractInference(transport), m_useGpu(useGpu), m_worker([this]() { run(); }) {}

InferenceService::~InferenceService() {
  {
    std::scoped_lock const lock(m_mutex);
    m_stopping = true;
  }
  m_wake.notify_all();
  if (m_worker.joinable()) m_worker.join();
}

void InferenceService::enqueue(Job job) {
  {
    std::scoped_lock const lock(m_mutex);
    m_jobs.emplace_back(std::move(job));
  }
  m_wake.notify_one();
}

void InferenceService::run() {
  transcribe_init_backends_default();

  while (true) {
    Job job;
    {
      std::unique_lock lock(m_mutex);
      m_wake.wait(lock, [this]() { return m_stopping || !m_jobs.empty(); });
      if (m_stopping) return;
      job = std::move(m_jobs.front());
      m_jobs.pop_front();
    }
    job();
  }
}

void InferenceService::load(inference_gen::LoadRequest req,
                            std::function<void(std::expected<void, std::string>)> reply) {
  enqueue([this, req = std::move(req), reply = std::move(reply)]() { reply(ensureLoaded(req.path)); });
}

void InferenceService::transcribe(inference_gen::TranscribeRequest req, std::function<void(Response)> reply) {
  const auto queued = std::chrono::steady_clock::now();
  enqueue([this, req = std::move(req), reply = std::move(reply), queued]() {
    Stopwatch watch;
    const auto waitedMs =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - queued)
            .count();
    const auto inputSamples = req.samples.size();
    auto pcm = toF32(req.samples);
    std::string vadStats;
    if (auto *detector = vad()) {
      const auto probs = detector->frameProbabilities(pcm);
      const auto maxProb = probs.empty() ? 0.0f : *std::ranges::max_element(probs);
      const auto speechFrames = std::ranges::count_if(probs, [](float p) { return p >= 0.5f; });
      vadStats = std::format("vad {}/{} speech frames, max prob {:.3f}", speechFrames, probs.size(), maxProb);
      pcm = extractSpeech(pcm, probs);
    }
    const auto vadMs = watch.lapMs();
    if (pcm.empty()) {
      log(std::format("transcribe: no speech detected ({})", vadStats));
      reply(inference_gen::TranscribeResponse{});
      return;
    }

    if (auto loaded = ensureLoaded(req.path); !loaded) {
      reply(std::unexpected(loaded.error()));
      return;
    }
    const auto loadMs = watch.lapMs();

    auto response = runModel(req, pcm);
    const auto inferMs = watch.lapMs();

    log(std::format(
        "transcribe: {:.2f} s -> {:.2f} s, queued {} ms, vad {} ms, load {} ms, inference {} ms, {}",
        inputSamples / 16000.0, pcm.size() / 16000.0, waitedMs, vadMs, loadMs, inferMs, vadStats));
    reply(std::move(response));
  });
}

VoiceActivityDetector *InferenceService::vad() {
  if (!m_vadTried) {
    m_vadTried = true;
    m_vad = VoiceActivityDetector::create();
  }
  return m_vad ? &*m_vad : nullptr;
}

std::expected<void, std::string> InferenceService::ensureLoaded(const std::string &path) {
  if (m_session && m_loadedPath == path) return {};
  m_session.reset();

  log(std::format("loading model {}", path));

  Stopwatch watch;
  transcribe_model_load_params params;
  transcribe_model_load_params_init(&params);
  params.backend = m_useGpu ? TRANSCRIBE_BACKEND_AUTO : TRANSCRIBE_BACKEND_CPU_ACCEL;

  transcribe_session *session = nullptr;
  if (const auto status = transcribe_open(path.c_str(), &params, nullptr, &session);
      status != TRANSCRIBE_OK) {
    return std::unexpected(
        std::format("Failed to load model {}: {}", path, transcribe_status_string(status)));
  }

  m_session.reset(session);
  m_loadedPath = path;
  log(std::format("loaded model in {} ms on {}", watch.lapMs(),
                  transcribe_model_backend(transcribe_get_model(session))));
  return {};
}

InferenceService::Response InferenceService::runModel(const inference_gen::TranscribeRequest &req,
                                                      std::span<const float> pcm) {
  auto *session = m_session.get();
  const auto *model = transcribe_get_model(session);

  transcribe_run_params params;
  transcribe_run_params_init(&params);

  if (req.language) {
    if (supportsLanguage(model, *req.language)) {
      params.language = req.language->c_str();
    } else {
      log(std::format("model does not support language {}, detecting it instead", *req.language));
    }
  }

  std::vector<const char *> vocabulary;
  if (transcribe_model_supports(model, TRANSCRIBE_FEATURE_VOCABULARY)) {
    vocabulary.reserve(req.vocabulary.size());
    for (const auto &term : req.vocabulary) {
      vocabulary.emplace_back(term.c_str());
    }
    params.vocabulary = vocabulary.data();
    params.n_vocabulary = static_cast<std::int32_t>(vocabulary.size());
  }

  if (transcribe_model_supports(model, TRANSCRIBE_FEATURE_TRANSCRIPT_STYLE)) {
    params.transcript_style = TRANSCRIBE_TRANSCRIPT_STYLE_CLEAN;
  }

  const auto status = transcribe_run(session, pcm.data(), static_cast<int>(pcm.size()), &params);
  // the text up to the cut is still worth returning
  const bool truncated =
      status == TRANSCRIBE_ERR_OUTPUT_TRUNCATED || status == TRANSCRIBE_ERR_OUTPUT_REPETITION;
  if (status != TRANSCRIBE_OK && !truncated) {
    return std::unexpected(std::format("Failed to transcribe: {}", transcribe_status_string(status)));
  }
  if (truncated) log(std::format("transcript was cut short: {}", transcribe_status_string(status)));

  inference_gen::TranscribeResponse response{.text = transcribe_full_text(session)};
  if (const std::string_view language = transcribe_detected_language(session); !language.empty()) {
    response.language = language;
  }
  return response;
}

} // namespace inference
