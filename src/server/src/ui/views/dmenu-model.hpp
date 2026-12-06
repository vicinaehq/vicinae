#pragma once
#include "ui/views/section-list-model.hpp"
#include "fuzzy/scored.hpp"
#include "generated/ipc-server.hpp"
#include "internal/keyboard/keyboard.hpp"
#include "ui/views/section-source.hpp"
#include <QCoreApplication>
#include <cstddef>
#include <expected>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include <QtQml/qqmlregistration.h>
#include "ui/views/dmenu-model.hpp"
#include <qmimedatabase.h>

struct DMenuAction {
  QString title;
  std::optional<Keyboard::Shortcut> shortcut;

  static std::expected<DMenuAction, std::string> parse(std::string_view spec);
};

class DMenuSection : public SectionSource {
  Q_DECLARE_TR_FUNCTIONS(DMenuSection)

public:
  void setRawEntries(std::vector<std::string_view> entries);
  void setSectionTemplate(std::string_view tpl) { m_sectionTemplate = tpl; }
  void setNoSection(bool v) { m_noSection = v; }
  void setNoQuickLook(bool v) { m_noQuickLook = v; }
  void setOutputFormat(ipc_gen::DMenuOutputFormat format) { m_outputFormat = format; }
  void setFilter(std::string_view query) override;

  QString sectionName() const override;
  int count() const override { return static_cast<int>(m_filtered.size()); }

  void setActions(std::vector<DMenuAction> actions) { m_actions = std::move(actions); }
  void setOnEntryChosen(std::function<void(const QString &, std::optional<int>)> cb) {
    m_onEntryChosen = std::move(cb);
  }
  void setOnFileHighlighted(std::function<void(std::string_view)> cb) { m_onFileHighlighted = std::move(cb); }

  void onSelected(int i) override;
  void addCustomActions(ActionPanelState &panel, const QString &entry) const;

protected:
  QString itemTitle(int i) const override;
  QString itemSubtitle(int i) const override;
  std::optional<ImageURL> itemIcon(int i) const override;
  std::unique_ptr<ActionPanelState> actionPanel(int i) const override;

private:
  using IndexedData = std::pair<std::string_view, std::size_t>;

  IndexedData entryAt(int i) const;
  QString expandSectionName(size_t count) const;
  void selectEntry(const QString &text, std::optional<int> action = std::nullopt) const;

  std::vector<std::string_view> m_entries;
  std::vector<Scored<IndexedData>> m_filtered;
  std::string_view m_sectionTemplate = "Entries ({count})";
  QString m_currentSearchText;
  bool m_noSection = false;
  bool m_noQuickLook = false;
  ipc_gen::DMenuOutputFormat m_outputFormat = ipc_gen::DMenuOutputFormat::Data;

  std::vector<DMenuAction> m_actions;
  std::function<void(const QString &, std::optional<int>)> m_onEntryChosen;
  std::function<void(std::string_view)> m_onFileHighlighted;
};

class DMenuModel : public SectionListModel {
  Q_OBJECT
  QML_ELEMENT
  QML_UNCREATABLE("")
  Q_PROPERTY(QString title READ title CONSTANT)
  Q_PROPERTY(QString placeholder READ placeholder CONSTANT)
  Q_PROPERTY(bool footerVisible READ footerVisible CONSTANT)
  Q_PROPERTY(bool password READ password CONSTANT)
  Q_PROPERTY(bool fileSelected READ fileSelected NOTIFY detailChanged)
  Q_PROPERTY(QString detailName READ detailName NOTIFY detailChanged)
  Q_PROPERTY(QString detailPath READ detailPath NOTIFY detailChanged)
  Q_PROPERTY(QString detailMimeType READ detailMimeType NOTIFY detailChanged)
  Q_PROPERTY(QString detailImageSource READ detailImageSource NOTIFY detailChanged)
  Q_PROPERTY(QString detailTextContent READ detailTextContent NOTIFY detailChanged)

signals:
  void selected(const QString &text, std::optional<int> action);

public:
  DMenuModel(ipc_gen::DMenuRequest data, std::vector<DMenuAction> actions) : m_data(std::move(data)) {
    m_section.setActions(std::move(actions));
  }

  void onAttached() override;
  void setFilter(const QString &text) override;
  void beforePop() override;

  QString title() const { return QString::fromStdString(m_data.navigationTitle.value_or({})); }
  QString placeholder() const { return QString::fromStdString(m_data.placeholder.value_or({})); }
  bool footerVisible() const { return !m_data.noFooter; }
  bool password() const { return m_data.password; }
  bool fileSelected() const { return m_hasDetail; }
  QString detailName() const { return m_detailName; }
  QString detailPath() const { return m_detailPath; }
  QString detailMimeType() const { return m_detailMimeType; }
  QString detailImageSource() const { return m_detailImageSource; }
  QString detailTextContent() const { return m_detailTextContent; }

protected:
  std::unique_ptr<ActionPanelState> emptyActionPanel() override;

private:
  void loadDetail(std::string_view path);
  void clearDetail();

  ipc_gen::DMenuRequest m_data;
  DMenuSection m_section;
  QMimeDatabase m_mimeDb;
  bool m_selected = false;

  bool m_hasDetail = false;
  QString m_detailName;
  QString m_detailPath;
  QString m_detailMimeType;
  QString m_detailImageSource;
  QString m_detailTextContent;
};
