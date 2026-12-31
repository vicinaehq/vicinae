#pragma once
#include <cstddef>
#include <memory>
#include <optional>
#include <span>
#include <vector>

struct transcribe_model;
struct transcribe_vad_session;

namespace inference {

class VoiceActivityDetector {
public:
  static constexpr int SAMPLE_RATE = 16000;
  // Window size of the bundled Silero model. Must match the n_window stored in its ggml header.
  static constexpr std::size_t FRAME_SIZE = 512;

  static std::optional<VoiceActivityDetector> create();

  VoiceActivityDetector(VoiceActivityDetector &&) noexcept = default;
  VoiceActivityDetector &operator=(VoiceActivityDetector &&) noexcept = default;
  ~VoiceActivityDetector();

  std::vector<float> frameProbabilities(std::span<const float> pcm);

private:
  struct Deleter {
    void operator()(transcribe_model *model) const;
    void operator()(transcribe_vad_session *session) const;
  };
  using Model = std::unique_ptr<transcribe_model, Deleter>;
  using Session = std::unique_ptr<transcribe_vad_session, Deleter>;

  VoiceActivityDetector(Model model, Session session);

  // the session must be destroyed before its model
  Model m_model;
  Session m_session;
};

struct SpeechTrimParams {
  float threshold = 0.5f;
  float releaseThreshold = 0.35f;
  int minSilenceMs = 300;
  int minSpeechMs = 150;
  // Silence kept on each side of a speech segment; consecutive segments closer than twice this are
  // left untouched, so pauses are capped rather than removed, which is important as pauses encode
  // speech punctuation.
  int padMs = 250;
};

/**
 * Returns the speech-only portion of `pcm`, using one probability per FRAME_SIZE samples.
 * An empty result means no speech was detected at all.
 */
std::vector<float> extractSpeech(std::span<const float> pcm, std::span<const float> frameProbabilities,
                                 const SpeechTrimParams &params = {});

} // namespace inference
