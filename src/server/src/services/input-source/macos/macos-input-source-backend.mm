#include <Carbon/Carbon.h>
#include <Foundation/Foundation.h>
#include <algorithm>
#include <cstddef>
#include "services/input-source/macos/macos-input-source-backend.hpp"

namespace {

std::optional<std::string> cfStringToStdString(CFStringRef ref) {
  if (!ref) return std::nullopt;
  const char *const utf8 = [(__bridge NSString *)ref UTF8String];
  if (!utf8 || *utf8 == '\0') return std::nullopt;
  return std::string{utf8};
}

std::optional<std::string> sourceId(TISInputSourceRef source) {
  const auto idRef = static_cast<CFStringRef>(TISGetInputSourceProperty(source, kTISPropertyInputSourceID));
  return cfStringToStdString(idRef);
}

bool isSourceSelectable(TISInputSourceRef source) {
  const auto selectable =
      static_cast<CFBooleanRef>(TISGetInputSourceProperty(source, kTISPropertyInputSourceIsSelectCapable));
  return !selectable || CFBooleanGetValue(selectable);
}

} // namespace

std::vector<InputSource> MacosInputSourceBackend::sources() const {
  std::vector<InputSource> result;

  const CFMutableDictionaryRef filter = CFDictionaryCreateMutable(
      kCFAllocatorDefault, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
  if (!filter) return result;

  CFDictionarySetValue(filter, kTISPropertyInputSourceCategory, kTISCategoryKeyboardInputSource);
  const CFArrayRef list = TISCreateInputSourceList(filter, false);
  CFRelease(filter);

  if (!list) return result;

  const CFIndex count = CFArrayGetCount(list);
  result.reserve(static_cast<std::size_t>(count));

  for (CFIndex i = 0; i < count; ++i) {
    const auto source = (TISInputSourceRef)CFArrayGetValueAtIndex(list, i);
    if (!isSourceSelectable(source)) continue;

    auto id = sourceId(source);
    const auto nameRef =
        static_cast<CFStringRef>(TISGetInputSourceProperty(source, kTISPropertyLocalizedName));
    auto name = cfStringToStdString(nameRef);
    if (!id || !name) continue;

    const bool duplicate =
        std::any_of(result.begin(), result.end(), [&](const InputSource &e) { return e.id == *id; });
    if (!duplicate) { result.emplace_back(InputSource{.id = std::move(*id), .name = std::move(*name)}); }
  }

  CFRelease(list);
  return result;
}

std::optional<std::string> MacosInputSourceBackend::current() const {
  const TISInputSourceRef current = TISCopyCurrentKeyboardInputSource();
  if (!current) return std::nullopt;
  auto id = sourceId(current);
  CFRelease(current);
  return id;
}

std::optional<std::string> MacosInputSourceBackend::asciiCapable() const {
  if (const TISInputSourceRef current = TISCopyCurrentKeyboardInputSource()) {
    const auto flag =
        static_cast<CFBooleanRef>(TISGetInputSourceProperty(current, kTISPropertyInputSourceIsASCIICapable));
    const bool capable = flag && CFBooleanGetValue(flag);
    auto id = sourceId(current);
    CFRelease(current);
    if (capable) return id;
  }

  const TISInputSourceRef ascii = TISCopyCurrentASCIICapableKeyboardInputSource();
  if (!ascii) return std::nullopt;
  auto id = sourceId(ascii);
  CFRelease(ascii);
  return id;
}

bool MacosInputSourceBackend::select(std::string_view id) {
  if (id.empty()) return false;

  NSString *const nsId = [[NSString alloc] initWithBytes:id.data()
                                                  length:id.size()
                                                encoding:NSUTF8StringEncoding];
  if (!nsId) return false;
  const CFStringRef targetId = (__bridge CFStringRef)nsId;

  const CFMutableDictionaryRef filter = CFDictionaryCreateMutable(
      kCFAllocatorDefault, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
  if (!filter) return false;

  CFDictionarySetValue(filter, kTISPropertyInputSourceID, targetId);
  const CFArrayRef list = TISCreateInputSourceList(filter, false);
  CFRelease(filter);

  if (!list) return false;

  bool success = false;
  const CFIndex count = CFArrayGetCount(list);
  for (CFIndex i = 0; i < count; ++i) {
    const auto source = (TISInputSourceRef)CFArrayGetValueAtIndex(list, i);
    if (!isSourceSelectable(source)) continue;
    success = (TISSelectInputSource(source) == noErr);
    break;
  }

  CFRelease(list);
  return success;
}
