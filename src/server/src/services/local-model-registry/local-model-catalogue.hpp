#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <string_view>
#include <QCoreApplication>
#include <QString>
#include <QColor>
#include "services/ai/ai-capability.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "theme/colors.hpp"
#include "ui/image/url.hpp"

enum class LocalModelVendor : std::uint8_t { OpenAI, Nvidia, Moondream, Cohere };

/**
 * A model Vicinae can download and run itself.
 */
struct LocalModelInfo {
  std::string_view id;
  std::string_view name;
  const char *description;
  const char *languages = nullptr;
  LocalModelVendor vendor;
  AI::Capabilities caps = 0;
  bool recommended = false;
  std::string_view repo;
  std::string_view revision;
  std::string_view file;
  std::string_view quantization;
  std::uint64_t size;
  std::string_view sha256;
};

namespace LocalModelCatalogue {

constexpr auto TRANSLATION_CONTEXT = "LocalModelCatalogue";

// Registered with lupdate as an alias of QT_TRANSLATE_NOOP in the translations target.
#define LOCAL_MODEL_TR(text) QT_TRANSLATE_NOOP("LocalModelCatalogue", text)

constexpr auto WHISPER_REPO = std::string_view("ggerganov/whisper.cpp");
constexpr auto WHISPER_REVISION = std::string_view("5359861c739e955e79d9a303bcbc70fb988958b1");
constexpr auto PARAKEET_REPO = std::string_view("handy-computer/parakeet-tdt-0.6b-v3-gguf");
constexpr auto PARAKEET_REVISION = std::string_view("d8d8c32cb2017c57e5307767343e97870f8a7f53");
constexpr auto PARAKEET_ULTRA_REPO = std::string_view("handy-computer/parakeet-ultra-gguf");
constexpr auto PARAKEET_ULTRA_REVISION = std::string_view("a1539be1b849ea7463b88343e5277b373d0c4ea9");
constexpr auto COHERE_REPO = std::string_view("handy-computer/cohere-transcribe-2.0-gguf");
constexpr auto COHERE_REVISION = std::string_view("c5ee570b152bafdede71a08da15a10526d889209");
constexpr auto COHERE_NANO_REPO = std::string_view("handy-computer/cohere-transcribe-2.0-nano-gguf");
constexpr auto COHERE_NANO_REVISION = std::string_view("e964315c3683c5c767418452ccce0819f455ac11");

// clang-format off
constexpr auto ENTRIES = std::to_array<LocalModelInfo>({
  {
    .id = "cohere-transcribe-2.0-q8_0",
    .name = "Cohere Transcribe 2",
    .description = LOCAL_MODEL_TR("Larger and more accurate than Nano. Leaves out filler words. GPU strongly recommended."),
        .languages = LOCAL_MODEL_TR("English and 13 other languages"),
    .vendor = LocalModelVendor::Cohere,
    .caps = AI::Capability::Transcription,
    .recommended = true,
    .repo = COHERE_REPO,
    .revision = COHERE_REVISION,
    .file = "cohere-transcribe-2.0-Q8_0.gguf",
        .quantization = "q8_0",
    .size = 2352361856,
    .sha256 = "5541edf296d1c2eac72aa299d653ad750dc1161c8986e1a3df560c3f1507d9ca",
  },
  {
    .id = "cohere-transcribe-2.0-nano-q8_0",
    .name = "Cohere Transcribe 2 Nano",
    .description = LOCAL_MODEL_TR("Small and accurate. Leaves out filler words. Set the dictation language for best results on short recordings."),
        .languages = LOCAL_MODEL_TR("English and 13 other languages"),
    .vendor = LocalModelVendor::Cohere,
    .caps = AI::Capability::Transcription,
    .repo = COHERE_NANO_REPO,
    .revision = COHERE_NANO_REVISION,
    .file = "cohere-transcribe-2.0-nano-Q8_0.gguf",
        .quantization = "q8_0",
    .size = 527797280,
    .sha256 = "2afb16bce03e75f2c25aefc3dbc0eaba8734a98a6ddb3bba50147d6b6fcbcd89",
  },
  {
    .id = "parakeet-ultra-q8_0",
    .name = "Parakeet Ultra",
    .description = LOCAL_MODEL_TR("Parakeet v3 with extra training by Moondream. Same speed and languages, slightly more accurate."),
        .languages = LOCAL_MODEL_TR("English and 24 European languages"),
    .vendor = LocalModelVendor::Moondream,
    .caps = AI::Capability::Transcription,
    .repo = PARAKEET_ULTRA_REPO,
    .revision = PARAKEET_ULTRA_REVISION,
    .file = "parakeet-ultra-Q8_0.gguf",
        .quantization = "q8_0",
    .size = 740363168,
    .sha256 = "007a59761e9258779f189df396b50d12b83bb5b79e66df4b955c230d2f2a0a59",
  },
  {
    .id = "parakeet-tdt-0.6b-v3-q8_0",
    .name = "Parakeet v3",
    .description = LOCAL_MODEL_TR("Very fast, comfortable on CPU. English and 24 other European languages, detected automatically."),
        .languages = LOCAL_MODEL_TR("English and 24 European languages"),
    .vendor = LocalModelVendor::Nvidia,
    .caps = AI::Capability::Transcription,
    .repo = PARAKEET_REPO,
    .revision = PARAKEET_REVISION,
    .file = "parakeet-tdt-0.6b-v3-Q8_0.gguf",
        .quantization = "q8_0",
    .size = 739508576,
    .sha256 = "5859f77944efcd8eafa23a6350731960b2b55b2203df51f319665c807d802cc7",
  },
  {
    .id = "parakeet-tdt-0.6b-v3-f16",
    .name = "Parakeet v3 (full precision)",
    .description = LOCAL_MODEL_TR("Full precision Parakeet. Same languages, twice the size of the compact file."),
        .languages = LOCAL_MODEL_TR("English and 24 European languages"),
    .vendor = LocalModelVendor::Nvidia,
    .caps = AI::Capability::Transcription,
    .repo = PARAKEET_REPO,
    .revision = PARAKEET_REVISION,
    .file = "parakeet-tdt-0.6b-v3-F16.gguf",
        .quantization = "f16",
    .size = 1255869856,
    .sha256 = "d9ec7e2c39da7b4fec3e01e71e82c7f7bbe97741e08c0c054091bf3d520a41d3",
  },
  {
    .id = "whisper-large-v3-turbo-q5_0",
    .name = "Whisper Large v3 Turbo (compact)",
    .description = LOCAL_MODEL_TR("Near large-v3 accuracy in every language, several times faster. Needs a GPU for comfortable dictation."),
        .languages = LOCAL_MODEL_TR("About 100 languages"),
    .vendor = LocalModelVendor::OpenAI,
    .caps = AI::Capability::Transcription,
    .repo = WHISPER_REPO,
    .revision = WHISPER_REVISION,
    .file = "ggml-large-v3-turbo-q5_0.bin",
        .quantization = "q5_0",
    .size = 574041195,
    .sha256 = "394221709cd5ad1f40c46e6031ca61bce88931e6e088c188294c6d5a55ffa7e2",
  },
  {
    .id = "whisper-large-v3-turbo",
    .name = "Whisper Large v3 Turbo",
    .description = LOCAL_MODEL_TR("Full precision turbo. Marginally better than the compact file at three times the size."),
        .languages = LOCAL_MODEL_TR("About 100 languages"),
    .vendor = LocalModelVendor::OpenAI,
    .caps = AI::Capability::Transcription,
    .repo = WHISPER_REPO,
    .revision = WHISPER_REVISION,
    .file = "ggml-large-v3-turbo.bin",
        .quantization = "f16",
    .size = 1624555275,
    .sha256 = "1fc70f774d38eb169993ac391eea357ef47c88757ef72ee5943879b7e8e2bc69",
  },
  {
    .id = "whisper-large-v3-q5_0",
    .name = "Whisper Large v3",
    .description = LOCAL_MODEL_TR("Best accuracy outside English. Slower than turbo, GPU strongly recommended."),
        .languages = LOCAL_MODEL_TR("About 100 languages"),
    .vendor = LocalModelVendor::OpenAI,
    .caps = AI::Capability::Transcription,
    .repo = WHISPER_REPO,
    .revision = WHISPER_REVISION,
    .file = "ggml-large-v3-q5_0.bin",
        .quantization = "q5_0",
    .size = 1081140203,
    .sha256 = "d75795ecff3f83b5faa89d1900604ad8c780abd5739fae406de19f23ecd98ad1",
  },
  {
    .id = "whisper-small-q5_1",
    .name = "Whisper Small",
    .description = LOCAL_MODEL_TR("Lightweight multilingual model. Usable on CPU-only machines with a good microphone."),
        .languages = LOCAL_MODEL_TR("About 100 languages"),
    .vendor = LocalModelVendor::OpenAI,
    .caps = AI::Capability::Transcription,
    .repo = WHISPER_REPO,
    .revision = WHISPER_REVISION,
    .file = "ggml-small-q5_1.bin",
        .quantization = "q5_1",
    .size = 190085487,
    .sha256 = "ae85e4a935d7a567bd102fe55afc16bb595bdb618e11b2fc7591bc08120411bb",
  },
  {
    .id = "whisper-small.en-q5_1",
    .name = "Whisper Small (English)",
    .description = LOCAL_MODEL_TR("Lightweight English-only model. Slightly more accurate than the multilingual small model for English."),
        .languages = LOCAL_MODEL_TR("English"),
    .vendor = LocalModelVendor::OpenAI,
    .caps = AI::Capability::Transcription,
    .repo = WHISPER_REPO,
    .revision = WHISPER_REVISION,
    .file = "ggml-small.en-q5_1.bin",
        .quantization = "q5_1",
    .size = 190098681,
    .sha256 = "bfdff4894dcb76bbf647d56263ea2a96645423f1669176f4844a1bf8e478ad30",
  },
});
// clang-format on

constexpr std::span<const LocalModelInfo> entries() { return ENTRIES; }

constexpr const LocalModelInfo *find(std::string_view id) {
  auto it = std::ranges::find(ENTRIES, id, &LocalModelInfo::id);
  return it == ENTRIES.end() ? nullptr : &*it;
}

constexpr bool hasUniqueIds() {
  for (std::size_t i = 0; i < ENTRIES.size(); ++i) {
    for (std::size_t j = i + 1; j < ENTRIES.size(); ++j) {
      if (ENTRIES[i].id == ENTRIES[j].id || ENTRIES[i].file == ENTRIES[j].file) return false;
    }
  }
  return true;
}

constexpr bool hasValidChecksums() {
  return std::ranges::all_of(ENTRIES,
                             [](const LocalModelInfo &m) { return m.sha256.size() == 64 && m.size > 0; });
}

static_assert(hasUniqueIds(), "local model catalogue ids and file names must be unique");
static_assert(hasValidChecksums(), "local model catalogue entries need a sha256 and a size");

inline ImageURL vendorIcon(LocalModelVendor vendor) {
  switch (vendor) {
  case LocalModelVendor::OpenAI:
    return ImageURL::builtin(BuiltinIcon::Openai)
        .setBackgroundTint(QColor(Qt::white))
        .setFill(QColor(Qt::black));
  case LocalModelVendor::Nvidia:
    return ImageURL::builtin(BuiltinIcon::Microphone)
        .setBackgroundTint(QColor(0x76, 0xB9, 0x00))
        .setFill(QColor(Qt::white));
  case LocalModelVendor::Moondream:
    return ImageURL::builtin(BuiltinIcon::Microphone)
        .setBackgroundTint(QColor(Qt::black))
        .setFill(QColor(Qt::white));
  case LocalModelVendor::Cohere:
    return ImageURL::builtin(BuiltinIcon::Microphone)
        .setBackgroundTint(QColor(0xFF, 0x77, 0x59))
        .setFill(QColor(Qt::white));
  }

  return ImageURL::builtin(BuiltinIcon::Microphone);
}

inline QString translatedDescription(const LocalModelInfo &model) {
  return QCoreApplication::translate(TRANSLATION_CONTEXT, model.description);
}

} // namespace LocalModelCatalogue
