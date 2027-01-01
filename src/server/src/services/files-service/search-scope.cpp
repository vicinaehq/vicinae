#include "services/files-service/search-scope.hpp"
#include "services/files-service/file-preferences.hpp"
#include <algorithm>
#include <iterator>

namespace fs = std::filesystem;

namespace {

#ifdef Q_OS_LINUX
constexpr auto PATH_CASE_SENSITIVITY = Qt::CaseSensitive;
#else
constexpr auto PATH_CASE_SENSITIVITY = Qt::CaseInsensitive;
#endif

// the trailing separator prevents /foo from matching /foobar
QString comparablePath(const fs::path &path) {
  auto const utf8 = path.generic_u8string();
  auto text = QString::fromUtf8(utf8.data(), static_cast<qsizetype>(utf8.size()));
#ifdef Q_OS_MACOS
  // file names may come back decomposed
  text = text.normalized(QString::NormalizationForm_C);
#endif
  if (!text.endsWith(u'/')) text += u'/';
  return text;
}

qsizetype closestParentLength(const QString &target, const std::vector<fs::path> &directories) {
  qsizetype length = 0;

  for (const auto &directory : directories) {
    auto const prefix = comparablePath(directory);
    if (target.startsWith(prefix, PATH_CASE_SENSITIVITY)) length = std::max(length, prefix.size());
  }

  return length;
}

std::vector<fs::path> toPaths(const std::vector<std::string> &values) {
  std::vector<fs::path> paths;
  paths.reserve(values.size());

  for (const auto &value : values) {
    if (!value.empty()) paths.emplace_back(fs::path(value).lexically_normal());
  }

  return paths;
}

} // namespace

FileSearchScope FileSearchScope::fromPreferences(const FilePreferences &preferences) {
  FileSearchScope scope;

#if defined(Q_OS_LINUX)
  scope.included = toPaths(preferences.indexingPaths);
  // the indexer only crawls the included directories, but recent files may come from anywhere
  scope.included.emplace_back("/");
  scope.excluded = toPaths(preferences.excludedIndexingPaths);
#elif defined(Q_OS_WIN) || defined(Q_OS_MACOS)
  scope.included = toPaths(preferences.includedPaths);
  scope.excluded = toPaths(preferences.excludedPaths);
#endif
  scope.setExcludedPatterns(QString::fromStdString(preferences.excludedPatterns));

  return scope;
}

void FileSearchScope::setExcludedPatterns(QStringView commaSeparated) {
  QStringList expressions;
  excludedPatterns.clear();

  for (QStringView part : commaSeparated.tokenize(u',')) {
    auto pattern = part.trimmed().toString().replace(u'\\', u'/');
    while (pattern.endsWith(u'/'))
      pattern.chop(1);
    if (pattern.isEmpty()) continue;

    // ".pdf" is understood as "*.pdf"
    if (pattern.startsWith(u'.') && !pattern.contains(u'*')) pattern.prepend(u'*');

    expressions.emplace_back(
        QRegularExpression::wildcardToRegularExpression(QString(pattern).replace(u'[', QStringLiteral("[[]")),
                                                        QRegularExpression::UnanchoredWildcardConversion));
    excludedPatterns.emplace_back(std::move(pattern));
  }

  m_excludedNames = QRegularExpression(QStringLiteral("(?:^|/)(?:%1)/").arg(expressions.join(u'|')),
                                       QRegularExpression::CaseInsensitiveOption);
}

bool FileSearchScope::contains(const fs::path &path) const {
  if (isUnrestricted()) return true;

  auto const target = comparablePath(path);
  if (!excludedPatterns.empty() && m_excludedNames.match(target).hasMatch()) return false;

  auto const includedLength = closestParentLength(target, included);
  auto const excludedLength = closestParentLength(target, excluded);

  if (includedLength == 0 && excludedLength == 0) return included.empty();
  return includedLength >= excludedLength;
}

std::vector<fs::path> FileSearchScope::excludedInside(const fs::path &directory) const {
  auto const parent = comparablePath(directory);
  std::vector<fs::path> inside;

  std::ranges::copy_if(excluded, std::back_inserter(inside), [&](const fs::path &path) {
    auto const child = comparablePath(path);
    return child.size() > parent.size() && child.startsWith(parent, PATH_CASE_SENSITIVITY);
  });

  return inside;
}
