#pragma once
#include <QtGlobal>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

struct InputSourceEntry {
  std::string id;
  std::string name;
};

namespace InputSource {

#ifdef Q_OS_MACOS
std::vector<InputSourceEntry> available();
std::optional<std::string> currentId();
std::optional<std::string> asciiCapableId();
bool isCurrentAsciiCapable();
bool select(std::string_view id);
#else
inline std::vector<InputSourceEntry> available() { return {}; }
inline std::optional<std::string> currentId() { return std::nullopt; }
inline std::optional<std::string> asciiCapableId() { return std::nullopt; }
inline bool isCurrentAsciiCapable() { return false; }
inline bool select(std::string_view) { return false; }
#endif

} // namespace InputSource
