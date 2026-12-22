#include "index.hpp"
#include <cctype>
#include <cstdint>
#include <expected>
#include <fstream>
#include <glaze/glaze.hpp>
#include <iostream>
#include <optional>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "common/common.hpp"
#include "ipc-client.hpp"
#include "tty.hpp"

// not anonymous: glaze can't reflect types with internal linkage
namespace index_cli {

struct ActionInput {
  std::string type = "open-url";
  std::string target;
  std::optional<std::string> title;
  std::optional<std::string> app;
  std::optional<std::string> fallbackText;
  std::optional<bool> concealed;
};

struct ItemInput {
  std::string id;
  std::string title;
  std::optional<std::string> subtitle;
  std::optional<std::vector<std::string>> keywords;
  std::optional<std::string> icon;
  ActionInput action;
  std::optional<std::uint64_t> updatedAt;
};

struct WrapperInput {
  std::optional<std::vector<ItemInput>> items;
};

} // namespace index_cli

namespace {

std::string trim(std::string_view value) {
  std::size_t begin = 0;
  while (begin < value.size() && std::isspace(static_cast<unsigned char>(value[begin]))) {
    ++begin;
  }
  std::size_t end = value.size();
  while (end > begin && std::isspace(static_cast<unsigned char>(value[end - 1]))) {
    --end;
  }
  return std::string{value.substr(begin, end - begin)};
}

std::vector<std::string> nonEmptyLines(std::string_view value) {
  std::vector<std::string> lines;
  std::size_t start = 0;
  while (start <= value.size()) {
    const std::size_t newline = value.find('\n', start);
    const std::size_t end = newline == std::string_view::npos ? value.size() : newline;
    auto line = trim(value.substr(start, end - start));
    if (!line.empty()) lines.emplace_back(std::move(line));
    if (newline == std::string_view::npos) break;
    start = newline + 1;
  }
  return lines;
}

std::optional<ipc::IndexActionType> parseActionType(std::string_view value) {
  std::string normalized;
  normalized.reserve(value.size());
  for (char const c : value) {
    if (c == '-' || c == '_' || c == ' ') continue;
    normalized.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
  }

  if (normalized == "openurl" || normalized == "url") return ipc::IndexActionType::OpenUrl;
  if (normalized == "openpath" || normalized == "path") return ipc::IndexActionType::OpenPath;
  if (normalized == "copytext" || normalized == "copy") return ipc::IndexActionType::CopyText;
  if (normalized == "pastetext" || normalized == "paste") return ipc::IndexActionType::PasteText;
  if (normalized == "revealpath" || normalized == "reveal") return ipc::IndexActionType::RevealPath;
  if (normalized == "launchcommand") return ipc::IndexActionType::LaunchCommand;
  if (normalized == "deeplink") return ipc::IndexActionType::Deeplink;

  return std::nullopt;
}

template <typename T> bool printJson(const T &value) {
  std::string buf;
  if (auto error = glz::write_json(value, buf)) {
    std::println(std::cerr, "Failed to serialize json: {}", glz::format_error(error));
    return false;
  }

  const auto pretty = glz::prettify_json(buf);
  std::cout << pretty;
  if (!pretty.ends_with('\n')) std::cout << '\n';
  return true;
}

std::expected<ipc::IndexItemInput, std::string> convertItem(const index_cli::ItemInput &item) {
  if (item.id.empty()) return std::unexpected("index item is missing a non-empty id");
  if (item.title.empty()) return std::unexpected("index item is missing a non-empty title");
  if (item.action.target.empty()) return std::unexpected("index item is missing a non-empty action target");

  const auto actionType = item.action.type.empty()
                              ? std::optional<ipc::IndexActionType>{ipc::IndexActionType::OpenUrl}
                              : parseActionType(item.action.type);
  if (!actionType) { return std::unexpected(std::format("unknown action type '{}'", item.action.type)); }

  ipc::IndexItemInput converted;
  converted.id = item.id;
  converted.title = item.title;
  converted.subtitle = item.subtitle;
  converted.keywords = item.keywords;
  converted.icon = item.icon;
  converted.action.type = *actionType;
  converted.action.target = item.action.target;
  converted.action.title = item.action.title;
  converted.action.app = item.action.app;
  converted.action.fallbackText = item.action.fallbackText;
  converted.action.concealed = item.action.concealed;
  if (item.updatedAt) converted.updatedAt = static_cast<std::uint32_t>(*item.updatedAt);
  return converted;
}

std::expected<std::vector<ipc::IndexItemInput>, std::string>
convertItems(std::vector<index_cli::ItemInput> &&items) {
  std::vector<ipc::IndexItemInput> converted;
  converted.reserve(items.size());
  for (const auto &item : items) {
    auto result = convertItem(item);
    if (!result) return std::unexpected(result.error());
    converted.emplace_back(std::move(*result));
  }
  return converted;
}

std::expected<std::vector<ipc::IndexItemInput>, std::string> parseIndexItems(std::string_view input) {
  static constexpr glz::opts PARSE_OPTS{.error_on_unknown_keys = false};
  const auto trimmed = trim(input);

  if (trimmed.empty()) return std::vector<ipc::IndexItemInput>{};

  if (trimmed.front() == '[') {
    std::vector<index_cli::ItemInput> parsed;
    if (auto error = glz::read<PARSE_OPTS>(parsed, trimmed)) {
      return std::unexpected(glz::format_error(error, trimmed));
    }
    return convertItems(std::move(parsed));
  }

  if (trimmed.front() != '{') {
    return std::unexpected("expected a JSON array, a JSON object or NDJSON items");
  }

  const auto lines = nonEmptyLines(trimmed);

  const auto tryNdjson = [&]() -> std::expected<std::vector<ipc::IndexItemInput>, std::string> {
    std::vector<index_cli::ItemInput> parsed;
    parsed.reserve(lines.size());
    for (const auto &line : lines) {
      index_cli::ItemInput item;
      if (auto error = glz::read<PARSE_OPTS>(item, line)) {
        return std::unexpected(glz::format_error(error, line));
      }
      parsed.emplace_back(std::move(item));
    }
    return convertItems(std::move(parsed));
  };

  const bool looksNdjson = lines.size() > 1 && std::ranges::all_of(lines, [](const std::string &line) {
                             return line.starts_with('{');
                           });

  if (looksNdjson) {
    auto result = tryNdjson();
    if (result) return result;
  }

  {
    index_cli::WrapperInput wrapper;
    if (!glz::read<PARSE_OPTS>(wrapper, trimmed) && wrapper.items) {
      return convertItems(std::move(*wrapper.items));
    }
  }

  {
    index_cli::ItemInput single;
    if (auto error = glz::read<PARSE_OPTS>(single, trimmed)) {
      if (!looksNdjson && lines.size() > 1) {
        auto result = tryNdjson();
        if (result) return result;
      }
      return std::unexpected(glz::format_error(error, trimmed));
    }

    std::vector<index_cli::ItemInput> parsed;
    parsed.reserve(1);
    parsed.emplace_back(std::move(single));
    return convertItems(std::move(parsed));
  }
}

class IndexUpsertCommand : public AbstractCommandLineCommand {
public:
  std::string id() const override { return "upsert"; }
  std::string description() const override { return "Insert or update push-to-index entries for a source"; }

  void setup(CLI::App *app) override {
    app->add_option("-s,--source", m_source, "Source identifier the items belong to")->required();
    app->add_option("-n,--name", m_name, "Display name for the source");
    app->add_option("--icon", m_icon, "Icon for the source");
    app->add_flag("--replace", m_replace, "Replace all existing items for the source");
    app->add_option("-f,--file", m_file, "Read items JSON from this file instead of stdin");
    app->add_flag("-j,--json", m_json, "Output the result as JSON");
    app->add_option("--id", m_itemId, "Single item id (with --title and --target)");
    app->add_option("--title", m_title, "Single item title (with --id and --target)");
    app->add_option("--subtitle", m_subtitle, "Single item subtitle");
    app->add_option("--keyword", m_keywords, "Single item keyword, repeatable");
    app->add_option("--item-icon", m_itemIcon, "Single item icon");
    app->add_option("--action-type", m_actionType,
                    "Single item action type: open-url, open-path, copy-text, paste-text, reveal-path, "
                    "launch-command or deeplink (default: open-url)");
    app->add_option("--target", m_target, "Single item action target (with --id and --title)");
    app->add_option("--action-title", m_actionTitle, "Single item action title");
    app->add_option("--app", m_app, "Single item action app");
    app->add_option("--fallback-text", m_fallbackText, "Single item action fallback text");
    app->add_flag("--concealed", m_concealed, "Mark the single item action as concealed");
  }

  bool run(CLI::App *) override {
    if (!m_source || m_source->empty()) {
      std::println(std::cerr, "A non-empty --source is required");
      return false;
    }

    const bool hasSingleItem = m_itemId.has_value() || m_title.has_value() || m_target.has_value();
    std::vector<ipc::IndexItemInput> items;

    if (hasSingleItem) {
      if (!m_itemId || m_itemId->empty() || !m_title || m_title->empty() || !m_target || m_target->empty()) {
        std::println(std::cerr, "--id, --title and --target must all be provided and non-empty");
        return false;
      }

      const auto actionType = parseActionType(m_actionType.value_or("open-url"));
      if (!actionType) {
        std::println(std::cerr, "Unknown action type '{}'", m_actionType.value_or(""));
        return false;
      }

      ipc::IndexItemInput item;
      item.id = *m_itemId;
      item.title = *m_title;
      item.subtitle = m_subtitle;
      if (!m_keywords.empty()) item.keywords = m_keywords;
      item.icon = m_itemIcon;
      item.action.type = *actionType;
      item.action.target = *m_target;
      item.action.title = m_actionTitle;
      item.action.app = m_app;
      item.action.fallbackText = m_fallbackText;
      item.action.concealed = m_concealed;
      items.reserve(1);
      items.emplace_back(std::move(item));
    } else if (m_file) {
      std::ifstream ifs(*m_file);
      if (!ifs) {
        std::println(std::cerr, "Failed to open file '{}'", *m_file);
        return false;
      }

      const auto input = vicinae::slurp(ifs);
      auto parsed = parseIndexItems(input);
      if (!parsed) {
        std::println(std::cerr, "Failed to parse items from '{}': {}", *m_file, parsed.error());
        return false;
      }
      items = std::move(*parsed);
    } else if (!cli::isTerminal(stdin)) {
      cli::setBinaryMode(stdin);
      const auto input = vicinae::slurp(std::cin);
      auto parsed = parseIndexItems(input);
      if (!parsed) {
        std::println(std::cerr, "Failed to parse items from stdin: {}", parsed.error());
        return false;
      }
      items = std::move(*parsed);
    } else {
      std::println(std::cerr,
                   "No input provided: pass --id/--title/--target, --file, or pipe JSON items on stdin");
      return false;
    }

    ipc::IndexUpsertRequest req;
    req.source = *m_source;
    req.sourceName = m_name;
    req.sourceIcon = m_icon;
    req.items = std::move(items);
    req.replace = m_replace;

    const auto res =
        cli::IpcClient::connect().and_then([&](cli::IpcClient client) { return client.indexUpsert(req); });

    if (!res) {
      std::println(std::cerr, "Failed to upsert index items: {}", res.error());
      return false;
    }

    if (m_json) return printJson(*res);

    std::println(std::cout, "Upserted {} item(s) (removed {})", res->upserted, res->removed);
    return true;
  }

private:
  std::optional<std::string> m_source;
  std::optional<std::string> m_name;
  std::optional<std::string> m_icon;
  bool m_replace = false;
  std::optional<std::string> m_file;
  bool m_json = false;
  std::optional<std::string> m_itemId;
  std::optional<std::string> m_title;
  std::optional<std::string> m_subtitle;
  std::vector<std::string> m_keywords;
  std::optional<std::string> m_itemIcon;
  std::optional<std::string> m_actionType;
  std::optional<std::string> m_target;
  std::optional<std::string> m_actionTitle;
  std::optional<std::string> m_app;
  std::optional<std::string> m_fallbackText;
  bool m_concealed = false;
};

class IndexDeleteCommand : public AbstractCommandLineCommand {
public:
  std::string id() const override { return "delete"; }
  std::string description() const override { return "Delete push-to-index entries by id"; }

  void setup(CLI::App *app) override {
    app->alias("rm");
    app->add_option("-s,--source", m_source, "Source identifier the items belong to")->required();
    app->add_option("ids", m_ids, "Item ids to delete");
    app->add_flag("-j,--json", m_json, "Output the result as JSON");
  }

  bool run(CLI::App *) override {
    if (!m_source || m_source->empty()) {
      std::println(std::cerr, "A non-empty --source is required");
      return false;
    }

    if (m_ids.empty() && !cli::isTerminal(stdin)) {
      cli::setBinaryMode(stdin);
      m_ids = nonEmptyLines(vicinae::slurp(std::cin));
    }

    if (m_ids.empty()) {
      std::println(std::cerr, "No item ids provided: pass ids as arguments or pipe one id per line on stdin");
      return false;
    }

    const auto res = cli::IpcClient::connect().and_then([&](cli::IpcClient client) {
      return client.indexDelete(ipc::IndexDeleteRequest{.source = *m_source, .ids = m_ids});
    });

    if (!res) {
      std::println(std::cerr, "Failed to delete index items: {}", res.error());
      return false;
    }

    if (m_json) return printJson(*res);

    std::println(std::cout, "Deleted {} item(s)", res->deleted);
    return true;
  }

private:
  std::optional<std::string> m_source;
  std::vector<std::string> m_ids;
  bool m_json = false;
};

class IndexClearCommand : public AbstractCommandLineCommand {
public:
  std::string id() const override { return "clear"; }
  std::string description() const override { return "Clear all push-to-index entries for a source"; }

  void setup(CLI::App *app) override {
    app->alias("clear-source");
    app->add_option("source_id", m_positionalSource, "Source identifier to clear")->option_text("SOURCE");
    app->add_option("-s,--source", m_source, "Source identifier to clear");
    app->add_flag("-j,--json", m_json, "Output the result as JSON");
  }

  bool run(CLI::App *) override {
    const std::string source = m_source.value_or(m_positionalSource);
    if (source.empty()) {
      std::println(std::cerr, "A source is required: pass it as an argument or with --source");
      return false;
    }

    const auto res = cli::IpcClient::connect().and_then([&](cli::IpcClient client) {
      return client.indexClearSource(ipc::IndexClearSourceRequest{.source = source});
    });

    if (!res) {
      std::println(std::cerr, "Failed to clear index source: {}", res.error());
      return false;
    }

    if (m_json) return printJson(*res);

    std::println(std::cout, "Deleted {} item(s)", res->deleted);
    return true;
  }

private:
  std::string m_positionalSource;
  std::optional<std::string> m_source;
  bool m_json = false;
};

class IndexSourcesCommand : public AbstractCommandLineCommand {
public:
  std::string id() const override { return "sources"; }
  std::string description() const override { return "List push-to-index sources"; }

  void setup(CLI::App *app) override {
    app->alias("list-sources");
    app->alias("ls");
    app->add_flag("-j,--json", m_json, "Output the result as JSON");
  }

  bool run(CLI::App *) override {
    const auto res =
        cli::IpcClient::connect().and_then([](cli::IpcClient client) { return client.indexListSources(); });

    if (!res) {
      std::println(std::cerr, "Failed to list index sources: {}", res.error());
      return false;
    }

    if (m_json) return printJson(*res);

    if (res->sources.empty()) {
      std::println(std::cout, "No indexed sources");
      return true;
    }

    for (const auto &source : res->sources) {
      std::println(std::cout, "{}\t{}\t{}", source.source, source.name, source.itemCount);
    }
    return true;
  }

private:
  bool m_json = false;
};

class IndexQueryCommand : public AbstractCommandLineCommand {
public:
  std::string id() const override { return "query"; }
  std::string description() const override { return "Search push-to-index entries"; }

  void setup(CLI::App *app) override {
    app->alias("q");
    app->alias("search");
    app->add_option("query", m_query, "Search query");
    app->add_option("-s,--source", m_source, "Only search this source");
    app->add_option("-n,--limit", m_limit, "Limit the number of results")->default_val(25);
    app->add_flag("-j,--json", m_json, "Output the result as JSON");
  }

  bool run(CLI::App *) override {
    const auto res = cli::IpcClient::connect().and_then([&](cli::IpcClient client) {
      return client.indexQuery(
          ipc::IndexQueryRequest{.query = m_query, .source = m_source, .limit = m_limit});
    });

    if (!res) {
      std::println(std::cerr, "Failed to query index: {}", res.error());
      return false;
    }

    if (m_json) return printJson(*res);

    for (const auto &item : res->items) {
      std::string subtitle;
      if (item.subtitle && !item.subtitle->empty()) subtitle = std::format(" - {}", *item.subtitle);
      std::println(std::cout, "[{}] {}{}  {}", item.sourceName, item.title, subtitle, item.action.target);
    }
    return true;
  }

private:
  std::string m_query;
  std::optional<std::string> m_source;
  std::uint32_t m_limit = 25;
  bool m_json = false;
};

class IndexRefreshCommand : public AbstractCommandLineCommand {
public:
  std::string id() const override { return "refresh"; }
  std::string description() const override {
    return "Headlessly render-tap an extension view command into the search index";
  }

  void setup(CLI::App *app) override {
    app->add_option("entrypoint", m_entrypoint, "Extension entrypoint id (<provider>:<command>)")->required();
    app->add_option("--timeout-ms", m_timeoutMs, "Maximum time to wait for settled render in ms");
    app->add_flag("-j,--json", m_json, "Output the result as JSON");
  }

  bool run(CLI::App *) override {
    const auto res = cli::IpcClient::connect().and_then([&](cli::IpcClient client) {
      return client.indexRefresh(
          ipc::IndexRefreshRequest{.entrypoint = m_entrypoint, .timeoutMs = m_timeoutMs});
    });

    if (!res) {
      std::println(std::cerr, "Failed to refresh index source: {}", res.error());
      return false;
    }

    if (m_json) return printJson(*res);

    std::println(std::cout, "Refreshed {}: upserted {} item(s) (removed {})", res->source, res->upserted,
                 res->removed);
    return true;
  }

private:
  std::string m_entrypoint;
  std::optional<std::uint32_t> m_timeoutMs;
  bool m_json = false;
};

} // namespace

IndexCommand::IndexCommand() {
  registerCommand<IndexUpsertCommand>();
  registerCommand<IndexDeleteCommand>();
  registerCommand<IndexClearCommand>();
  registerCommand<IndexSourcesCommand>();
  registerCommand<IndexQueryCommand>();
  registerCommand<IndexRefreshCommand>();
}
