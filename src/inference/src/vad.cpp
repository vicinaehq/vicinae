#include "vad.hpp"
#include <algorithm>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <random>
#include <string_view>
#include <system_error>
#include "transcribe.h"
#include "transcribe/vad.h"

extern const unsigned char SILERO_MODEL[];
extern const std::size_t SILERO_MODEL_SIZE;

namespace inference {

namespace {

namespace fs = std::filesystem;

// transcribe.cpp only loads models from a path, so the embedded one has to go through a file.
class EmbeddedModelFile {
public:
  EmbeddedModelFile() {
    std::error_code ec;
    const auto tmp = fs::temp_directory_path(ec);
    if (ec) return;

    std::random_device random;
    auto dir = tmp / std::format("vicinae-vad-{:08x}{:08x}", random(), random());
    // std::ios::noreplace needs a newer libc++ than the one macOS 14 ships, but creating a directory is
    // exclusive, and nobody else can plant a file inside one we own
    if (!fs::create_directory(dir, ec)) return;
    m_dir = std::move(dir);
    fs::permissions(*m_dir, fs::perms::owner_all, ec);
    if (ec) return;

    std::ofstream file(*m_dir / FILE_NAME, std::ios::binary);
    file.write(reinterpret_cast<const char *>(SILERO_MODEL), static_cast<std::streamsize>(SILERO_MODEL_SIZE));
    file.close();
    m_written = !file.fail();
  }

  EmbeddedModelFile(const EmbeddedModelFile &) = delete;
  EmbeddedModelFile &operator=(const EmbeddedModelFile &) = delete;

  ~EmbeddedModelFile() {
    if (!m_dir) return;
    std::error_code ec;
    fs::remove_all(*m_dir, ec);
  }

  bool written() const { return m_written; }
  std::string path() const { return (*m_dir / FILE_NAME).string(); }

private:
  static constexpr std::string_view FILE_NAME = "silero.bin";

  std::optional<fs::path> m_dir;
  bool m_written = false;
};

} // namespace

VoiceActivityDetector::VoiceActivityDetector(Model model, Session session)
    : m_model(std::move(model)), m_session(std::move(session)) {}

VoiceActivityDetector::~VoiceActivityDetector() = default;

void VoiceActivityDetector::Deleter::operator()(transcribe_model *model) const {
  transcribe_model_free(model);
}

void VoiceActivityDetector::Deleter::operator()(transcribe_vad_session *session) const {
  transcribe_vad_session_free(session);
}

std::optional<VoiceActivityDetector> VoiceActivityDetector::create() {
  const EmbeddedModelFile file;
  if (!file.written()) {
    std::cerr << "Failed to write the voice activity detection model\n";
    return std::nullopt;
  }

  transcribe_model_load_params loadParams;
  transcribe_model_load_params_init(&loadParams);
  loadParams.backend = TRANSCRIBE_BACKEND_CPU;
  loadParams.no_mmap = true;

  transcribe_model *rawModel = nullptr;
  if (const auto status = transcribe_model_load_file(file.path().c_str(), &loadParams, &rawModel);
      status != TRANSCRIBE_OK) {
    std::cerr << "Failed to load the voice activity detection model: " << transcribe_status_string(status)
              << '\n';
    return std::nullopt;
  }
  Model model(rawModel);

  transcribe_vad_session *rawSession = nullptr;
  if (const auto status = transcribe_vad_session_init(model.get(), nullptr, &rawSession);
      status != TRANSCRIBE_OK) {
    std::cerr << "Failed to start voice activity detection: " << transcribe_status_string(status) << '\n';
    return std::nullopt;
  }

  return VoiceActivityDetector(std::move(model), Session(rawSession));
}

std::vector<float> VoiceActivityDetector::frameProbabilities(std::span<const float> pcm) {
  const auto frames = pcm.size() / FRAME_SIZE;
  if (frames == 0) return {};

  transcribe_vad_result result;
  transcribe_vad_result_init(&result);

  if (transcribe_vad_run(m_session.get(), pcm.data(), static_cast<int>(frames * FRAME_SIZE), nullptr) !=
          TRANSCRIBE_OK ||
      transcribe_vad_get_result(m_session.get(), &result) != TRANSCRIBE_OK) {
    // never drop audio on a detector failure
    return std::vector<float>(frames, 1.0f);
  }

  const auto probs =
      std::span(transcribe_vad_probs(m_session.get()), static_cast<std::size_t>(result.n_probs));
  return {probs.begin(), probs.end()};
}

std::vector<float> extractSpeech(std::span<const float> pcm, std::span<const float> frameProbabilities,
                                 const SpeechTrimParams &params) {
  constexpr auto FRAME = VoiceActivityDetector::FRAME_SIZE;
  const auto toFrames = [](int ms) {
    return static_cast<std::size_t>(ms) * VoiceActivityDetector::SAMPLE_RATE / 1000 / FRAME;
  };
  const auto minSilence = toFrames(params.minSilenceMs);
  const auto minSpeech = toFrames(params.minSpeechMs);
  const auto pad = toFrames(params.padMs);
  const auto frameCount = frameProbabilities.size();

  struct Segment {
    std::size_t start;
    std::size_t end;
  };

  std::vector<Segment> segments;
  segments.reserve(32);

  std::optional<std::size_t> speechStart;
  std::optional<std::size_t> silenceStart;

  const auto closeSegment = [&](std::size_t end) {
    if (end - *speechStart >= minSpeech) segments.emplace_back(*speechStart, end);
    speechStart.reset();
    silenceStart.reset();
  };

  for (std::size_t frame = 0; frame < frameCount; ++frame) {
    const float prob = frameProbabilities[frame];

    if (!speechStart) {
      if (prob >= params.threshold) speechStart = frame;
      continue;
    }
    if (prob >= params.threshold) {
      silenceStart.reset();
      continue;
    }
    if (!silenceStart) {
      if (prob < params.releaseThreshold) silenceStart = frame;
      continue;
    }
    if (frame - *silenceStart >= minSilence) closeSegment(*silenceStart);
  }
  if (speechStart) closeSegment(silenceStart.value_or(frameCount));

  std::vector<Segment> padded;
  padded.reserve(segments.size());

  for (const auto &segment : segments) {
    const auto start = segment.start > pad ? segment.start - pad : 0;
    const auto end = std::min(segment.end + pad, frameCount);
    if (!padded.empty() && start <= padded.back().end) {
      padded.back().end = end;
    } else {
      padded.emplace_back(start, end);
    }
  }

  std::vector<float> speech;
  std::size_t total = 0;
  for (const auto &segment : padded) {
    total += (segment.end - segment.start) * FRAME;
  }
  speech.reserve(total);

  for (const auto &segment : padded) {
    const auto first = segment.start * FRAME;
    // the trailing partial frame has no probability of its own, so it follows the last full frame
    const auto last = segment.end == frameCount ? pcm.size() : std::min(segment.end * FRAME, pcm.size());
    speech.insert(speech.end(), pcm.begin() + static_cast<std::ptrdiff_t>(first),
                  pcm.begin() + static_cast<std::ptrdiff_t>(last));
  }

  return speech;
}

} // namespace inference
