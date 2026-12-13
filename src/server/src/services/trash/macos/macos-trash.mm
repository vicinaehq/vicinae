#import <AppKit/AppKit.h>
#import <ScriptingBridge/ScriptingBridge.h>

#include <QDebug>
#include <QString>

#include "services/trash/macos/macos-trash.hpp"

@interface VicinaeFinderTrash : SBObject
- (SBElementArray *)items;
- (void)emptySecurity:(BOOL)security;
@end

@interface VicinaeFinder : SBApplication
@property(copy, readonly) VicinaeFinderTrash *trash;
@end

@interface VicinaeFinderErrorHandler : NSObject <SBApplicationDelegate>
@property(strong) NSError *error;
@end

@implementation VicinaeFinderErrorHandler
- (id)eventDidFail:(const AppleEvent *)event withError:(NSError *)error {
  if (!self.error) self.error = error;
  return nil;
}
@end

namespace {

// Apple event timeouts are measured in ticks (60 per second).
constexpr long COUNT_TIMEOUT = 60 * 60;
constexpr long EMPTY_TIMEOUT = 10 * 60 * 60;

VicinaeFinder *finder(VicinaeFinderErrorHandler *errors, long timeout) {
  auto *app = (VicinaeFinder *)[[SBApplication alloc] initWithBundleIdentifier:@"com.apple.finder"];
  app.delegate = errors;
  app.timeout = timeout;
  return app;
}

void logError(const char *action, NSError *error) {
  qWarning() << "Could not" << action << "the Trash through Finder:" << error.code
             << QString::fromNSString(error.localizedDescription);
}

} // namespace

std::optional<std::size_t> MacosTrash::itemCount() const {
  @autoreleasepool {
    @try {
      auto *errors = [VicinaeFinderErrorHandler new];
      auto *app = finder(errors, COUNT_TIMEOUT);
      if (!app) return std::nullopt;

      NSUInteger count = app.trash.items.count;
      if (errors.error) {
        logError("count", errors.error);
        return std::nullopt;
      }
      return count;
    } @catch (NSException *exception) {
      qWarning() << "Could not count the Trash:" << QString::fromNSString(exception.reason);
      return std::nullopt;
    }
  }
}

bool MacosTrash::empty() const {
  @autoreleasepool {
    @try {
      auto *errors = [VicinaeFinderErrorHandler new];
      auto *app = finder(errors, EMPTY_TIMEOUT);
      if (!app) return false;

      // Finder otherwise asks for its own confirmation; ours was already given.
      app.sendMode = kAEWaitReply | kAENeverInteract;
      [app.trash emptySecurity:NO];
      if (errors.error) {
        logError("empty", errors.error);
        return false;
      }
      return true;
    } @catch (NSException *exception) {
      qWarning() << "Could not empty the Trash:" << QString::fromNSString(exception.reason);
      return false;
    }
  }
}

bool MacosTrash::open() const {
  @autoreleasepool {
    NSURL *url = [NSFileManager.defaultManager URLForDirectory:NSTrashDirectory
                                                      inDomain:NSUserDomainMask
                                             appropriateForURL:nil
                                                        create:NO
                                                         error:nil];
    return url && [NSWorkspace.sharedWorkspace openURL:url];
  }
}
