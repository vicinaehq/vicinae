#pragma once
#include "command/argument.hpp"
#include <QString>
#include <functional>
#include <memory>
#include <optional>

class ActionPanelState;
class BaseView;
class ImageURL;
class NavigationController;
class ServiceRegistry;
struct ApplicationContext;
struct CloseWindowOptions;

class ViewScope {
public:
  ViewScope() = default;
  ViewScope(ApplicationContext *ctx, const BaseView *owner) : m_ctx(ctx), m_owner(owner) {}

  void setActions(std::unique_ptr<ActionPanelState> panel) const;
  void clearActions() const;
  void setNavigationTitle(const QString &title) const;
  void setLoading(bool value) const;

  bool executePrimaryAction() const;
  void closeWindow() const;
  void closeWindow(const CloseWindowOptions &opts) const;
  void pushView(BaseView *view) const;
  template <typename T> void pushView() const { pushView(new T); }
  void showHud(const QString &title) const;
  void showHud(const QString &title, const std::optional<ImageURL> &icon) const;
  void confirmAlert(const QString &title, const QString &desc, const std::function<void()> &onConfirm) const;
  ArgumentValues completionValues() const;
  void createCompletion(const ArgumentList &args, const ImageURL &icon) const;
  void destroyCurrentCompletion() const;

  ServiceRegistry *services() const;
  ApplicationContext *appContext() const { return m_ctx; }

private:
  NavigationController *nav() const;

  ApplicationContext *m_ctx = nullptr;
  const BaseView *m_owner = nullptr;
};
