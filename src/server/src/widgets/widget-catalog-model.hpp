#pragma once
#include <filesystem>
#include <QAbstractListModel>
#include <QPointer>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>
#include <memory>
#include <optional>
#include <vector>
#include "widgets/widget-controller.hpp"

class ExtensionWidgetCommand;
class PreferenceFormModel;
class WidgetSession;

/**
 * Every widget that can be added to the row, with a live preview of each while previews are on, as in Manage
 * Widgets.
 */
class WidgetCatalogModel : public QAbstractListModel {
  Q_OBJECT
  QML_NAMED_ELEMENT(WidgetCatalogModel)
  QML_UNCREATABLE("provided by the launcher and the settings")
  Q_PROPERTY(bool full READ full NOTIFY fullChanged)
  Q_PROPERTY(bool visible READ visible WRITE setVisible NOTIFY visibleChanged)
  Q_PROPERTY(bool previewing READ previewing WRITE setPreviewing NOTIFY previewingChanged)
  Q_PROPERTY(int count READ rowCount NOTIFY countChanged)
  // only the widgets of this extension, when filtering
  Q_PROPERTY(QString provider READ provider WRITE setProvider NOTIFY countChanged)
  Q_PROPERTY(PreferenceFormModel *preferenceModel READ preferenceModel CONSTANT)

signals:
  void fullChanged();
  void visibleChanged();
  void previewingChanged();
  void countChanged();

public:
  enum Role {
    WidgetIdRole = Qt::UserRole + 1,
    WidgetTitleRole,
    ExtensionTitleRole,
    DescriptionRole,
    IconRole,
    AddedRole,
    UnitsRole,
    CardStateRole,
    ContentRole,
    PageItemsRole,
    PageRole,
    PageCountRole,
    PerPageRole,
    SelectedRole,
    HasPreferencesRole,
  };

  static constexpr int PREVIEW_UNITS = 4;

  WidgetCatalogModel(WidgetController &controller, bool filtered, QObject *parent = nullptr);
  ~WidgetCatalogModel() override;

  int rowCount(const QModelIndex &parent = {}) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QHash<int, QByteArray> roleNames() const override;

  bool full() const;
  bool visible() const;
  void setVisible(bool visible);
  bool previewing() const { return m_previewing; }
  void setPreviewing(bool previewing);

  QString provider() const { return m_provider; }
  void setProvider(const QString &provider);
  PreferenceFormModel *preferenceModel() const { return m_preferences; }

  // adds the widget to the row, or removes it when it's already there
  Q_INVOKABLE void toggle(int index);
  Q_INVOKABLE void loadPreferences(int index);
  Q_INVOKABLE int indexOf(const QString &widgetId) const;

private:
  struct Entry {
    std::shared_ptr<ExtensionWidgetCommand> widget;
    std::filesystem::file_time_type builtAt;
    WidgetController::CardState state = WidgetController::CardState::Loading;
    // the last render, presented again when the theme changes
    std::optional<WidgetModel> model;
    QVariantMap content;
    QPointer<WidgetSession> session;
  };

  void rebuild();
  void startPreviews();
  void stopPreviews();
  void startPreview(Entry &entry);
  void stopPreview(Entry &entry);
  void notify(const Entry &entry);

  WidgetController &m_controller;
  PreferenceFormModel *m_preferences = nullptr;
  bool m_filtered = false;
  QString m_provider;
  std::vector<std::unique_ptr<Entry>> m_entries;
  bool m_previewing = false;
};
