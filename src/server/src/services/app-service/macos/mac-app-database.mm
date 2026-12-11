#include "mac-app-database.hpp"
#include "services/app-service/abstract-app-db.hpp"
#include "services/app-service/app-data.hpp"
#include "services/permissions/macos-permission-service.hpp"

#import <AppKit/AppKit.h>
#import <Foundation/Foundation.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#include <qlogging.h>
#include <QDebug>
#include <QUrl>

#include <algorithm>
#include <fstream>
#include <set>
#include <sys/stat.h>

namespace fs = std::filesystem;

namespace {

NSString *toNSString(const QString &s) {
  return [NSString stringWithCharacters:reinterpret_cast<const unichar *>(s.utf16()) length:s.size()];
}

NSString *toNSString(const fs::path &p) { return [NSString stringWithUTF8String:p.c_str()]; }

QString bundleIdentifierAt(NSURL *url) {
  if (!url) return {};
  NSDictionary *info = CFBridgingRelease(CFBundleCopyInfoDictionaryInDirectory((__bridge CFURLRef)url));
  NSString *bundleId = info[@"CFBundleIdentifier"];
  return bundleId ? QString::fromNSString(bundleId) : QString();
}

enum class TargetKind { Unknown, Url, Path, Uti };

struct ClassifiedTarget {
  TargetKind kind = TargetKind::Unknown;
  QString normalized;
};

ClassifiedTarget classifyTarget(const QString &target) {
  if (target.isEmpty()) return {};

  if (target.contains(QStringLiteral("://"))) return {TargetKind::Url, target};

  bool const looksLikePath =
      target.startsWith('/') || target.startsWith('~') || target.startsWith("./") || target.startsWith("../");

  if (looksLikePath) {
    @autoreleasepool {
      NSString *expanded = [[NSString stringWithCharacters:reinterpret_cast<const unichar *>(target.utf16())
                                                    length:target.size()] stringByExpandingTildeInPath];
      return {TargetKind::Path, QString::fromNSString(expanded)};
    }
  }

  std::error_code ec;
  if (fs::exists(target.toStdString(), ec)) return {TargetKind::Path, target};

  if (target.contains('.') && !target.contains(' ')) return {TargetKind::Uti, target};

  return {};
}

void collectEmbeddedApps(const fs::path &bundle, std::vector<fs::path> &out) {
  std::error_code ec;
  fs::path const embeddedDir = bundle / "Contents" / "Applications";
  if (!fs::is_directory(embeddedDir, ec)) return;

  for (const auto &entry :
       fs::directory_iterator(embeddedDir, fs::directory_options::skip_permission_denied, ec)) {
    if (entry.path().filename().string().ends_with(".app")) { out.emplace_back(entry.path()); }
  }
}

std::vector<fs::path> collectAppPaths(const std::vector<fs::path> &roots) {
  std::vector<fs::path> paths;

  auto addBundle = [&](const fs::path &bundle) {
    paths.emplace_back(bundle);
    collectEmbeddedApps(bundle, paths);
  };

  for (const auto &root : roots) {
    std::error_code ec;
    if (!fs::is_directory(root, ec)) continue;

    fs::recursive_directory_iterator it(
        root, fs::directory_options::skip_permission_denied | fs::directory_options::follow_directory_symlink,
        ec);
    fs::recursive_directory_iterator const end;
    if (ec) continue;

    while (it != end) {
      const auto path = it->path();

      if (path.filename().string().ends_with(".app")) {
        addBundle(path);
        it.disable_recursion_pending();
      } else if (it.depth() >= 1) {
        it.disable_recursion_pending();
      }

      it.increment(ec);
      if (ec) ec.clear();
    }
  }

  addBundle("/System/Library/CoreServices/Finder.app");

  return paths;
}

std::string shellQuote(const QString &arg) {
  std::string s = arg.toStdString();
  std::string out = "'";
  out.reserve(s.size() + 2);
  for (char c : s) {
    if (c == '\'') {
      out += "'\\''";
    } else {
      out += c;
    }
  }
  out += '\'';
  return out;
}

} // namespace

MacAppDatabase::MacAppDatabase() { scan(); }

std::vector<fs::path> MacAppDatabase::defaultSearchPaths() const {
  std::vector<fs::path> paths;
  paths.reserve(4);
  paths.emplace_back("/Applications");
  paths.emplace_back("/System/Applications");
  paths.emplace_back("/System/Library/CoreServices/Applications");
  if (const char *home = std::getenv("HOME")) { paths.emplace_back(fs::path(home) / "Applications"); }
  return paths;
}

std::vector<fs::path> MacAppDatabase::searchPaths() const {
  std::vector<fs::path> paths;
  auto defaults = defaultSearchPaths();

  paths.reserve(defaults.size() + m_extraSearchPaths.size());
  // User-added paths have the highest priority: apps found there win id conflicts
  paths.insert(paths.end(), m_extraSearchPaths.begin(), m_extraSearchPaths.end());
  paths.insert(paths.end(), defaults.begin(), defaults.end());

  return paths;
}

void MacAppDatabase::applyPreferences(const AppPreferences &preferences) {
  std::vector<fs::path> extra;

  extra.reserve(preferences.paths.size());
  for (const auto &path : preferences.paths) {
    if (!path.empty()) extra.emplace_back(path);
  }

  if (extra == m_extraSearchPaths) return;
  m_extraSearchPaths = std::move(extra);
  emit changed();
}

bool MacAppDatabase::scan() {
  m_apps.clear();
  m_appsById.clear();

  auto scanned = collectAppPaths(searchPaths());
  m_apps.reserve(scanned.size());

  std::set<std::pair<dev_t, ino_t>> seenBundles;

  for (const auto &path : scanned) {
    struct stat st{};
    if (stat(path.c_str(), &st) == 0 && !seenBundles.emplace(st.st_dev, st.st_ino).second) continue;

    auto app = MacApplication::fromBundle(path);
    if (!app) continue;

    // Another copy of an already listed app (e.g. a second version): keyed by path, as the first keeps the
    // bundle identifier.
    if (m_appsById.contains(app->id())) {
      std::error_code ec;
      auto const canonical = fs::canonical(path, ec);
      if (ec) continue;
      app->setId(MacApplication::pathId(canonical));
    }

    if (!m_appsById.emplace(app->id(), app).second) continue;
    m_apps.emplace_back(std::move(app));
  }

  return !m_apps.empty();
}

bool MacAppDatabase::launch(const AbstractApplication &app, const std::vector<QString> &args) const {
  fs::path const bundlePath = app.path();
  std::error_code ec;
  if (!fs::exists(bundlePath, ec)) {
    qWarning() << "Bundle does not exist:" << bundlePath.c_str();
    return false;
  }

  @autoreleasepool {
    NSURL *bundleURL = [NSURL fileURLWithPath:toNSString(bundlePath)];
    if (!bundleURL) return false;

    NSWorkspace *ws = [NSWorkspace sharedWorkspace];
    NSWorkspaceOpenConfiguration *cfg = [NSWorkspaceOpenConfiguration configuration];

    if (args.empty()) {
      [ws openApplicationAtURL:bundleURL configuration:cfg completionHandler:nil];
    } else {
      NSMutableArray<NSURL *> *urls = [NSMutableArray arrayWithCapacity:args.size()];
      for (const QString &arg : args) {
        QUrl const q(arg);
        NSURL *u = nil;
        if (!q.scheme().isEmpty() && q.scheme() != QStringLiteral("file")) {
          u = [NSURL URLWithString:toNSString(QString::fromUtf8(q.toEncoded()))];
        } else {
          QString const p = q.isLocalFile() ? q.toLocalFile() : arg;
          u = [NSURL fileURLWithPath:toNSString(p)];
        }
        if (u) [urls addObject:u];
      }
      [ws openURLs:urls withApplicationAtURL:bundleURL configuration:cfg completionHandler:nil];
    }
  }
  return true;
}

bool MacAppDatabase::launchTerminalCommand(const std::vector<QString> &cmdline,
                                           const LaunchTerminalCommandOptions &opts) const {
  if (cmdline.empty()) return false;

  std::string script = "#!/bin/bash\n";

  if (opts.title) {
    script += "printf '\\033]0;%s\\007' ";
    script += shellQuote(*opts.title);
    script += '\n';
  }

  if (opts.workingDirectory) {
    script += "cd ";
    script += shellQuote(*opts.workingDirectory);
    script += " || exit 1\n";
  }

  bool first = true;
  for (const auto &arg : cmdline) {
    if (!first) script += ' ';
    script += shellQuote(arg);
    first = false;
  }
  script += '\n';

  if (opts.hold) { script += "echo; read -n 1 -s -r -p 'Press any key to close...'\n"; }

  fs::path const scriptPath =
      fs::path(QString::fromNSString(NSTemporaryDirectory()).toStdString()) /
      (QString("vicinae-%1.command").arg(QString::fromNSString([[NSUUID UUID] UUIDString])).toStdString());

  {
    std::ofstream ofs(scriptPath);
    if (!ofs) {
      qWarning() << "Failed to write terminal script to" << scriptPath.c_str();
      return false;
    }
    ofs << script;
  }

  std::error_code ec;
  fs::permissions(scriptPath, fs::perms::owner_exec, fs::perm_options::add, ec);
  if (ec) {
    qWarning() << "Failed to chmod terminal script:" << ec.message().c_str();
    return false;
  }

  // Pinned to Terminal.app; opts.emulator ignored.
  @autoreleasepool {
    NSURL *scriptURL = [NSURL fileURLWithPath:toNSString(scriptPath)];
    NSWorkspace *ws = [NSWorkspace sharedWorkspace];
    NSURL *terminalURL = [ws URLForApplicationWithBundleIdentifier:@"com.apple.Terminal"];
    if (!terminalURL) {
      qWarning() << "Terminal.app not found";
      return false;
    }
    NSWorkspaceOpenConfiguration *cfg = [NSWorkspaceOpenConfiguration configuration];
    [ws openURLs:@[ scriptURL ] withApplicationAtURL:terminalURL configuration:cfg completionHandler:nil];
  }

  return true;
}

namespace {

NSArray<NSURL *> *appURLsForTarget(NSWorkspace *ws, const ClassifiedTarget &t) {
  switch (t.kind) {
  case TargetKind::Url: {
    NSURL *url = [NSURL URLWithString:toNSString(t.normalized)];
    return url ? [ws URLsForApplicationsToOpenURL:url] : nil;
  }
  case TargetKind::Path: {
    NSURL *url = [NSURL fileURLWithPath:toNSString(t.normalized)];
    return url ? [ws URLsForApplicationsToOpenURL:url] : nil;
  }
  case TargetKind::Uti: {
    UTType *ut = [UTType typeWithIdentifier:toNSString(t.normalized)];
    return ut ? [ws URLsForApplicationsToOpenContentType:ut] : nil;
  }
  case TargetKind::Unknown:
    return nil;
  }
  return nil;
}

NSURL *defaultAppURLForTarget(NSWorkspace *ws, const ClassifiedTarget &t) {
  switch (t.kind) {
  case TargetKind::Url: {
    NSURL *url = [NSURL URLWithString:toNSString(t.normalized)];
    return url ? [ws URLForApplicationToOpenURL:url] : nil;
  }
  case TargetKind::Path: {
    NSURL *url = [NSURL fileURLWithPath:toNSString(t.normalized)];
    return url ? [ws URLForApplicationToOpenURL:url] : nil;
  }
  case TargetKind::Uti: {
    UTType *ut = [UTType typeWithIdentifier:toNSString(t.normalized)];
    return ut ? [ws URLForApplicationToOpenContentType:ut] : nil;
  }
  case TargetKind::Unknown:
    return nil;
  }
  return nil;
}

} // namespace

std::vector<MacAppDatabase::AppPtr> MacAppDatabase::findOpeners(const Target &target) const {
  auto const classified = classifyTarget(target);
  std::vector<QString> ids;

  @autoreleasepool {
    NSArray<NSURL *> *urls = appURLsForTarget([NSWorkspace sharedWorkspace], classified);
    if (urls) {
      ids.reserve(urls.count);
      for (NSURL *u in urls) {
        auto id = bundleIdentifierAt(u);
        if (!id.isEmpty()) ids.emplace_back(std::move(id));
      }
    }
  }

  std::vector<AppPtr> result;
  result.reserve(ids.size());
  for (const auto &id : ids) {
    if (auto app = findById(id)) result.emplace_back(std::move(app));
  }
  return result;
}

MacAppDatabase::AppPtr MacAppDatabase::findDefaultOpener(const Target &target) const {
  auto const classified = classifyTarget(target);
  QString id;

  @autoreleasepool {
    NSURL *appURL = defaultAppURLForTarget([NSWorkspace sharedWorkspace], classified);
    id = bundleIdentifierAt(appURL);
  }

  return id.isEmpty() ? nullptr : findById(id);
}

std::vector<MacAppDatabase::AppPtr> MacAppDatabase::findOpenersForMime(const QString &mime) const {
  std::vector<QString> ids;

  @autoreleasepool {
    UTType *type = [UTType typeWithMIMEType:toNSString(mime)];
    NSArray<NSURL *> *urls =
        type ? [[NSWorkspace sharedWorkspace] URLsForApplicationsToOpenContentType:type] : nil;
    if (urls) {
      ids.reserve(urls.count);
      for (NSURL *u in urls) {
        auto id = bundleIdentifierAt(u);
        if (!id.isEmpty()) ids.emplace_back(std::move(id));
      }
    }
  }

  std::vector<AppPtr> result;
  result.reserve(ids.size());
  for (const auto &id : ids) {
    if (auto app = findById(id)) result.emplace_back(std::move(app));
  }
  return result;
}

MacAppDatabase::AppPtr MacAppDatabase::findDefaultOpenerForMime(const QString &mime) const {
  QString id;

  @autoreleasepool {
    UTType *type = [UTType typeWithMIMEType:toNSString(mime)];
    NSURL *appURL = type ? [[NSWorkspace sharedWorkspace] URLForApplicationToOpenContentType:type] : nil;
    id = bundleIdentifierAt(appURL);
  }

  return id.isEmpty() ? nullptr : findById(id);
}

MacAppDatabase::AppPtr MacAppDatabase::findById(const QString &id) const {
  if (auto it = m_appsById.find(id); it != m_appsById.end()) return it->second;
  return nullptr;
}

std::vector<MacAppDatabase::AppPtr> MacAppDatabase::list() const { return {m_apps.begin(), m_apps.end()}; }

MacAppDatabase::AppPtr MacAppDatabase::findByClass(const QString &name) const {
  if (auto direct = findById(name)) return direct;
  for (const auto &app : m_apps) {
    if (app->matchesWindowClass(name)) return app;
  }
  return nullptr;
}

MacAppDatabase::AppPtr MacAppDatabase::fileBrowser() const {
  return findById(QStringLiteral("com.apple.finder"));
}

MacAppDatabase::AppPtr MacAppDatabase::genericTextEditor() const {
  QString id;
  @autoreleasepool {
    NSURL *appURL = [[NSWorkspace sharedWorkspace] URLForApplicationToOpenContentType:UTTypePlainText];
    id = bundleIdentifierAt(appURL);
  }
  return id.isEmpty() ? nullptr : findById(id);
}

MacAppDatabase::AppPtr MacAppDatabase::webBrowser() const {
  QString id;
  @autoreleasepool {
    NSURL *appURL = [[NSWorkspace sharedWorkspace] URLForApplicationToOpenContentType:UTTypeHTML];
    id = bundleIdentifierAt(appURL);
  }
  return id.isEmpty() ? nullptr : findById(id);
}

MacAppDatabase::AppPtr MacAppDatabase::terminalEmulator() const {
  return findById(QStringLiteral("com.apple.Terminal"));
}

bool MacAppDatabase::showInFileBrowser(const fs::path &path, bool select) const {
  std::error_code ec;
  if (!fs::exists(path, ec)) {
    auto parent = path.parent_path();
    if (parent.empty() || parent == path) return false;
    return showInFileBrowser(parent, false);
  }

  @autoreleasepool {
    NSURL *url = [NSURL fileURLWithPath:toNSString(path)];
    if (!url) return false;

    NSWorkspace *ws = [NSWorkspace sharedWorkspace];
    if (select) {
      [ws activateFileViewerSelectingURLs:@[ url ]];
    } else {
      [ws openURL:url];
    }
  }
  return true;
}

bool MacAppDatabase::openLocation(const AbstractApplication &app) const {
  return showInFileBrowser(app.path(), true);
}

AbstractAppDatabase::AppPtr MacAppDatabase::locationOpener(const AbstractApplication &app) const {
  return fileBrowser();
}

bool MacAppDatabase::canUninstall(const AbstractApplication &app) const {
  fs::path const bundlePath = app.path();
  std::error_code ec;

  if (bundlePath.extension() != ".app") return false;
  if (fs::is_symlink(bundlePath, ec) || !fs::is_directory(bundlePath, ec)) return false;

  fs::path const canonical = fs::canonical(bundlePath, ec);
  if (ec) return false;

  auto const isProtectedRoot = [&](const char *root) {
    auto rel = canonical.lexically_relative(root);
    return !rel.empty() && *rel.begin() != "..";
  };
  if (isProtectedRoot("/System") || isProtectedRoot("/Library/Apple")) return false;

  for (auto parent = canonical.parent_path(); !parent.empty() && parent != parent.parent_path();
       parent = parent.parent_path()) {
    if (parent.extension() == ".app") return false;
  }

  struct stat st{};
  if (lstat(canonical.c_str(), &st) != 0) return false;
  if (st.st_flags & (SF_RESTRICTED | SF_IMMUTABLE | UF_IMMUTABLE)) return false;

  @autoreleasepool {
    return [[NSFileManager defaultManager] isDeletableFileAtPath:toNSString(canonical)];
  }
}

bool MacAppDatabase::uninstall(const AbstractApplication &app) {
  if (!canUninstall(app)) return false;

  @autoreleasepool {
    NSURL *url = [NSURL fileURLWithPath:toNSString(app.path())];
    NSError *error = nil;
    if (![[NSFileManager defaultManager] trashItemAtURL:url resultingItemURL:nil error:&error]) {
      qWarning() << "Failed to trash" << app.path().c_str() << ":"
                 << QString::fromNSString(error.localizedDescription);
      return false;
    }
  }

  return true;
}

std::vector<fs::path> MacAppDatabase::appData(const AbstractApplication &app) const {
  if (!canUninstall(app)) return {};

  app_data::Identity identity;
  fs::path library;

  @autoreleasepool {
    NSURL *bundleUrl = [NSURL fileURLWithPath:toNSString(app.path())];
    NSDictionary *info =
        CFBridgingRelease(CFBundleCopyInfoDictionaryInDirectory((__bridge CFURLRef)bundleUrl));
    id bundleId = info[@"CFBundleIdentifier"];
    if (![bundleId isKindOfClass:NSString.class] || [bundleId length] == 0) return {};

    std::string const bundleIdStr = [bundleId UTF8String];
    identity.ids = {bundleIdStr, "group." + bundleIdStr};

    auto addName = [&](id name) {
      if (![name isKindOfClass:NSString.class] || [name length] == 0) return;
      std::string str = [name UTF8String];
      if (std::ranges::find(identity.names, str) == identity.names.end())
        identity.names.emplace_back(std::move(str));
    };
    addName(info[@"CFBundleName"]);
    addName(info[@"CFBundleDisplayName"]);
    addName(bundleUrl.URLByDeletingPathExtension.lastPathComponent);

    NSString *userLibrary =
        NSSearchPathForDirectoriesInDomains(NSLibraryDirectory, NSUserDomainMask, YES).firstObject;
    if (!userLibrary) return {};
    library = userLibrary.fileSystemRepresentation;
  }

  std::vector<std::string_view> dirs = {
      "Application Support",
      "Application Scripts",
      "Caches",
      "Cookies",
      "Group Containers",
      "HTTPStorages",
      "LaunchAgents",
      "Logs",
      "Preferences",
      "Preferences/ByHost",
      "Saved Application State",
      "WebKit",
  };
  // listing other apps' containers without FDA triggers a consent prompt
  if (vicinae::permissions::probeFullDiskAccess()) dirs.emplace_back("Containers");

  return app_data::find(library, dirs, identity);
}
