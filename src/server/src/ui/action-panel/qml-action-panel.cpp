#include "ui/action-panel/qml-action-panel.hpp"
#include <QPointer>
#include "internal/keyboard/keybind-manager.hpp"

namespace {

class QmlActionProxy : public AbstractAction {
public:
  QmlActionProxy(QmlAction *action, const QString &title, const std::optional<ImageURL> &icon)
      : AbstractAction(title, icon), m_action(action) {}

  void execute(ApplicationContext *) override {
    if (m_action) m_action->trigger();
  }

private:
  QPointer<QmlAction> m_action;
};

constexpr ActionPanelState::ShortcutPreset toShortcutPreset(QmlActionPanel::Preset preset) {
  switch (preset) {
  case QmlActionPanel::List:
    return ActionPanelState::ShortcutPreset::List;
  case QmlActionPanel::Form:
    return ActionPanelState::ShortcutPreset::Form;
  case QmlActionPanel::None:
    break;
  }
  return ActionPanelState::ShortcutPreset::None;
}

} // namespace

std::shared_ptr<AbstractAction> QmlAction::build() {
  auto action = std::make_shared<QmlActionProxy>(
      this, m_title, m_icon.isValid() ? std::optional(m_icon.imageUrl()) : std::nullopt);
  action->setPrimary(m_primary);
  if (m_danger) action->setStyle(AbstractAction::Style::Danger);
  if (!m_shortcut.isEmpty()) {
    const auto bind = KeybindManager::instance()->findById(m_shortcut);
    const auto shortcut = bind ? Keyboard::Shortcut(*bind) : Keyboard::Shortcut(m_shortcut);
    if (shortcut.isValid()) {
      action->setShortcut(shortcut);
    } else {
      qWarning() << "ViewAction: unknown shortcut" << m_shortcut;
    }
  }
  return action;
}

void QmlActionSection::setModel(const QVariantList &model) {
  m_model = model;
  generate();
}

void QmlActionSection::setDelegate(QQmlComponent *delegate) {
  if (m_delegate == delegate) return;
  m_delegate = delegate;
  generate();
}

void QmlActionSection::generate() {
  for (auto *action : m_generated) {
    action->deleteLater();
  }
  m_generated.clear();

  if (m_delegate) {
    m_generated.reserve(static_cast<std::size_t>(m_model.size()));
    for (const auto &entry : m_model) {
      auto *object = m_delegate->createWithInitialProperties({{QStringLiteral("modelData"), entry}},
                                                             m_delegate->creationContext());
      if (auto *action = qobject_cast<QmlAction *>(object)) {
        action->setParent(this);
        connect(action, &QmlAction::changed, this, &QmlActionSection::changed);
        m_generated.emplace_back(action);
      } else {
        qWarning() << "ActionSection: the delegate must be a ViewAction" << m_delegate->errorString();
        if (object) object->deleteLater();
      }
    }
  }

  emit changed();
}

std::unique_ptr<ActionPanelState> QmlActionPanel::build() const {
  auto state = std::make_unique<ActionPanelState>();
  state->setShortcutPreset(toShortcutPreset(m_preset));

  // actions declared outside of a section are grouped in an unnamed one
  ActionPanelSectionState *loose = nullptr;

  for (auto *item : m_items) {
    if (const auto *section = qobject_cast<QmlActionSection *>(item)) {
      loose = nullptr;
      auto *target = state->createSection(section->title());
      for (const auto *actions : {&section->items(), &section->generated()}) {
        for (auto *action : *actions) {
          if (action->enabled()) target->addAction(action->build());
        }
      }
    } else if (auto *action = qobject_cast<QmlAction *>(item); action && action->enabled()) {
      if (!loose) loose = state->createSection();
      loose->addAction(action->build());
    }
  }

  return state;
}
