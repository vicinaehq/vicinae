#pragma once
#include "ui/views/bridge-view.hpp"
#include "ui/views/view-utils.hpp"
#include "ui/quick/completion-model.hpp"
#include "builtins/font/font-grid-model.hpp"
#include "ui/views/view-scope.hpp"
#include <QCoreApplication>
#include <QStringList>
#include "command/command-controller.hpp"

class FontBrowserViewHost : public ViewHostBase {
  Q_OBJECT
  Q_PROPERTY(CompletionModel *categoryFilterModel READ categoryFilterModel CONSTANT)
  Q_PROPERTY(int currentCategoryFilter READ currentCategoryFilter NOTIFY currentCategoryFilterChanged)

signals:
  void currentCategoryFilterChanged();

public:
  QUrl qmlComponentUrl() const override { return qml::componentUrl(u"BrowseFontsView"); }
  QUrl qmlSearchAccessoryUrl() const override { return qml::componentUrl(u"CategoryFilterAccessory"); }

  QVariantMap qmlProperties() override {
    return {{QStringLiteral("cmdModel"), QVariant::fromValue(static_cast<QObject *>(&m_model))}};
  }

  void initialize() override {
    BaseView::initialize();
    m_model.setScope(ViewScope(context(), this));
    m_model.initialize();
    setSearchPlaceholderText(m_model.searchPlaceholder());
    m_categoryFilterModel.setStringOptions(categoryFilterOptions());
    restoreCategoryFilter();
  }

  void textChanged(const QString &text) override { m_model.setFilter(text); }
  void loadInitialData() override { m_model.setFilter(searchText()); }

  CompletionModel *categoryFilterModel() { return &m_categoryFilterModel; }

  int currentCategoryFilter() const { return m_currentCategoryFilter; }

  Q_INVOKABLE void setCategoryFilter(int index) {
    if (index == m_currentCategoryFilter) return;
    m_currentCategoryFilter = index;
    emit currentCategoryFilterChanged();

    m_model.setCategoryFilter(index <= 0 ? std::nullopt : std::optional<int>(index - 1));
    command()->storage().setItem("fontCategory", categoryFilterKeys().value(index));

    if (!searchText().isEmpty()) m_model.setFilter(searchText());
  }

private:
  QStringList categoryFilterOptions() const {
    QStringList options{tr("All")};
    for (const auto &name : m_model.categoryNames()) {
      options << QCoreApplication::translate("font-categories", qPrintable(name));
    }
    return options;
  }

  QStringList categoryFilterKeys() const {
    QStringList keys{QStringLiteral("All")};
    keys << m_model.categoryNames();
    return keys;
  }

  void restoreCategoryFilter() {
    const auto saved = command()->storage().getItem("fontCategory");
    if (saved.isUndefined() || saved.isNull()) return;
    const int index = categoryFilterKeys().indexOf(saved.toString());
    if (index > 0) setCategoryFilter(index);
  }

  FontGridModel m_model{this};
  CompletionModel m_categoryFilterModel{this};
  int m_currentCategoryFilter = 0;
};
