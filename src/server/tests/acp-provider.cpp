#include <filesystem>
#include <iostream>
#include <optional>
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

namespace {

void send(QJsonObject message) {
  message.insert("jsonrpc", "2.0");
  std::cout << QJsonDocument(message).toJson(QJsonDocument::Compact).toStdString() << std::endl;
}

int runAgent(const QString &scenario) {
  const bool startsFast = scenario == "still-fast" || scenario == "switch-rejected" ||
                          scenario == "accepted" || scenario.startsWith("still-on");
  const QJsonObject model{
      {"id", "model"},
      {"category", "model"},
      {"currentValue", "one"},
      {"options", QJsonArray{QJsonObject{{"value", "one"}}, QJsonObject{{"value", "two"}}}}};
  QJsonObject speed{{"id", "fast-mode"},
                    {"category", "model_config"},
                    {"type", "select"},
                    {"currentValue", startsFast ? "on" : "off"},
                    {"options", QJsonArray{QJsonObject{{"value", "on"}}, QJsonObject{{"value", "off"}}}}};
  const auto update = [](const QJsonArray &options) {
    const QJsonObject config{{"sessionUpdate", "config_option_update"}, {"configOptions", options}};
    send({{"method", "session/update"}, {"params", QJsonObject{{"sessionId", "chat"}, {"update", config}}}});
  };
  for (std::string line; std::getline(std::cin, line);) {
    const auto request = QJsonDocument::fromJson(QByteArray::fromStdString(line)).object();
    const auto method = request["method"].toString();
    const auto params = request["params"].toObject();
    const auto id = request["id"];
    QJsonObject result;
    if (method == "session/new") {
      if (scenario == "still-on-malformed") speed.insert("options", QJsonArray{"on", "off"});
      if (scenario == "still-on-at-start") speed.insert("options", QJsonArray{QJsonObject{{"value", "on"}}});
      result = {{"sessionId", "chat"}, {"configOptions", QJsonArray{model, speed}}};
    } else if (method == "session/set_config_option" && params["configId"] == "fast-mode") {
      if (params["value"] != (startsFast ? "off" : "on")) return 1;
      if (scenario == "still-on-unreadable") {
        speed.insert("options", QJsonArray{QJsonObject{{"value", "on"}}});
        result.insert("configOptions", QJsonArray{model, speed});
      } else if (scenario == "still-on-grouped") {
        speed.insert("options", QJsonArray{QJsonObject{
                                    {"group", "speed"}, {"name", "Speed"}, {"options", speed["options"]}}});
        result.insert("configOptions", QJsonArray{model, speed});
      } else if (scenario == "still-fast") {
        update({model, speed});
      } else if (scenario == "switch-rejected" || scenario == "disappeared") {
        if (scenario == "disappeared") update({model});
        send({{"id", id}, {"error", QJsonObject{{"code", -32602}, {"message", "Tier rejected"}}}});
        continue;
      } else if (scenario == "fallback") {
        speed.insert("description", "Retry at midnight");
        result.insert("configOptions", QJsonArray{model, speed});
      } else if (scenario == "live-update") {
        speed.insert("currentValue", "on");
        result.insert("configOptions", QJsonArray{model, speed});
      }
    } else if (method == "session/prompt") {
      if (scenario.startsWith("still-on")) return 1;
      if (scenario == "live-update") {
        speed.insert("currentValue", "off");
        speed.insert("description", "Cooldown");
        update({model, speed});
      }
      result.insert("stopReason", "end_turn");
    }
    send({{"id", id}, {"result", result}});
  }
  return 0;
}

} // namespace

class AcpProviderTest : public QObject {
  Q_OBJECT

private slots:
  void configureTier_data() {
    QTest::addColumn<bool>("fast");
    QTest::addColumn<QString>("reports");
    QTest::addColumn<QString>("reason");
    QTest::addColumn<QString>("error");
    QTest::newRow("still-fast") << false << QString{} << QString{}
                                << QString("The agent could not turn off Fast mode.");
    for (const auto *tag :
         {"still-on-malformed", "still-on-unreadable", "still-on-grouped", "still-on-at-start"})
      QTest::newRow(tag) << false << QString{} << QString{}
                         << QString("The agent could not turn off Fast mode.");
    QTest::newRow("switch-rejected") << false << QString{} << QString{} << QString("Tier rejected");
    QTest::newRow("disappeared") << true << QString("S") << QString("Tier rejected") << QString{};
    QTest::newRow("fallback") << true << QString("S") << QString("Retry at midnight") << QString{};
    QTest::newRow("live-update") << true << QString("FS") << QString("Cooldown") << QString{};
    QTest::newRow("accepted") << false << QString("S") << QString{} << QString{};
  }

  void configureTier() {
    QFETCH(bool, fast);
    QFETCH(QString, reports);
    QFETCH(QString, reason);
    QFETCH(QString, error);
    const auto scenario = QString::fromLatin1(QTest::currentDataTag());
    const auto command =
        QStringLiteral("\"%1\" --agent %2").arg(QCoreApplication::applicationFilePath(), scenario);
    AI::AcpProvider provider("test", "codex");
    provider.configure({{"command", command.toStdString()}});
    provider.start();
    QTRY_VERIFY(provider.modelOptions("one").has_value());

    AI::ChatCompletionPayload payload{.serviceTier = fast ? AI::ServiceTier::Fast : AI::ServiceTier::Standard,
                                      .messages = {AI::ChatMessage::fromText(AI::ChatRole::User, "test")}};
    auto stream = provider.createChatCompletion(scenario == "switch-rejected" ? "two" : "one", payload);
    QVERIFY(stream);
    QString actualReports;
    QString actualReason;
    std::optional<QString> failure;
    bool finished = false;
    connect(stream.get(), &AI::AbstractChatCompletionStream::serviceTierChanged, this,
            [&](AI::ServiceTier tier, const std::optional<std::string> &description) {
              actualReports += tier == AI::ServiceTier::Fast ? 'F' : 'S';
              actualReason = QString::fromStdString(description.value_or(""));
            });
    connect(stream.get(), &AI::AbstractChatCompletionStream::errorOccurred, this,
            [&](const std::string &message) { failure = QString::fromStdString(message); });
    connect(stream.get(), &AI::AbstractChatCompletionStream::finished, this, [&] { finished = true; });
    QVERIFY(stream->start());
    QTRY_VERIFY(finished || failure.has_value());
    QCOMPARE(finished, error.isEmpty());
    QCOMPARE(failure.value_or(QString{}), error);
    QCOMPARE(actualReports, reports);
    QCOMPARE(actualReason, reason);
  }
};

int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  const auto args = app.arguments();
  if (args.size() == 3 && args[1] == "--agent") return runAgent(args[2]);
  const auto original = QDir::currentPath();
  QTemporaryDir directory;
  if (!directory.isValid() || !QDir::setCurrent(directory.path())) return 1;
  AcpProviderTest test;
  const auto result = QTest::qExec(&test, argc, argv);
  QDir::setCurrent(original);
  return result;
}

#include "acp-provider.moc"
