#pragma once
#include <QtQml/qqmlregistration.h>
#include <QDateTime>
#include <QFileSystemWatcher>
#include <QTimer>
#include <chrono>
#include <filesystem>
#include <optional>
#include "builtins/clipboard/history/clipboard-history-section.hpp"
#include "ui/quick/completion-model.hpp"
#include "ui/views/section-list-model.hpp"
#include "services/clipboard/clipboard-db.hpp"
#include "ui/views/view-utils.hpp"

class ClipboardHistoryController;
class ClipboardService;

class ClipboardHistoryModel : public SectionListModel {
  Q_OBJECT
  QML_ELEMENT
  // undefined until the first page is there
  Q_PROPERTY(QVariant totalCount READ totalCount NOTIFY totalCountChanged)
  Q_PROPERTY(CompletionModel *categoryFilterModel READ categoryFilterModel CONSTANT)
  Q_PROPERTY(int currentCategoryFilter READ currentCategoryFilter NOTIFY currentCategoryFilterChanged)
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
  Q_PROPERTY(QStringList searchTerms READ searchTerms NOTIFY searchTermsChanged)

public:
  Q_INVOKABLE void setCategoryFilter(int kind);

  explicit ClipboardHistoryModel(QObject *parent = nullptr);
  ~ClipboardHistoryModel() override;

  void setFilter(const QString &text) override;

  CompletionModel *categoryFilterModel() { return &m_kindFilterModel; }
  QVariant totalCount() const { return m_totalCount ? QVariant(*m_totalCount) : QVariant(); }
  int currentCategoryFilter() const { return m_currentKindFilter; }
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
  QStringList searchTerms() const { return m_searchTerms; }

signals:
  void totalCountChanged();
  void currentCategoryFilterChanged();
  void detailChanged();
  void searchTermsChanged();

protected:
  void onAttached() override;

private:
  static constexpr std::chrono::milliseconds DETAIL_FILE_DEBOUNCE{300};

  void updateSearchTerms(const QString &text);
  void loadDetail(const ClipboardHistoryEntry &entry);
  void clearDetail();
  void reloadDetail();
  void watchDetailFile(const std::filesystem::path &path);
  void unwatchDetailFile();
  void reloadChangedDetailFile();
  void saveDropdownFilter(const QString &value);
  std::optional<QString> getSavedDropdownFilter();

  CompletionModel m_kindFilterModel{this};
  ClipboardHistorySection m_section;
  ClipboardHistoryController *m_controller = nullptr;
  ClipboardService *m_clipman = nullptr;
  QMimeDatabase m_mimeDb;

  std::optional<int> m_totalCount;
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
  QStringList m_searchTerms;
};
