#pragma once
#include <condition_variable>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <thread>
#include "generated/inference-server.hpp"
#include "vad.hpp"

struct transcribe_session;

namespace inference {

class InferenceService : public inference_gen::AbstractInference {
public:
  InferenceService(inference_gen::RpcTransport &transport, bool useGpu);
  ~InferenceService();

  void load(inference_gen::LoadRequest req,
            std::function<void(std::expected<void, std::string>)> reply) override;
  void transcribe(
      inference_gen::TranscribeRequest req,
      std::function<void(std::expected<inference_gen::TranscribeResponse, std::string>)> reply) override;

private:
  using Job = std::function<void()>;
  using Response = std::expected<inference_gen::TranscribeResponse, std::string>;

  struct SessionDeleter {
    void operator()(transcribe_session *session) const;
  };

  void enqueue(Job job);
  void run();

  VoiceActivityDetector *vad();
  std::expected<void, std::string> ensureLoaded(const std::string &path);
  Response runModel(const inference_gen::TranscribeRequest &req, std::span<const float> pcm);

  std::unique_ptr<transcribe_session, SessionDeleter> m_session;
  std::string m_loadedPath;
  std::optional<VoiceActivityDetector> m_vad;
  bool m_vadTried = false;
  bool m_useGpu = true;

  std::mutex m_mutex;
  std::condition_variable m_wake;
  std::deque<Job> m_jobs;
  bool m_stopping = false;
  std::thread m_worker;
};

} // namespace inference
