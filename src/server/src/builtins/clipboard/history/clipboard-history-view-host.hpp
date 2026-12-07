#pragma once
#include <QtQml/qqmlregistration.h>
#include <QDateTime>
#include <QFileSystemWatcher>
#include <QTimer>
#include <chrono>
#include <filesystem>
#include "builtins/clipboard/history/clipboard-history-model.hpp"
#include "ui/views/bridge-view.hpp"
#include "ui/quick/completion-model.hpp"
#include "ui/views/section-list-model.hpp"
#include "services/clipboard/clipboard-db.hpp"
#include "ui/views/view-utils.hpp"

class ClipboardHistoryController;
class ClipboardService;

class ClipboardHistoryViewHost : public ViewHostBase {
  Q_OBJECT
  QML_NAMED_ELEMENT(ClipboardHistoryViewHost)
  QML_UNCREATABLE("")
  Q_PROPERTY(QString itemCountText READ itemCountText NOTIFY itemCountTextChanged)
  Q_PROPERTY(QString clipboardStatusText READ clipboardStatusText NOTIFY clipboardStatusChanged)
  Q_PROPERTY(QString clipboardStatusIcon READ clipboardStatusIcon NOTIFY clipboardStatusChanged)
  Q_PROPERTY(bool canToggleMonitoring READ canToggleMonitoring CONSTANT)
  Q_PROPERTY(CompletionModel *kindFilterModel READ kindFilterModel CONSTANT)
  Q_PROPERTY(int currentKindFilter READ currentKindFilter NOTIFY currentKindFilterChanged)
  Q_PROPERTY(bool hasDetail READ hasDetail NOTIFY detailChanged)
  Q_PROPERTY(bool hasDetailError READ hasDetailError NOTIFY detailChanged)
  Q_PROPERTY(QString detailType READ detailType NOTIFY detailChanged)
  Q_PROPERTY(QString detailTextContent READ detailTextContent NOTIFY detailChanged)
  Q_PROPERTY(QString detailImageSource READ detailImageSource NOTIFY detailChanged)
  Q_PROPERTY(QString detailSize READ detailSize NOTIFY detailChanged)
  Q_PROPERTY(QString detailCopiedAt READ detailCopiedAt NOTIFY detailChanged)
  Q_PROPERTY(QString detailMd5 READ detailMd5 NOTIFY detailChanged)
  Q_PROPERTY(QString detailEncryptionIcon READ detailEncryptionIcon NOTIFY detailChanged)
  Q_PROPERTY(QString detailErrorTitle READ detailErrorTitle NOTIFY detailChanged)
  Q_PROPERTY(QString detailErrorDescription READ detailErrorDescription NOTIFY detailChanged)
  Q_PROPERTY(bool hasLinkPreview READ hasLinkPreview NOTIFY detailChanged)
  Q_PROPERTY(QString detailLinkTitle READ detailLinkTitle NOTIFY detailChanged)
  Q_PROPERTY(QString detailLinkDescription READ detailLinkDescription NOTIFY detailChanged)
  Q_PROPERTY(QString detailLinkImageSource READ detailLinkImageSource NOTIFY detailChanged)
  Q_PROPERTY(QStringList searchTerms READ searchTerms NOTIFY searchTermsChanged)

public:
  explicit ClipboardHistoryViewHost();
  ~ClipboardHistoryViewHost() override;

  QUrl qmlComponentUrl() const override;
  QUrl qmlSearchAccessoryUrl() const override;
  QVariantMap qmlProperties() override;
  void loadInitialData() override;
  void textChanged(const QString &text) override;
  void initialize() override;
  void onReactivated() override;
  void beforePop() override;

  Q_INVOKABLE void toggleMonitoring();
  Q_INVOKABLE void setKindFilter(int kind);

  SectionListModel *listModel() const override { return const_cast<SectionListModel *>(&m_model); }
  CompletionModel *kindFilterModel() { return &m_kindFilterModel; }
  QString itemCountText() const { return m_itemCountText; }
  QString clipboardStatusText() const { return m_clipboardStatusText; }
  QString clipboardStatusIcon() const { return m_clipboardStatusIcon; }
  bool canToggleMonitoring() const { return m_canToggleMonitoring; }
  int currentKindFilter() const { return m_currentKindFilter; }
  bool hasDetail() const { return m_hasDetail; }
  bool hasDetailError() const { return m_hasDetailError; }
  QString detailType() const { return m_detailType; }
  QString detailTextContent() const { return m_detailTextContent; }
  QString detailImageSource() const { return m_detailImageSource; }
  QString detailSize() const { return m_detailSize; }
  QString detailCopiedAt() const { return m_detailCopiedAt; }
  QString detailMd5() const { return m_detailMd5; }
  QString detailEncryptionIcon() const { return m_detailEncryptionIcon; }
  QString detailErrorTitle() const { return m_detailErrorTitle; }
  QString detailErrorDescription() const { return m_detailErrorDescription; }
  bool hasLinkPreview() const { return m_hasLinkPreview; }
  QString detailLinkTitle() const { return m_detailLinkTitle; }
  QString detailLinkDescription() const { return m_detailLinkDescription; }
  QString detailLinkImageSource() const { return m_detailLinkImageSource; }
  QStringList searchTerms() const { return m_searchTerms; }

signals:
  void itemCountTextChanged();
  void clipboardStatusChanged();
  void currentKindFilterChanged();
  void detailChanged();
  void searchTermsChanged();

private:
  static constexpr std::chrono::milliseconds DETAIL_FILE_DEBOUNCE{300};

  void handleMonitoringChanged(bool monitoring);
  void updateSearchTerms(const QString &text);
  void handleDataRetrieved(int totalCount);
  void loadDetail(const ClipboardHistoryEntry &entry);
  void clearDetail();
  void reloadDetail();
  void watchDetailFile(const std::filesystem::path &path);
  void unwatchDetailFile();
  void reloadChangedDetailFile();
  void saveDropdownFilter(const QString &value);
  std::optional<QString> getSavedDropdownFilter();

  SectionListModel m_model{this};
  CompletionModel m_kindFilterModel{this};
  ClipboardHistorySection m_section;
  ClipboardHistoryController *m_controller = nullptr;
  ClipboardService *m_clipman = nullptr;
  QMimeDatabase m_mimeDb;

  QString m_itemCountText = tr("Loading...");
  QString m_clipboardStatusText;
  QString m_clipboardStatusIcon;
  bool m_canToggleMonitoring = false;
  int m_currentKindFilter = 0;

  bool m_hasDetail = false;
  bool m_hasDetailError = false;
  QString m_detailType;
  QString m_detailTextContent;
  QString m_detailImageSource;
  QString m_detailSize;
  QString m_detailCopiedAt;
  QString m_detailMd5;
  QString m_detailEntryId;
  bool m_detailStale = false;
  QString m_detailFile;
  QDateTime m_detailFileModifiedAt;
  QFileSystemWatcher m_detailFileWatcher;
  QTimer m_detailFileDebounce;
  QString m_detailEncryptionIcon;
  QString m_detailErrorTitle;
  QString m_detailErrorDescription;
  bool m_hasLinkPreview = false;
  QString m_detailLinkTitle;
  QString m_detailLinkDescription;
  QString m_detailLinkImageSource;
  QStringList m_searchTerms;
};
