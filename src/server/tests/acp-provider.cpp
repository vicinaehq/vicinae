#include <filesystem>
#include <iostream>
#include <string>
#include <utility>
#include <QCoreApplication>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QTest>
#include "services/ai/acp/acp-provider.hpp"
#include "vicinae.hpp"

// Keep the provider independent of the launcher's theme and user cache in this test.
ImageURL::ImageURL(BuiltinIcon) {}
ImageUrl::ImageUrl(ImageURL url) : m_url(std::move(url)) {}
std::filesystem::path Omnicast::cacheDir() { return std::filesystem::current_path(); }

// Reject the first model switch, then report a usable reasoning level on retry.
int runAgent() {
  int sessions = 0;
  bool reject = true;
  for (std::string line; std::getline(std::cin, line);) {
    const auto request = QJsonDocument::fromJson(QByteArray::fromStdString(line)).object();
    const auto method = request.value("method").toString();
    QJsonObject reply{{"jsonrpc", "2.0"}, {"id", request.value("id")}};
    QJsonObject result;
    if (method == "session/new") {
      const QJsonObject model{
          {"id", "model"},
          {"category", "model"},
          {"currentValue", "one"},
          {
              "options",
              QJsonArray{
                  QJsonObject{{"value", "one"}},
                  QJsonObject{{"value", "two"}},
                  QJsonObject{{"value", "three"}},
              },
          },
      };
      result = {{"sessionId", QString::number(++sessions)}, {"configOptions", QJsonArray{model}}};
    } else if (method == "session/set_config_option") {
      if (std::exchange(reject, false)) {
        reply.insert("error", QJsonObject{{"code", -32602}, {"message", "Try again"}});
      } else if (request.value("params").toObject().value("value") == "two") {
        const QJsonObject effort{
            {"id", "effort"},
            {"category", "thought_level"},
            {"options", QJsonArray{QJsonObject{{"value", "medium"}}}},
        };
        result.insert("configOptions", QJsonArray{effort});
      }
    }
    if (!reply.contains("error")) reply.insert("result", result);
    std::cout << QJsonDocument(reply).toJson(QJsonDocument::Compact).toStdString() << std::endl;
  }
  return 0;
}

class AcpProviderTest : public QObject {
  Q_OBJECT

private slots:
  void failedDiscoveryCanBeRetried() {
    AI::AcpProvider provider("test", "codex");
    const auto command = QStringLiteral("\"%1\" --agent").arg(QCoreApplication::applicationFilePath());
    provider.configure({{"command", command.toStdString()}});
    provider.start();
    QTRY_VERIFY(provider.reasoningDiscovered("one"));

    const auto discover = [&] {
      provider.prepareReasoning("two");
      return provider.reasoningDiscovered("two");
    };
    QTRY_VERIFY(discover());
    const auto options = provider.reasoningOptions("two");
    QVERIFY(options && options->offers("medium"));

    provider.prepareReasoning("three");
    QTRY_VERIFY(provider.reasoningDiscovered("three"));
    QVERIFY(!provider.reasoningOptions("three"));
  }
};

int main(int argc, char **argv) {
  const QCoreApplication app(argc, argv);
  const auto args = app.arguments();
  if (args.size() == 2 && args.at(1) == "--agent") return runAgent();
  const auto original = QDir::currentPath();
  const QTemporaryDir directory;
  if (!directory.isValid() || !QDir::setCurrent(directory.path())) return 1;
  AcpProviderTest test;
  const auto result = QTest::qExec(&test, argc, argv);
  QDir::setCurrent(original);
  return result;
}

#include "acp-provider.moc"
