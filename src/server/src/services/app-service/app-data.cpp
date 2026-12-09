#include "services/app-service/app-data.hpp"
#include <QString>
#include <algorithm>
#include <cctype>
#include <system_error>

namespace fs = std::filesystem;

namespace app_data {

namespace {

bool equalsIgnoreAsciiCase(std::string_view a, std::string_view b) {
  return std::ranges::equal(
      a, b, [](unsigned char x, unsigned char y) { return std::tolower(x) == std::tolower(y); });
}

bool matchesId(std::string_view entry, std::string_view id) {
  if (id.empty() || entry.size() < id.size()) return false;
  if (!equalsIgnoreAsciiCase(entry.substr(0, id.size()), id)) return false;
  return entry.size() == id.size() || entry[id.size()] == '.';
}

QString normalizedName(std::string_view name) {
  return QString::fromUtf8(name.data(), static_cast<qsizetype>(name.size()))
      .normalized(QString::NormalizationForm_C);
}

} // namespace

bool matches(std::string_view entry, const Identity &identity) {
  if (std::ranges::any_of(identity.ids, [&](const std::string &id) { return matchesId(entry, id); }))
    return true;

  auto const normalizedEntry = normalizedName(entry);

  return std::ranges::any_of(identity.names, [&](const std::string &name) {
    return !name.empty() && normalizedEntry.compare(normalizedName(name), Qt::CaseInsensitive) == 0;
  });
}

std::vector<fs::path> find(const fs::path &root, std::span<const std::string_view> dirs,
                           const Identity &identity) {
  std::vector<fs::path> found;
  std::error_code ec;

  for (const auto dir : dirs) {
    for (const auto &entry :
         fs::directory_iterator(root / dir, fs::directory_options::skip_permission_denied, ec)) {
      auto const name = entry.path().filename().string();
      if (matches(name, identity)) found.emplace_back(entry.path());
    }
  }

  return found;
}

std::uint64_t diskUsage(const fs::path &path) {
  std::error_code ec;
  auto const status = fs::symlink_status(path, ec);

  if (ec) return 0;
  if (fs::is_regular_file(status)) return fs::file_size(path, ec);
  if (!fs::is_directory(status)) return 0;

  std::uint64_t total = 0;

  for (fs::recursive_directory_iterator it(path, fs::directory_options::skip_permission_denied, ec), end;
       !ec && it != end; it.increment(ec)) {
    if (!it->is_symlink(ec) && it->is_regular_file(ec)) {
      auto const size = it->file_size(ec);
      if (!ec) total += size;
    }
    ec.clear();
  }

  return total;
}

} // namespace app_data
