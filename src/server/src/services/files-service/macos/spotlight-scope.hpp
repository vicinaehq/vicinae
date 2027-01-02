#pragma once
#include <CoreServices/CoreServices.h>
#include <QString>
#include <vector>

// null when there is no directory to restrict the search to, owned by the caller otherwise
inline CFArrayRef createSpotlightScope(const std::vector<QString> &directories) {
  if (directories.empty()) return nullptr;

  CFMutableArrayRef scope = CFArrayCreateMutable(kCFAllocatorDefault, 0, &kCFTypeArrayCallBacks);
  for (const auto &directory : directories) {
    CFStringRef path = CFStringCreateWithCString(
        kCFAllocatorDefault, qUtf8Printable(directory.size() > 1 ? directory.chopped(1) : directory),
        kCFStringEncodingUTF8);
    CFArrayAppendValue(scope, path);
    CFRelease(path);
  }
  return scope;
}
