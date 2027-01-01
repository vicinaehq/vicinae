#include <QtConcurrent/QtConcurrentRun>
#include <qstring.h>
#include <algorithm>
#include <optional>
#include <span>
#include <string_view>
#include <common/file-category.hpp>
#include "everything-file-indexer.hpp"
#include "everything-pipe-client.hpp"
#include "everything-window-client.hpp"

namespace {

constexpr char REGEX_PREFIX = '@';
constexpr int SCOPED_LIMIT_MULTIPLIER = 20;

std::optional<std::wstring> categoryFilter(vicinae::FileCategory category) {
  using vicinae::FileCategory;

  if (category == FileCategory::Directory) { return L"folder:"; }

  bool const other = category == FileCategory::Other;
  std::span<const FileCategory> const categories =
      other ? std::span<const FileCategory>{vicinae::EXTENSION_CATEGORIES}
            : std::span<const FileCategory>{&category, 1};
  std::wstring filter = other ? L"file: !ext:" : L"ext:";
  bool first = true;

  for (FileCategory c : categories) {
    for (std::string_view ext : vicinae::extensionsForCategory(c)) {
      if (!first) { filter += L';'; }
      first = false;
      filter += std::wstring{ext.begin(), ext.end()};
    }
  }

  if (first) { return std::nullopt; }

  return filter;
}

std::wstring folderTerm(const std::filesystem::path &directory) {
  return L"path:\"" + (directory / "").wstring() + L"\"";
}

std::wstring exclusionTerms(const std::vector<std::filesystem::path> &directories) {
  std::wstring terms;

  for (const auto &directory : directories) {
    terms += L"!" + folderTerm(directory) + L" ";
  }

  return terms;
}

const QRegularExpression &plainExtensionPattern() {
  static QRegularExpression const pattern{QStringLiteral("^\\*\\.(\\w+)$")};
  return pattern;
}

// other patterns are applied to the results
std::wstring extensionFilter(const std::vector<QString> &patterns) {
  QStringList extensions;

  for (const auto &pattern : patterns) {
    if (auto const match = plainExtensionPattern().match(pattern); match.hasMatch()) {
      extensions.emplace_back(match.captured(1));
    }
  }

  return extensions.isEmpty() ? std::wstring{} : L"!ext:" + extensions.join(u';').toStdWString() + L" ";
}

std::wstring scopeFilter(const FileSearchScope &scope) {
  auto const extensions = extensionFilter(scope.excludedPatterns);
  if (scope.included.empty()) { return extensions + exclusionTerms(scope.excluded); }

  std::wstring filter;

  for (const auto &directory : scope.included) {
    filter += filter.empty() ? L"<" : L"|";
    filter += L"<" + exclusionTerms(scope.excludedInside(directory)) + folderTerm(directory) + L">";
  }

  return extensions + filter + L"> ";
}

EverythingSearch buildSearch(std::string_view query, const IndexerQueryParams &params) {
  EverythingSearch search{.maxResults = params.limit};

  if (query.starts_with(REGEX_PREFIX)) {
    search.regex = true;
    query.remove_prefix(1);
  }

  search.text =
      QString::fromUtf8(query.data(), static_cast<qsizetype>(query.size())).trimmed().toStdWString();

  if (search.text.empty()) { search.regex = false; }

  if (params.category && !search.regex) {
    if (auto filter = categoryFilter(*params.category)) {
      search.text = search.text.empty() ? *filter : *filter + L' ' + search.text;
    }
  }

  if (search.text.empty() || params.scope.isUnrestricted()) { return search; }

  // regex searches take no other term and only plain extensions are excluded by Everything itself: fetch more
  // results as those out of scope are dropped afterwards
  bool const hasOtherPatterns =
      std::ranges::any_of(params.scope.excludedPatterns, [](const QString &pattern) {
        return !plainExtensionPattern().match(pattern).hasMatch();
      });

  if (search.regex || hasOtherPatterns) { search.maxResults *= SCOPED_LIMIT_MULTIPLIER; }

  if (search.regex) { return search; }

  // prefixed so that an unfinished query (open quote, trailing operator) cannot swallow the scope
  search.text = scopeFilter(params.scope) + search.text;

  return search;
}

} // namespace

std::unique_ptr<EverythingClient> connectEverythingClient(const std::wstring &instanceName) {
  if (auto pipe = EverythingPipeClient::connect(instanceName)) { return pipe; }
  return EverythingWindowClient::connect();
}

bool EverythingFileIndexer::ensureClient() const {
  if (m_client && m_client->isConnected()) { return true; }

  m_client = connectEverythingClient(m_instanceName);

  return m_client != nullptr;
}

bool EverythingFileIndexer::isAvailable() const {
  std::unique_lock lock(m_mutex, std::try_to_lock);

  // called from the UI thread for every keystroke: a search in progress must not block it
  if (!lock) { return true; }

  return ensureClient();
}

void EverythingFileIndexer::setInstanceName(std::wstring name) {
  std::scoped_lock lock(m_mutex);

  if (name == m_instanceName) { return; }

  m_instanceName = std::move(name);
  m_client.reset();
}

void EverythingFileIndexer::runQuery(QPromise<std::vector<IndexerFileResult>> &promise,
                                     const std::string &query, const IndexerQueryParams &params) {
  EverythingSearch const search = buildSearch(query, params);

  if (params.limit <= 0 || search.text.empty()) {
    promise.addResult(std::vector<IndexerFileResult>{});
    return;
  }

  std::optional<std::vector<WinFileCandidate>> candidates;

  {
    std::scoped_lock lock(m_mutex);

    // superseded by a newer query while waiting for its turn
    if (promise.isCanceled()) { return; }

    if (ensureClient()) {
      candidates = m_client->search(search);
      if (!candidates) { m_client.reset(); }
    }
  }

  promise.addResult(
      orderedWinFileResults(std::move(candidates).value_or(std::vector<WinFileCandidate>{}), params));
}

QFuture<std::vector<IndexerFileResult>> EverythingFileIndexer::queryAsync(std::string_view query,
                                                                          const IndexerQueryParams &params) {
  return QtConcurrent::run(
      [this, params, q = std::string(query)](QPromise<std::vector<IndexerFileResult>> &promise) {
        runQuery(promise, q, params);
      });
}
