#include "builtins/vicinae/emoji-grid-model.hpp"
#include "common/enumerate.hpp"
#include "builtins/vicinae/emoji-preferences.hpp"
#include "services/builtin-icon/builtin-icon.hpp"
#include "extension/model/grid-model.hpp"
#include "actions/clipboard-actions.hpp"
#include "ui/views/standard-views.hpp"
#include "navigation-controller.hpp"
#include "service-registry.hpp"
#include "ui/action-panel/action.hpp"
#include "ui/views/base-view.hpp"
#include "utils.hpp"
#include "ui/views/view-utils.hpp"
#include <QCoreApplication>
#include <algorithm>
#include <array>
#include <utility>

namespace {

// Keep in sync with glyph::sections().
[[maybe_unused]] constexpr auto EMOJI_CATEGORY_LABELS = std::to_array<const char *>({
    QT_TRANSLATE_NOOP("emoji-categories", "Smileys & Emotion"),
    QT_TRANSLATE_NOOP("emoji-categories", "People & Body"),
    QT_TRANSLATE_NOOP("emoji-categories", "Animals & Nature"),
    QT_TRANSLATE_NOOP("emoji-categories", "Food & Drink"),
    QT_TRANSLATE_NOOP("emoji-categories", "Travel & Places"),
    QT_TRANSLATE_NOOP("emoji-categories", "Activities"),
    QT_TRANSLATE_NOOP("emoji-categories", "Objects"),
    QT_TRANSLATE_NOOP("emoji-categories", "Symbols"),
    QT_TRANSLATE_NOOP("emoji-categories", "Flags"),
    QT_TRANSLATE_NOOP("emoji-categories", "Math"),
    QT_TRANSLATE_NOOP("emoji-categories", "Arrows"),
    QT_TRANSLATE_NOOP("emoji-categories", "Currency"),
    QT_TRANSLATE_NOOP("emoji-categories", "Punctuation"),
    QT_TRANSLATE_NOOP("emoji-categories", "Shapes"),
    QT_TRANSLATE_NOOP("emoji-categories", "Misc Symbols"),
    QT_TRANSLATE_NOOP("emoji-categories", "Greek"),
    QT_TRANSLATE_NOOP("emoji-categories", "Number Forms"),
    QT_TRANSLATE_NOOP("emoji-categories", "Fancy Letters"),
});

QString getFormattedCodepoint(std::string_view glyph) {
  auto codepoint = qStringFromStdView(glyph).toUcs4().constFirst();
  return QStringLiteral("U+%1").arg(QString::number(static_cast<uint>(codepoint), 16).toUpper(), 4,
                                    QLatin1Char('0'));
}

class VisitEmojiActionWrapper : public ProxyAction {
  std::string_view m_emoji;

public:
  VisitEmojiActionWrapper(std::string_view emoji, AbstractAction *action)
      : ProxyAction(action), m_emoji(emoji) {}
  void executeAfter(ApplicationContext *ctx) override {
    ctx->services->glyphService()->registerVisit(m_emoji);
  }
};

class PinEmojiAction : public AbstractAction {
  std::string_view m_emoji;

public:
  PinEmojiAction(std::string_view emoji) : m_emoji(emoji) {}
  QString title() const override { return QCoreApplication::translate("PinEmojiAction", "Pin emoji"); }
  std::optional<ImageURL> icon() const override { return ImageURL::builtin(BuiltinIcon::Pin); }
  void execute(ApplicationContext *ctx) override { ctx->services->glyphService()->pin(m_emoji); }
};

class UnpinEmojiAction : public AbstractAction {
  std::string_view m_emoji;

public:
  UnpinEmojiAction(std::string_view emoji) : m_emoji(emoji) {}
  QString title() const override { return QCoreApplication::translate("UnpinEmojiAction", "Unpin emoji"); }
  std::optional<ImageURL> icon() const override { return ImageURL::builtin(BuiltinIcon::PinDisabled); }
  void execute(ApplicationContext *ctx) override { ctx->services->glyphService()->unpin(m_emoji); }
};

class ResetEmojiRankingAction : public AbstractAction {
  std::string_view m_emoji;

public:
  ResetEmojiRankingAction(std::string_view emoji) : m_emoji(emoji) {}
  QString title() const override {
    return QCoreApplication::translate("ResetEmojiRankingAction", "Reset ranking");
  }
  std::optional<ImageURL> icon() const override {
    return ImageURL::builtin(BuiltinIcon::ArrowCounterClockwise);
  }
  void execute(ApplicationContext *ctx) override { ctx->services->glyphService()->resetRanking(m_emoji); }
};

class ChangeEmojiSkinToneAction : public AbstractAction {
  std::string_view m_emoji;
  emoji::SkinToneInfo m_toneInfo;
  QString m_emojiIcon;

public:
  ChangeEmojiSkinToneAction(std::string_view emoji, emoji::SkinToneInfo toneInfo, QString icon)
      : m_emoji(emoji), m_toneInfo(toneInfo), m_emojiIcon(std::move(icon)) {}
  QString title() const override {
    return QCoreApplication::translate("ChangeEmojiSkinToneAction", "%1 skin tone")
        .arg(qStringFromStdView(m_toneInfo.displayName));
  }
  std::optional<ImageURL> icon() const override { return ImageURL::emoji(m_emojiIcon); }
  void execute(ApplicationContext *ctx) override {
    ctx->services->glyphService()->setSkinTone(m_emoji, m_toneInfo.tone);
  }
};

class ResetEmojiSkinToneAction : public AbstractAction {
  std::string_view m_emoji;
  QString m_emojiIcon;

public:
  ResetEmojiSkinToneAction(std::string_view emoji, QString icon)
      : m_emoji(emoji), m_emojiIcon(std::move(icon)) {}
  QString title() const override {
    return QCoreApplication::translate("ResetEmojiSkinToneAction", "Reset to preference");
  }
  std::optional<ImageURL> icon() const override { return ImageURL::emoji(m_emojiIcon); }
  void execute(ApplicationContext *ctx) override { ctx->services->glyphService()->resetSkinTone(m_emoji); }
};

class EditEmojiKeywordsAction : public AbstractAction {
  Q_DECLARE_TR_FUNCTIONS(EditEmojiKeywordsAction)
public:
  void execute(ApplicationContext *ctx) override {
    auto glyphService = ctx->services->glyphService();
    auto *view = views::editKeywords(
        QString::fromStdString(glyphService->mapMetadata(m_emoji).keyword),
        [glyphService, emoji = m_emoji](const QString &kw) {
          return glyphService->setKeywords(emoji, kw.toStdString());
        },
        tr("Additional keywords that will be used to index this glyph"));
    ctx->navigation->pushView(view);
    ctx->navigation->setNavigationTitle(title());
  }

  std::optional<ImageURL> icon() const override { return BuiltinIcon::Text; }

  QString title() const override { return tr("Edit keyword"); }

  EditEmojiKeywordsAction(std::string_view emoji) : m_emoji(emoji) {}

private:
  std::string_view m_emoji;
};

std::unique_ptr<ActionPanelState> buildEmojiActionPanel(const glyph::Item *data,
                                                        std::optional<emoji::SkinTone> skinTone,
                                                        const ViewScope &scope) {
  if (!data) return nullptr;

  auto metadata = scope.services()->glyphService()->mapMetadata(data->character);
  auto const defaultTone = skinTone.value_or(emoji::SkinTone::Default);
  auto const tone = metadata.tone.value_or(defaultTone);

  QString const copiedEmoji = data->skinnable ? emoji::applySkinTone(data->character, tone).c_str()
                                              : QString::fromUtf8(data->character);
  QString const defaultToneEmoji = data->skinnable
                                       ? emoji::applySkinTone(data->character, defaultTone).c_str()
                                       : QString::fromUtf8(data->character);

  auto pasteService = scope.services()->pasteService();
  auto panel = std::make_unique<ListActionPanelState>();
  auto *copyEmoji = new CopyToClipboardAction(Clipboard::Text(copiedEmoji),
                                              QCoreApplication::translate("emoji-grid-model", "Copy"));
  auto *copyName =
      new CopyToClipboardAction(Clipboard::Text(QString::fromUtf8(data->name.data(), data->name.size())),
                                QCoreApplication::translate("emoji-grid-model", "Copy name"));
  auto const categoryLabel = glyph::categoryLabel(data->category);
  auto copyCodepoint =
      new CopyToClipboardAction(Clipboard::Text(getFormattedCodepoint(data->character)),
                                QCoreApplication::translate("emoji-grid-model", "Copy unicode codepoint"));
  auto *copyGroup = new CopyToClipboardAction(
      Clipboard::Text(QString::fromUtf8(categoryLabel.data(), categoryLabel.size())),
      QCoreApplication::translate("emoji-grid-model", "Copy category"));
  auto *resetRanking = new ResetEmojiRankingAction(data->character);
  auto editKeyword = new EditEmojiKeywordsAction(data->character);

  editKeyword->setShortcut(Keybind::EditAction);

  auto *mainSection = panel->createSection();

  auto defaultAction = EmojiDefaultAction::Copy;
  if (auto *state = scope.topState(); state && state->sender) {
    if (auto *cmd = state->sender->command())
      defaultAction = cmd->preferences<EmojiPreferences>().defaultAction;
  }

  if (pasteService->supportsPaste()) {
    auto *paste = new PasteToFocusedWindowAction(Clipboard::Text(copiedEmoji));
    if (defaultAction == EmojiDefaultAction::Paste) {
      mainSection->addAction(new VisitEmojiActionWrapper(data->character, paste));
      mainSection->addAction(new VisitEmojiActionWrapper(data->character, copyEmoji));
    } else {
      mainSection->addAction(new VisitEmojiActionWrapper(data->character, copyEmoji));
      mainSection->addAction(new VisitEmojiActionWrapper(data->character, paste));
    }
  } else {
    mainSection->addAction(new VisitEmojiActionWrapper(data->character, copyEmoji));
  }

  mainSection->addAction(copyName);
  mainSection->addAction(copyCodepoint);
  mainSection->addAction(copyGroup);
  mainSection->addAction(editKeyword);
  mainSection->addAction(resetRanking);

  if (metadata.pinnedAt) {
    mainSection->addAction(new UnpinEmojiAction(data->character));
  } else {
    mainSection->addAction(new PinEmojiAction(data->character));
  }

  if (data->skinnable) {
    auto *toneSection = panel->createSection(QCoreApplication::translate("emoji-grid-model", "Skin tones"));

    if (tone != defaultTone)
      toneSection->addAction(new ResetEmojiSkinToneAction(data->character, defaultToneEmoji));

    for (auto const toneInfo : emoji::skinTones()) {
      if (toneInfo.tone == tone || toneInfo.tone == defaultTone) continue;

      QString tonedEmoji = emoji::applySkinTone(data->character, toneInfo.tone).c_str();
      toneSection->addAction(new ChangeEmojiSkinToneAction(data->character, toneInfo, tonedEmoji));
    }
  }

  return panel;
}

} // namespace

// --- EmojiGridSource ---

void EmojiGridSource::setEmojis(const QString &name, std::span<const glyph::Item *const> emojis) {
  m_name = name;
  m_emojis.assign(emojis.begin(), emojis.end());
  notifyChanged();
}

const glyph::Item *EmojiGridSource::emojiAt(int i) const {
  if (i < 0 || std::cmp_greater_equal(i, m_emojis.size())) return nullptr;
  return m_emojis[i];
}

// --- EmojiSourceBase ---

QString EmojiSourceBase::itemTooltip(int i) const {
  const auto *data = emojiAt(i);
  return data ? qStringFromStdView(data->name) : QString{};
}

std::optional<ImageURL> EmojiSourceBase::itemIcon(int i) const {
  const auto *data = emojiAt(i);
  if (!data) return std::nullopt;

  if (data->kind == glyph::Kind::Symbol) return ImageURL::symbol(qStringFromStdView(data->character));

  if (data->skinnable) {
    auto tone = m_skinTone.value_or(emoji::SkinTone::Default);
    if (m_metadata) {
      if (auto it = m_metadata->find(data); it != m_metadata->end() && it->second.tone)
        tone = *it->second.tone;
    }
    return ImageURL::emoji(emoji::applySkinTone(data->character, tone).c_str());
  }
  return ImageURL::emoji(qStringFromStdView(data->character));
}

std::unique_ptr<ActionPanelState> EmojiSourceBase::actionPanel(int i) const {
  return buildEmojiActionPanel(emojiAt(i), m_skinTone, scope());
}

// --- SearchEmojiGridSource ---

void SearchEmojiGridSource::setResults(std::span<Scored<const glyph::Item *>> results) {
  m_results = results;
  notifyChanged();
}

const glyph::Item *SearchEmojiGridSource::emojiAt(int i) const {
  if (i < 0 || std::cmp_greater_equal(i, m_results.size())) return nullptr;
  return m_results[i].data;
}

// --- EmojiGridModel ---

EmojiGridModel::EmojiGridModel(QObject *parent) : SectionGridModel(parent) {}

void EmojiGridModel::onAttached() {
  m_glyphService = scope().services()->glyphService();
  m_sections = glyph::sections();
  setInset(insetRatio(GridInset::Medium));

  if (auto *state = scope().topState(); state && state->sender) {
    if (auto *cmd = state->sender->command()) {
      const auto skinToneId = cmd->preferences<EmojiPreferences>().skinTone;
      if (auto it = std::ranges::find_if(
              emoji::skinTones(), [&](const emoji::SkinToneInfo &info) { return info.id == skinToneId; });
          it != emoji::skinTones().end()) {
        m_skinTone = it->tone;
      }
    }
  }

  for (auto *source : std::array<EmojiSourceBase *, 3>{&m_pinnedSource, &m_recentSource, &m_searchSource}) {
    source->setSkinTone(m_skinTone);
    source->setMetadata(&m_metadataCache);
  }

  connect(this, &SectionGridModel::selectionChanged, this, &EmojiGridModel::updateNavigationTitle);

  refreshMetadataCache();

  regenerateMetaSections();
  rebuildSections();

  connect(m_glyphService, &GlyphService::pinned, this, [this](auto) {
    regenerateMetaSections();
    setSelectFirstOnReset(true);
    rebuildSections();
    setSelectFirstOnReset(false);
    selectFirst();
  });
  connect(m_glyphService, &GlyphService::unpinned, this, [this](auto) {
    regenerateMetaSections();
    setSelectFirstOnReset(true);
    rebuildSections();
    setSelectFirstOnReset(false);
    selectFirst();
  });
  connect(m_glyphService, &GlyphService::rankingReset, this, [this](auto) {
    int const section = selectedSection();
    int const item = selectedItem();

    refreshMetadataCache();
    regenerateMetaSections();

    setSelectFirstOnReset(true);
    rebuildSections();
    setSelectFirstOnReset(false);

    if (section >= 0 && item >= 0) {
      select(section, item);
    } else {
      selectFirst();
    }
  });
  connect(m_glyphService, &GlyphService::visited, this, [this](auto) {
    regenerateMetaSections();
    rebuildSections();
  });
  connect(m_glyphService, &GlyphService::skintoneChanged, this, [this](auto) {
    int const section = selectedSection();
    int const item = selectedItem();

    refreshMetadataCache();

    setSelectFirstOnReset(true);
    rebuildSections();
    setSelectFirstOnReset(false);

    if (section >= 0 && item >= 0) {
      select(section, item);
    } else {
      selectFirst();
    }
  });

  m_categoryFilterModel.setStringOptions(categoryFilterOptions());
  restoreCategoryFilter();
}

void EmojiGridModel::refreshMetadataCache() {
  m_metadataCache.clear();

  auto rows = m_glyphService->getVisited();
  m_metadataCache.reserve(rows.size());

  for (auto &row : rows) {
    m_metadataCache.emplace(row.data, std::move(row));
  }
}

void EmojiGridModel::regenerateMetaSections() {
  m_pinned.clear();
  m_recent.clear();

  for (const auto &visited : m_glyphService->getVisited()) {
    if (visited.pinnedAt) {
      m_pinned.emplace_back(visited.data);
    } else {
      m_recent.emplace_back(visited.data);
    }
  }
}

void EmojiGridModel::rebuildSections() {
  clearSources();
  m_groupSources.clear();

  if (m_displayMode == DisplayMode::Root) {
    if (!m_categoryFilter) {
      m_pinnedSource.setEmojis(tr("Pinned"), m_pinned);
      addSource(&m_pinnedSource);

      m_recentSource.setEmojis(tr("Recently used"), m_recent);
      addSource(&m_recentSource);
    }

    m_groupSources.reserve(m_sections.size());
    for (const auto &section : m_sections) {
      if (m_categoryFilter && section.category != *m_categoryFilter) continue;
      auto &src = m_groupSources.emplace_back();
      src.setSkinTone(m_skinTone);
      src.setMetadata(&m_metadataCache);
      std::vector<const glyph::Item *> items;
      items.reserve(section.members.size());
      for (const auto &item : section.members)
        items.push_back(&item);
      const QByteArray label(section.label.data(), static_cast<qsizetype>(section.label.size()));
      src.setEmojis(QCoreApplication::translate("emoji-categories", label.constData()), items);
      addSource(&src);
    }
  } else {
    m_searchSource.setResults(m_searchResults);
    addSource(&m_searchSource);
  }

  rebuild();
}

void EmojiGridModel::setFilter(const QString &text) {
  m_displayMode = text.isEmpty() ? DisplayMode::Root : DisplayMode::Search;

  if (!text.isEmpty()) {
    auto results = m_glyphService->search(text.toStdString());
    if (m_categoryFilter) {
      m_searchResultsStorage.clear();
      for (const auto &scored : results)
        if (scored.data->category == *m_categoryFilter) m_searchResultsStorage.push_back(scored);
      m_searchResults = m_searchResultsStorage;
    } else {
      m_searchResults = results;
    }
  }

  setSelectFirstOnReset(true);
  rebuildSections();
  setSelectFirstOnReset(false);
  selectFirst();
}

namespace {

QString categoryKey(glyph::Category category) {
  const auto label = glyph::categoryLabel(category);
  return QString::fromUtf8(label.data(), static_cast<qsizetype>(label.size()));
}

} // namespace

QStringList EmojiGridModel::categoryFilterOptions() const {
  QStringList options{tr("All")};
  for (const auto &section : glyph::sections()) {
    const QByteArray label(section.label.data(), static_cast<qsizetype>(section.label.size()));
    options.append(QCoreApplication::translate("emoji-categories", label.constData()));
  }
  return options;
}

void EmojiGridModel::restoreCategoryFilter() {
  const auto saved = scope().command()->storage().getItem("categoryFilter");
  if (saved.isUndefined() || saved.isNull()) return;

  const QString key = saved.toString();
  for (const auto &[index, section] : vicinae::enumerate(glyph::sections())) {
    if (categoryKey(section.category) == key) {
      setCategoryFilter(static_cast<int>(index) + 1);
      return;
    }
  }
}

void EmojiGridModel::setCategoryFilter(int index) {
  if (m_currentCategoryFilter == index) return;
  m_currentCategoryFilter = index;
  emit currentCategoryFilterChanged();

  const auto sections = glyph::sections();
  std::optional<glyph::Category> category;
  if (index >= 1 && std::cmp_less(index - 1, sections.size())) category = sections[index - 1].category;

  filterByCategory(category);
  scope().command()->storage().setItem("categoryFilter",
                                       category ? categoryKey(*category) : QStringLiteral("all"));
  if (!host()->searchText().isEmpty()) host()->clearSearchText();
}

void EmojiGridModel::filterByCategory(std::optional<glyph::Category> category) {
  m_categoryFilter = category;

  setSelectFirstOnReset(true);
  rebuildSections();
  setSelectFirstOnReset(false);
  selectFirst();
}

const glyph::Item *EmojiGridModel::emojiAt(int section, int item) const {
  int sourceIdx, itemIdx;
  if (!resolveSelection(section, item, sourceIdx, itemIdx)) return nullptr;

  auto *source = dynamic_cast<EmojiSourceBase *>(sources()[sourceIdx]);
  return source ? source->emojiAt(itemIdx) : nullptr;
}

QString EmojiGridModel::emojiName(int section, int item) const {
  const auto *data = emojiAt(section, item);
  return data ? qStringFromStdView(data->name) : QString{};
}

void EmojiGridModel::updateNavigationTitle() {
  auto name = emojiName(selectedSection(), selectedItem());
  auto commandName = scope().appContext()->navigation->activeCommand()->name();

  scope().setNavigationTitle(name.isEmpty() ? name : QStringLiteral("%1 - %2").arg(commandName).arg(name));
}
