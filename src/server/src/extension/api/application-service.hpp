#pragma once
#include <QFile>
#include <QtConcurrent/QtConcurrent>
#include <filesystem>
#include <format>
#include "generated/tsapi.hpp"
#include "services/app-service/app-service.hpp"

class ExtApplicationService : public tsapi::AbstractApplication {
  using Void = tsapi::Result<void>;

public:
  ExtApplicationService(tsapi::RpcTransport &transport, AppService &appDb)
      : tsapi::AbstractApplication(transport), m_appDb(appDb) {}

  tsapi::Result<std::vector<tsapi::Application>>::Future list(std::optional<std::string> target) override {
    auto apps = target ? m_appDb.findOpeners(QString::fromStdString(*target)) : m_appDb.list();
    std::vector<tsapi::Application> result;
    result.reserve(apps.size());
    for (const auto &app : apps) {
      result.emplace_back(appToTsapi(*app));
    }
    return tsapi::Result<std::vector<tsapi::Application>>::ok(std::move(result));
  }

  Void::Future open(std::string target, std::optional<std::string> appId) override {
    QString const qTarget = QString::fromStdString(target);

    if (appId) {
      if (auto app = m_appDb.findById(QString::fromStdString(*appId))) {
        m_appDb.launch(*app, {qTarget});
        return Void::ok();
      }
    }

    if (auto opener = m_appDb.findDefaultOpener(qTarget)) { m_appDb.launch(*opener, {qTarget}); }

    return Void::ok();
  }

  tsapi::Result<tsapi::Application>::Future getDefault(std::string target) override {
    auto opener = m_appDb.findDefaultOpener(QString::fromStdString(target));
    if (!opener) return tsapi::Result<tsapi::Application>::fail("No default application found");
    return tsapi::Result<tsapi::Application>::ok(appToTsapi(*opener));
  }

  Void::Future showInFileBrowser(std::string target, bool select) override {
    m_appDb.showInFileBrowser(target, select);
    return Void::ok();
  }

  tsapi::Result<bool>::Future runInTerminal(tsapi::RunInTerminalPayload opts) override {
    LaunchTerminalCommandOptions termOpts;
    std::vector<QString> cmdline;
    cmdline.reserve(opts.cmdline.size());
    for (const auto &s : opts.cmdline) {
      cmdline.emplace_back(QString::fromStdString(s));
    }

    termOpts.hold = opts.hold;
    if (opts.appId) termOpts.appId = QString::fromStdString(*opts.appId);
    if (opts.title) termOpts.title = QString::fromStdString(*opts.title);
    if (opts.workingDirectory) termOpts.workingDirectory = QString::fromStdString(*opts.workingDirectory);

    auto ok = m_appDb.launchTerminalCommand(cmdline, termOpts);
    return tsapi::Result<bool>::ok(ok);
  }

  Void::Future trash(std::vector<std::string> paths) override {
    return QtConcurrent::run([paths = std::move(paths)] -> Void::Type {
      std::string failed;
      for (const auto &path : paths) {
        if (moveToTrash(path)) continue;
        if (!failed.empty()) failed += ", ";
        failed += path;
      }
      if (failed.empty()) return {};
      return std::unexpected(std::format("Could not move to trash: {}", failed));
    });
  }

private:
  static bool moveToTrash(const std::string &path) {
    QString trashed;
    if (!QFile::moveToTrash(QString::fromStdString(path), &trashed)) return false;
#ifdef Q_OS_LINUX
    // Qt reports success when it hard-links a file into the trash but can't unlink the original (read-only
    // parent directory): drop the stray trash entry and report the failure.
    std::error_code ec;
    std::filesystem::path const inTrash = trashed.toStdString();
    if (trashed.isEmpty() || !std::filesystem::equivalent(path, inTrash, ec)) return true;
    std::filesystem::remove(inTrash, ec);
    std::filesystem::remove(
        inTrash.parent_path().parent_path() / "info" / (inTrash.filename().string() + ".trashinfo"), ec);
    return false;
#else
    return true;
#endif
  }

  static tsapi::Application appToTsapi(const ::AbstractApplication &app) {
    return {.id = app.id().toStdString(),
            .name = app.displayName().toStdString(),
            .icon = app.iconUrl().toString().toStdString(),
            .path = app.path().string()};
  }

  AppService &m_appDb;
};
