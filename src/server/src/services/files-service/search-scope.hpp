#pragma once
#include <QRegularExpression>
#include <QString>
#include <filesystem>
#include <vector>

struct FilePreferences;

/**
 * The closest listed parent directory decides whether a path is searched, included ones winning ties.
 * Paths without any listed parent are only searched if no directory is included.
 */
struct FileSearchScope {
  // separated and terminated by slashes on every platform
  std::vector<QString> included;
  std::vector<QString> excluded;

  // names to skip at any depth, * and ? being wildcards. Set through setExcludedPatterns.
  std::vector<QString> excludedPatterns;

  static FileSearchScope fromPreferences(const FilePreferences &preferences);

  void setExcludedPatterns(QStringView commaSeparated);
  bool isUnrestricted() const { return included.empty() && excluded.empty() && excludedPatterns.empty(); }
  bool contains(const std::filesystem::path &path) const;
  std::vector<QString> excludedInside(const QString &directory) const;

private:
  QRegularExpression m_excludedNames;
};
