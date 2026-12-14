#pragma once
#include "cli.hpp"

class IndexCommand : public AbstractCommandLineCommand {
public:
  std::string id() const override { return "index"; }
  std::string description() const override { return "Manage push-to-index root search entries"; }
  void setup(CLI::App *app) override { app->alias("idx"); }

  IndexCommand();
};
