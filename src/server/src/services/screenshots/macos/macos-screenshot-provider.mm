#include <CoreServices/CoreServices.h>
#include <Foundation/Foundation.h>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImageReader>
#include <QMimeDatabase>
#include <QRegularExpression>
#include <QStandardPaths>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <sys/stat.h>
#include <sys/xattr.h>
#include <unistd.h>
#include <unordered_map>
#include <utility>
#include "services/screenshots/macos/macos-screenshot-provider.hpp"

namespace {

constexpr std::size_t FIRST_PAGE_SIZE = 24;
constexpr int RESCAN_DEBOUNCE_MS = 150;
constexpr auto CAPTURE_SUFFIXES =
    std::to_array<QStringView>({u"png", u"jpg", u"jpeg", u"heic", u"tiff", u"gif", u"bmp", u"mov", u"mp4"});

struct Candidate {
  std::filesystem::path path;
  QDateTime createdAt;
};

QString screenshotDirectory() {
  CFPropertyListRef value = CFPreferencesCopyAppValue(CFSTR("location"), CFSTR("com.apple.screencapture"));
  NSString *location = nil;
  if (value) {
    if (CFGetTypeID(value) == CFStringGetTypeID()) location = [(__bridge NSString *)value copy];
    CFRelease(value);
  }
  if (location.length > 0)
    return QDir::cleanPath(QString::fromNSString(location.stringByExpandingTildeInPath));
  return QDir::cleanPath(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation));
}

id captureAttribute(const QString &path, const char *name) {
  std::array<char, 1024> buffer;
  const auto length = getxattr(QFile::encodeName(path).constData(), name, buffer.data(), buffer.size(), 0, 0);
  if (length <= 0) return nil;
  NSData *data = [NSData dataWithBytes:buffer.data() length:static_cast<NSUInteger>(length)];
  return [NSPropertyListSerialization propertyListWithData:data
                                                   options:NSPropertyListImmutable
                                                    format:nil
                                                     error:nil];
}

bool hasCaptureAttribute(const QString &path) {
  id image = captureAttribute(path, "com.apple.metadata:kMDItemIsScreenCapture");
  if ([image isKindOfClass:NSNumber.class] && [image boolValue]) return true;
  id type = captureAttribute(path, "com.apple.metadata:kMDItemScreenCaptureType");
  return [type isKindOfClass:NSString.class] && [type length] > 0;
}

QDateTime fromTimespec(const timespec &time) {
  return QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(time.tv_sec) * 1000 + time.tv_nsec / 1'000'000);
}

// macOS does not always tag captures with metadata attributes, so also accept the default
// "<name> <date> <time>" file naming. Only the digits are matched since the words are localized.
bool hasCaptureFileName(const QFileInfo &file, const QRegularExpression &pattern) {
  const auto suffix = file.suffix();
  return std::ranges::any_of(
             CAPTURE_SUFFIXES,
             [&](QStringView known) { return suffix.compare(known, Qt::CaseInsensitive) == 0; }) &&
         pattern.match(file.completeBaseName()).hasMatch();
}

// Screenshots in the capture folder, newest first. Only reads directory entries and extended attributes.
std::vector<Candidate> listDirectory(const QString &directory) {
  const QRegularExpression captureName(
      QStringLiteral(R"(^\S.* \d{4}-\d{2}-\d{2}\D+\d{1,2}[.:]\d{2}[.:]\d{2})"));
  const auto files = QDir(directory).entryInfoList(QDir::Files | QDir::Readable | QDir::NoSymLinks);
  std::vector<Candidate> candidates;
  candidates.reserve(files.size());
  for (const auto &file : files) {
    const auto path = file.absoluteFilePath();
    if (!hasCaptureFileName(file, captureName) && !hasCaptureAttribute(path)) continue;
    auto createdAt = file.birthTime();
    if (!createdAt.isValid()) createdAt = file.lastModified();
    candidates.emplace_back(Candidate{.path = path.toStdString(), .createdAt = createdAt});
  }
  std::ranges::sort(candidates, std::greater{}, &Candidate::createdAt);
  return candidates;
}

std::optional<std::vector<Candidate>> querySpotlight(const QString &directory) {
  MDQueryRef query = MDQueryCreate(kCFAllocatorDefault,
                                   CFSTR("kMDItemIsScreenCapture == 1 || kMDItemScreenCaptureType == '*'"),
                                   nullptr, nullptr);
  if (!query) return std::nullopt;

  NSArray *scopes = @[ (__bridge NSString *)kMDQueryScopeHome, directory.toNSString() ];
  MDQuerySetSearchScope(query, (__bridge CFArrayRef)scopes, 0);
  if (!MDQueryExecute(query, kMDQuerySynchronous)) {
    CFRelease(query);
    return std::nullopt;
  }

  const auto count = MDQueryGetResultCount(query);
  std::vector<Candidate> candidates;
  candidates.reserve(count);
  for (CFIndex i = 0; i < count; ++i) {
    const auto item = (MDItemRef)MDQueryGetResultAtIndex(query, i);
    NSString *path = CFBridgingRelease(MDItemCopyAttribute(item, kMDItemPath));
    if (![path isKindOfClass:NSString.class]) continue;
    NSDate *date = CFBridgingRelease(MDItemCopyAttribute(item, kMDItemContentCreationDate));
    QDateTime createdAt;
    if ([date isKindOfClass:NSDate.class]) {
      createdAt = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(date.timeIntervalSince1970 * 1000));
    }
    candidates.emplace_back(Candidate{.path = path.fileSystemRepresentation, .createdAt = createdAt});
  }
  CFRelease(query);
  return candidates;
}

} // namespace

// Per-file metadata that is costly to read (image header, video duration), keyed by path and
// invalidated when the file's size or modification time changes.
class ScreenshotMetadataCache {
public:
  std::vector<Screenshot> resolve(std::span<const Candidate> candidates) {
    std::vector<Screenshot> items;
    items.reserve(candidates.size());
    std::set<std::pair<dev_t, ino_t>> seen;
    for (const auto &candidate : candidates) {
      if (auto item = resolveOne(candidate, seen)) items.emplace_back(std::move(*item));
    }
    sortNewestFirst(items);
    return items;
  }

  void beginGeneration() { ++m_generation; }
  void pruneUnseen() {
    std::erase_if(m_entries, [this](const auto &entry) { return entry.second.generation != m_generation; });
  }

private:
  struct Entry {
    std::int64_t modifiedNs = 0;
    off_t fileSize = 0;
    std::uint64_t generation = 0;
    std::optional<Screenshot> metadata;
  };

  std::optional<Screenshot> resolveOne(const Candidate &candidate, std::set<std::pair<dev_t, ino_t>> &seen) {
    const auto &key = candidate.path.native();
    struct stat info;
    if (stat(key.c_str(), &info) != 0 || !S_ISREG(info.st_mode) || info.st_size == 0) return std::nullopt;
    if (!seen.emplace(info.st_dev, info.st_ino).second) return std::nullopt;

    const auto modifiedNs =
        static_cast<std::int64_t>(info.st_mtimespec.tv_sec) * 1'000'000'000 + info.st_mtimespec.tv_nsec;
    auto &entry = m_entries[key];
    if (entry.generation == 0 || entry.modifiedNs != modifiedNs || entry.fileSize != info.st_size) {
      entry.modifiedNs = modifiedNs;
      entry.fileSize = info.st_size;
      entry.metadata = readMetadata(candidate.path);
    }
    entry.generation = m_generation;
    if (!entry.metadata) return std::nullopt;

    auto item = *entry.metadata;
    item.createdAt =
        candidate.createdAt.isValid() ? candidate.createdAt : fromTimespec(info.st_birthtimespec);
    return item;
  }

  std::optional<Screenshot> readMetadata(const std::filesystem::path &filePath) const {
    const auto path = QString::fromStdString(filePath.native());
    if (::access(filePath.c_str(), R_OK) != 0) return std::nullopt;
    Screenshot item{.path = filePath};
    if (m_mimeDb.mimeTypeForFile(path, QMimeDatabase::MatchExtension).name().startsWith("video/")) {
      item.kind = Screenshot::Kind::Recording;
      NSMetadataItem *metadata =
          [[NSMetadataItem alloc] initWithURL:[NSURL fileURLWithPath:path.toNSString()]];
      id duration = [metadata valueForAttribute:@"kMDItemDurationSeconds"];
      if ([duration isKindOfClass:NSNumber.class]) {
        const double seconds = [duration doubleValue];
        if (std::isfinite(seconds) && seconds >= 0 &&
            seconds < static_cast<double>(std::numeric_limits<qint64>::max()))
          item.durationSeconds = seconds;
      }
      return item;
    }
    QImageReader reader(path);
    item.size = reader.size();
    if (!item.size.isValid()) return std::nullopt;
    return item;
  }

  std::unordered_map<std::string, Entry> m_entries;
  std::uint64_t m_generation = 1;
  QMimeDatabase m_mimeDb;
};

MacosScreenshotProvider::MacosScreenshotProvider(QObject *parent)
    : AbstractScreenshotProvider(parent), m_cache(std::make_unique<ScreenshotMetadataCache>()) {
  m_worker.setMaxThreadCount(1);
  m_rescanDebounce.setSingleShot(true);
  m_rescanDebounce.setInterval(RESCAN_DEBOUNCE_MS);
  connect(&m_rescanDebounce, &QTimer::timeout, this, &MacosScreenshotProvider::scanDirectory);
  connect(&m_watcher, &QFileSystemWatcher::directoryChanged, &m_rescanDebounce, qOverload<>(&QTimer::start));
}

MacosScreenshotProvider::~MacosScreenshotProvider() {
  m_worker.clear();
  m_worker.waitForDone();
}

void MacosScreenshotProvider::watchDirectory(const QString &directory) {
  if (directory == m_watchedDirectory) return;
  if (!m_watchedDirectory.isEmpty()) m_watcher.removePath(m_watchedDirectory);
  m_watchedDirectory = directory;
  if (!directory.isEmpty()) m_watcher.addPath(directory);
}

void MacosScreenshotProvider::scanDirectory() {
  const auto directory = screenshotDirectory();
  watchDirectory(directory);
  m_worker.start([this, directory] {
    @autoreleasepool {
      auto items = m_cache->resolve(listDirectory(directory));
      QMetaObject::invokeMethod(
          this,
          [this, directory, items = std::move(items)]() mutable {
            emit directoryScanned(std::filesystem::path(directory.toStdString()), std::move(items));
          },
          Qt::QueuedConnection);
    }
  });
}

void MacosScreenshotProvider::refresh() {
  const auto directory = screenshotDirectory();
  watchDirectory(directory);
  m_worker.start([this, directory] {
    @autoreleasepool {
      m_cache->beginGeneration();
      const auto local = listDirectory(directory);
      const auto directoryPath = std::filesystem::path(directory.toStdString());

      // Newest captures first, so they show up before the rest of the folder is read.
      auto newest = m_cache->resolve(std::span(local).first(std::min(local.size(), FIRST_PAGE_SIZE)));
      QMetaObject::invokeMethod(
          this, [this, items = std::move(newest)]() mutable { emit partial(std::move(items)); },
          Qt::QueuedConnection);

      auto inDirectory = m_cache->resolve(local);
      QMetaObject::invokeMethod(
          this,
          [this, directoryPath, items = std::move(inDirectory)]() mutable {
            emit directoryScanned(directoryPath, std::move(items));
          },
          Qt::QueuedConnection);

      const auto spotlight = querySpotlight(directory);
      std::vector<Candidate> all;
      all.reserve(local.size() + (spotlight ? spotlight->size() : 0));
      all.insert(all.end(), local.begin(), local.end());
      if (spotlight) all.insert(all.end(), spotlight->begin(), spotlight->end());

      ScreenshotResult result;
      result.items = m_cache->resolve(all);
      m_cache->pruneUnseen();
      if (!spotlight) {
        result.error = QCoreApplication::translate(
            "MacosScreenshotProvider",
            "Spotlight is unavailable. Showing screenshots and recordings from the screenshot folder.");
      }
      QMetaObject::invokeMethod(
          this, [this, result = std::move(result)]() mutable { emit refreshed(std::move(result)); },
          Qt::QueuedConnection);
    }
  });
}
