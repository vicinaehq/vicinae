#pragma once
#include <CoreServices/CoreServices.h>
#include <filesystem>
#include <vector>

// null when there is no directory to restrict the search to, owned by the caller otherwise
inline CFArrayRef createSpotlightScope(const std::vector<std::filesystem::path> &directories) {
  if (directories.empty()) return nullptr;

  CFMutableArrayRef scope = CFArrayCreateMutable(kCFAllocatorDefault, 0, &kCFTypeArrayCallBacks);

  for (const auto &directory : directories) {
    CFStringRef path =
        CFStringCreateWithCString(kCFAllocatorDefault, directory.c_str(), kCFStringEncodingUTF8);
    if (!path) continue;
    CFArrayAppendValue(scope, path);
    CFRelease(path);
  }

  return scope;
}
