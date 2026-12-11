#pragma once
#include "../parser.hpp"
#include <filesystem>
#include <optional>
#include <string>

struct CodegenOptions {
  std::filesystem::path file;
  std::optional<std::string> generationNamespace;
  // File name of the generated header, for the generated source to include.
  std::string headerName;
};

class AbstractCodeGenerator {
public:
  virtual ~AbstractCodeGenerator() = default;
  virtual std::string name() const = 0;
  virtual std::string generateClient(const Tree &ast, const CodegenOptions &opts = {}) = 0;
  virtual std::string generateServer(const Tree &ast, const CodegenOptions &opts = {}) = 0;

  // Out-of-line code that goes with the header, for generators that split their output.
  virtual std::optional<std::string> generateClientSource(const Tree &ast, const CodegenOptions &opts = {}) {
    return std::nullopt;
  }
  virtual std::optional<std::string> generateServerSource(const Tree &ast, const CodegenOptions &opts = {}) {
    return std::nullopt;
  }
};
