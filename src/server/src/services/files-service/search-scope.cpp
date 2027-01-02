#include "services/files-service/search-scope.hpp"
#include "services/files-service/file-preferences.hpp"
#include <algorithm>
#include <ranges>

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

std::vector<QString> toDirectories(const std::vector<std::string> &paths) {
  return paths | std::views::filter([](const auto &path) { return !path.empty(); }) |
         std::views::transform(
             [](const auto &path) { return comparablePath(fs::path(path).lexically_normal()); }) |
         std::ranges::to<std::vector>();
}

qsizetype closestParentLength(const QString &target, const std::vector<QString> &directories) {
  qsizetype length = 0;
  for (const auto &directory : directories) {
    if (target.startsWith(directory, PATH_CASE_SENSITIVITY)) length = std::max(length, directory.size());
  }
  return length;
}

} // namespace

FileSearchScope FileSearchScope::fromPreferences(const FilePreferences &preferences) {
  FileSearchScope scope;

#if defined(Q_OS_LINUX)
  scope.included = toDirectories(preferences.indexingPaths);
  // the indexer only crawls the included directories, but recent files may come from anywhere
  scope.included.emplace_back(u"/");
  scope.excluded = toDirectories(preferences.excludedIndexingPaths);
#else
  scope.included = toDirectories(preferences.includedPaths);
  scope.excluded = toDirectories(preferences.excludedPaths);
#endif
  scope.setExcludedPatterns(QString::fromStdString(preferences.excludedPatterns));

  return scope;
}

void FileSearchScope::setExcludedPatterns(QStringView commaSeparated) {
  static QRegularExpression const surroundings{QStringLiteral("^[\\s/]+|[\\s/]+$")};
  QStringList expressions;
  excludedPatterns.clear();

  for (QStringView part : commaSeparated.tokenize(u',')) {
    auto pattern = part.toString().replace(u'\\', u'/').remove(surroundings);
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
  auto const includedLength = closestParentLength(target, included);
  auto const excludedLength = closestParentLength(target, excluded);

  if (includedLength < excludedLength || (includedLength == 0 && !included.empty())) return false;
  return excludedPatterns.empty() || !m_excludedNames.match(target).hasMatch();
}

std::vector<QString> FileSearchScope::excludedInside(const QString &directory) const {
  return excluded | std::views::filter([&](const QString &path) {
           return path.size() > directory.size() && path.startsWith(directory, PATH_CASE_SENSITIVITY);
         }) |
         std::ranges::to<std::vector>();
}
