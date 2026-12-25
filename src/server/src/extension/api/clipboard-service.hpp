#pragma once
#include "generated/tsapi.hpp"
#include "services/clipboard/clipboard-service.hpp"
#include "services/paste/paste-service.hpp"

class ExtClipboardService : public tsapi::AbstractClipboard {
  using Void = tsapi::Result<void>;

public:
  ExtClipboardService(tsapi::RpcTransport &transport, ClipboardService &clipboard, PasteService &paste)
      : AbstractClipboard(transport), m_clipboard(clipboard), m_paste(paste) {}

  Void::Future copy(tsapi::ClipboardContent content, tsapi::ClipboardOptions options) override {
    m_clipboard.copyContent(parseContent(content), {.concealed = options.concealed});
    return Void::ok();
  }

  Void::Future paste(tsapi::ClipboardContent content) override {
    m_paste.pasteContent(parseContent(content));
    return Void::ok();
  }

  Void::Future clear() override {
    m_clipboard.clear();
    return Void::ok();
  }

  tsapi::Result<tsapi::ClipboardReadContent>::Future readContent() override {
    auto rc = m_clipboard.readContent();
    tsapi::ClipboardReadContent result;

    result.text = rc.text.toStdString();
    if (rc.html) result.html = rc.html->toStdString();
    if (!rc.urls.empty()) {
      result.urls.emplace();
      result.urls->reserve(rc.urls.size());
      for (const auto &url : rc.urls)
        result.urls->emplace_back(url.toString().toStdString());
    }

    result.observedAt =
        rc.observedAt.transform([](std::int64_t value) { return static_cast<double>(value); });
    return tsapi::Result<tsapi::ClipboardReadContent>::ok(std::move(result));
  }

  tsapi::Result<tsapi::ClipboardHistoryPage>::Future listHistory(std::optional<std::string> cursor,
                                                                 std::optional<std::uint32_t> limit) override;
  tsapi::Result<tsapi::ClipboardHistoryReadResult>::Future
  readHistory(std::string id, std::optional<std::vector<std::string>> mimeTypes) override;
  tsapi::Result<bool>::Future copyHistory(std::string id) override;
  tsapi::Result<tsapi::ClipboardHistoryInsertResult>::Future
  insertHistory(tsapi::ClipboardHistoryInsert entry) override;
  tsapi::Result<bool>::Future
  updateHistory(std::string id, tsapi::ClipboardHistoryUpdate patch,
                std::optional<tsapi::ClipboardHistoryMutationOrigin> origin) override;
  tsapi::Result<bool>::Future
  removeHistory(std::string id, std::optional<tsapi::ClipboardHistoryMutationOrigin> origin) override;
  Void::Future setHistoryEvents(bool enabled) override;

private:
  static Clipboard::Content parseContent(const tsapi::ClipboardContent &content) {
    if (content.html) {
      return Clipboard::Html{.html = QString::fromStdString(*content.html),
                             .text = content.text ? std::optional(QString::fromStdString(*content.text))
                                                  : std::nullopt};
    }
    if (content.urls && !content.urls->empty()) {
      std::vector<QUrl> urls;
      urls.reserve(content.urls->size());
      for (const auto &url : *content.urls)
        urls.emplace_back(QString::fromStdString(url));
      return Clipboard::Urls{std::move(urls)};
    }
    if (content.text) return Clipboard::Text(QString::fromStdString(*content.text));
    return {};
  }

  ClipboardService &m_clipboard;
  PasteService &m_paste;
  QMetaObject::Connection m_historyConnection;
};
