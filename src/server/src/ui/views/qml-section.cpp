#include "ui/views/qml-section.hpp"
#include <QQmlContext>
#include <QQmlEngine>
#include "ui/action-panel/qml-action-panel.hpp"
#include "ui/image/image-url.hpp"

namespace {

constexpr double SUBTITLE_WEIGHT = 0.6;

QString text(const QJSValue &object, const QString &name) {
  const auto value = object.property(name);
  return value.isUndefined() || value.isNull() ? QString() : value.toString();
}

std::optional<ImageURL> image(const QJSValue &object, const QString &name) {
  const auto value = object.property(name).toVariant();
  if (!value.canConvert<ImageUrl>()) return std::nullopt;
  const auto url = value.value<ImageUrl>();
  return url.isValid() ? std::optional(url.imageUrl()) : std::nullopt;
}

std::optional<ColorLike> color(const QJSValue &object, const QString &name) {
  const auto value = text(object, name);
  if (value.isEmpty()) return std::nullopt;
  if (const auto tint = ImageURL::tintForName(value); tint != SemanticColor::InvalidTint) return tint;
  return QColor(value);
}

AccessoryList accessories(const QJSValue &list) {
  AccessoryList result;
  if (!list.isArray()) return result;

  const auto count = list.property(QStringLiteral("length")).toUInt();
  result.reserve(count);
  for (quint32 i = 0; i < count; ++i) {
    const auto entry = list.property(i);
    result.emplace_back(ListAccessory{
        .text = text(entry, QStringLiteral("text")),
        .color = color(entry, QStringLiteral("color")),
        .tooltip = text(entry, QStringLiteral("tooltip")),
        .fillBackground = entry.property(QStringLiteral("fill")).toBool(),
        .icon = image(entry, QStringLiteral("icon")),
    });
  }
  return result;
}

std::vector<fuzzy::OwnedWeightedField> keywords(const QJSValue &list) {
  std::vector<fuzzy::OwnedWeightedField> result;
  if (!list.isArray()) return result;

  const auto count = list.property(QStringLiteral("length")).toUInt();
  result.reserve(count);
  for (quint32 i = 0; i < count; ++i) {
    const auto entry = list.property(i);
    if (entry.isObject()) {
      const auto weight = entry.property(QStringLiteral("weight"));
      result.emplace_back(text(entry, QStringLiteral("text")).toStdString(),
                          weight.isNumber() ? weight.toNumber() : 1.0);
    } else if (!entry.isUndefined() && !entry.isNull()) {
      result.emplace_back(entry.toString().toStdString(), 1.0);
    }
  }
  return result;
}

} // namespace

void QmlSection::initialize() { notifyChanged(); }

void QmlSection::setName(const QString &name) {
  if (m_name == name) return;
  m_name = name;
  emit nameChanged();
  notifyItemsRefreshed();
}

void QmlSection::setSourceItems(const QJSValue &items) {
  m_sourceItems = items;
  emit itemsChanged();
  reload();
}

void QmlSection::setRow(const QJSValue &row) {
  m_row = row;
  emit rowChanged();
  reload();
}

void QmlSection::setDetail(const QJSValue &detail) {
  m_detail = detail;
  emit detailChanged();
  notifyDetailChanged();
}

void QmlSection::reload() {
  std::vector<QmlSectionRow> rows;

  if (m_sourceItems.isObject()) {
    const auto count = m_sourceItems.property(QStringLiteral("length")).toUInt();
    rows.reserve(count);
    for (quint32 i = 0; i < count; ++i) {
      rows.emplace_back(describe(m_sourceItems.property(i)));
    }
  }

  setItems(std::move(rows));
}

QmlSectionRow QmlSection::describe(const QJSValue &item) const {
  QmlSectionRow row{.item = item};
  const auto description = m_row.isCallable() ? m_row.call({item}) : item;

  if (description.isError()) {
    qWarning() << "Section.row failed:" << description.toString();
    return row;
  }

  row.title = text(description, QStringLiteral("title"));
  row.subtitle = text(description, QStringLiteral("subtitle"));
  row.id = text(description, QStringLiteral("id"));
  if (row.id.isEmpty()) row.id = row.title;
  row.icon = image(description, QStringLiteral("icon"));
  row.accessories = accessories(description.property(QStringLiteral("accessories")));
  row.keywords = keywords(description.property(QStringLiteral("keywords")));

  if (row.keywords.empty()) {
    row.keywords.emplace_back(row.title.toStdString(), 1.0);
    if (!row.subtitle.isEmpty()) row.keywords.emplace_back(row.subtitle.toStdString(), SUBTITLE_WEIGHT);
  }

  return row;
}

std::optional<ListItemDetail> QmlSection::displayDetail(const QmlSectionRow &row) const {
  if (!m_detail.isCallable()) return std::nullopt;

  const auto detail = m_detail.call({row.item});
  if (detail.isError()) {
    qWarning() << "Section.detail failed:" << detail.toString();
    return std::nullopt;
  }
  if (!detail.isObject()) return std::nullopt;

  return ListItemDetail{
      .metadata = detail.property(QStringLiteral("metadata")).toVariant().toList(),
      .markdown = text(detail, QStringLiteral("markdown")),
      .baseUrl = QUrl(text(detail, QStringLiteral("baseUrl"))),
      .text = text(detail, QStringLiteral("text")),
  };
}

std::unique_ptr<ActionPanelState> QmlSection::buildActionPanel(const QmlSectionRow &row) const {
  if (!m_actions) return nullptr;

  const auto item = QVariant::fromValue(row.item);

  // one panel serves every item: pointing it at another one only re-evaluates its bindings
  if (m_panel) {
    m_panel->setProperty("item", item);
  } else {
    auto *context = m_actions->creationContext();
    auto *object = m_actions->createWithInitialProperties({{QStringLiteral("item"), item}},
                                                          context ? context : qmlContext(this));
    m_panel = qobject_cast<QmlActionPanel *>(object);

    if (!m_panel) {
      qWarning() << "Section.actions must be an ActionPanel:" << m_actions->errorString();
      if (object) object->deleteLater();
      return nullptr;
    }

    m_panel->setParent(const_cast<QmlSection *>(this));
  }

  auto state = m_panel->build();
  state->setShortcutPreset(ActionPanelState::ShortcutPreset::List);
  return state;
}
