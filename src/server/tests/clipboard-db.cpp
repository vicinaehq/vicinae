#include <algorithm>
#include <chrono>
#include <filesystem>
#include <optional>
#include <utility>
#include <QDateTime>
#include <QTemporaryDir>
#include <catch2/catch_test_macros.hpp>
#include "services/clipboard/clipboard-db.hpp"

namespace {
class ClipboardDatabaseFixture {
  QTemporaryDir m_dir;

public:
  std::filesystem::path databasePath() const {
    REQUIRE(m_dir.isValid());
    return std::filesystem::path(m_dir.path().toStdString()) / "clipboard.db";
  }

  ClipboardDatabase database{databasePath()};
  const QString id = QStringLiteral("selection");
  const QString mimeType = QStringLiteral("text/plain");

  ClipboardDatabaseFixture() { database.runMigrations(); }

  bool addTextOffer(const QString &selectionId, const QString &offerId, const QString &text) {
    return database.insertOffer({.id = offerId,
                                 .selectionId = selectionId,
                                 .mimeType = mimeType,
                                 .textPreview = text,
                                 .md5sum = offerId,
                                 .encryption = ClipboardEncryptionType::None,
                                 .kind = ClipboardOfferKind::Text,
                                 .size = static_cast<quint64>(text.size())}) &&
           database.indexSelectionContent(selectionId, text);
  }

  void seedSelection() {
    REQUIRE(database.transaction([&](auto *) {
      return database.insertSelection({.id = id,
                                       .offerCount = 1,
                                       .hash = QStringLiteral("original-offer"),
                                       .preferredMimeType = mimeType,
                                       .kind = ClipboardOfferKind::Text,
                                       .createdAt = -500,
                                       .updatedAt = -100,
                                       .pinnedAt = 0}) &&
             addTextOffer(id, QStringLiteral("original-offer"), QStringLiteral("original contents"));
    }));
  }

  void seedRetentionSelection(const QString &selectionId, std::int64_t updatedAt = 0,
                              std::optional<std::int64_t> pinnedAt = std::nullopt, bool withOffer = true) {
    const auto offerId = selectionId + QStringLiteral("-offer");
    REQUIRE(database.transaction([&](auto *) {
      return database.insertSelection({.id = selectionId,
                                       .offerCount = withOffer ? 1 : 0,
                                       .hash = offerId,
                                       .preferredMimeType = mimeType,
                                       .kind = ClipboardOfferKind::Text,
                                       .createdAt = updatedAt,
                                       .updatedAt = updatedAt,
                                       .pinnedAt = pinnedAt}) &&
             (!withOffer || addTextOffer(selectionId, offerId, selectionId));
    }));
  }

  ClipboardSelectionRecord read() {
    auto record = database.readSelectionRecord(id);
    REQUIRE(record);
    if (*record) return std::move(**record);
    FAIL("Expected a saved clipboard selection");
    std::unreachable();
  }

  bool matches(const QString &query) { return !database.query(10, 0, {.query = query}).data.empty(); }
};
} // namespace

TEST_CASE_METHOD(ClipboardDatabaseFixture, "clipboard history preserves imported timestamps",
                 "[clipboard-db]") {
  seedSelection();

  const auto record = read();
  CHECK(record.createdAt == -500);
  CHECK(record.updatedAt == -100);
  CHECK(record.pinnedAt == 0);

  const auto history = database.query();
  REQUIRE(history.data.size() == 1);
  CHECK(history.data.front().updatedAt == -100);
  CHECK(history.data.front().pinnedAt == 0);
}

TEST_CASE_METHOD(ClipboardDatabaseFixture, "clipboard sync pages by selection ID", "[clipboard-db]") {
  const auto first = QStringLiteral("alpha");
  const auto second = QStringLiteral("beta");
  const auto last = QStringLiteral("charlie");
  seedRetentionSelection(last, 0, std::nullopt, false);
  seedRetentionSelection(second, 900, 0);
  seedRetentionSelection(first, 100);
  REQUIRE(addTextOffer(first, QStringLiteral("extra-offer"), QStringLiteral("extra")));

  const auto firstPage = database.listSelectionRecords({}, 1);
  REQUIRE(firstPage);
  REQUIRE(firstPage->size() == 1);
  CHECK(firstPage->front().id == first);
  CHECK(firstPage->front().offers.size() == 2);

  REQUIRE(database.updateSelectionTimestamps(first, 2000, std::nullopt));
  REQUIRE(database.updateSelectionTimestamps(second, 0, std::nullopt));
  const auto nextPage = database.listSelectionRecords(first, 2);
  REQUIRE(nextPage);
  REQUIRE(nextPage->size() == 2);
  CHECK((*nextPage)[0].id == second);
  CHECK((*nextPage)[0].updatedAt == 0);
  CHECK((*nextPage)[0].pinnedAt == 0);
  CHECK((*nextPage)[1].id == last);
  CHECK((*nextPage)[1].offers.empty());

  const auto finalPage = database.listSelectionRecords(last, 1);
  REQUIRE(finalPage);
  CHECK(finalPage->empty());
}

TEST_CASE_METHOD(ClipboardDatabaseFixture,
                 "clipboard recency and pin timestamps can be patched independently", "[clipboard-db]") {
  seedSelection();

  REQUIRE(database.updateSelectionTimestamps(id, 300, std::nullopt));
  auto record = read();
  CHECK(record.createdAt == -500);
  CHECK(record.updatedAt == 300);
  CHECK(record.pinnedAt == 0);

  std::optional<std::optional<std::int64_t>> unpin;
  unpin.emplace(std::nullopt);
  REQUIRE(database.updateSelectionTimestamps(id, std::nullopt, unpin));
  record = read();
  CHECK(record.updatedAt == 300);
  CHECK_FALSE(record.pinnedAt);

  const auto before = QDateTime::currentSecsSinceEpoch();
  REQUIRE(database.setPinned(id, true));
  REQUIRE(database.tryBubbleUpSelection(id));
  const auto after = QDateTime::currentSecsSinceEpoch();
  record = read();
  REQUIRE(record.pinnedAt);
  CHECK(record.pinnedAt >= before);
  CHECK(record.pinnedAt <= after);
  CHECK(record.updatedAt >= before);
  CHECK(record.updatedAt <= after);
}

TEST_CASE_METHOD(ClipboardDatabaseFixture, "clipboard keywords can overlap searchable offer content",
                 "[clipboard-db]") {
  seedSelection();

  REQUIRE(database.setKeywords(id, QStringLiteral("original contents")));
  REQUIRE(database.setKeywords(id, QStringLiteral("metadata")));
  CHECK(matches(QStringLiteral("original contents")));
  CHECK(matches(QStringLiteral("metadata")));

  REQUIRE(database.setKeywords(id, QString{}));
  CHECK(matches(QStringLiteral("original contents")));
  CHECK_FALSE(matches(QStringLiteral("metadata")));
}

TEST_CASE_METHOD(ClipboardDatabaseFixture,
                 "clipboard offer and metadata updates commit or roll back together", "[clipboard-db]") {
  seedSelection();
  REQUIRE(database.applyGeneratedMetadata(id, QStringLiteral("generated title"), QStringLiteral("autotag")));
  CHECK(read().textPreview == QStringLiteral("generated title"));

  const auto replace = [&](bool fail) {
    return database.transaction([&](auto *) {
      if (!database.setSelectionOfferMetadata(id, QStringLiteral("replacement"), 1, mimeType,
                                              ClipboardOfferKind::Text) ||
          !database.setKeywords(id, QStringLiteral("manualtag")) ||
          !database.updateSelectionTimestamps(id, 300, std::optional<std::int64_t>(250)) ||
          !database.clearSelectionOffers(id) ||
          !addTextOffer(id, QStringLiteral("replacement"), QStringLiteral("replacement contents"))) {
        return false;
      }
      return !fail || addTextOffer(id, QStringLiteral("replacement"), QStringLiteral("duplicate"));
    });
  };

  REQUIRE_FALSE(replace(true));
  auto record = read();
  REQUIRE(record.offers.size() == 1);
  CHECK(record.offers.front().id == QStringLiteral("original-offer"));
  CHECK(record.updatedAt == -100);
  CHECK(record.pinnedAt == 0);
  CHECK(record.keywords == QStringLiteral("autotag"));
  CHECK(record.keywordsGenerated);
  CHECK(matches(QStringLiteral("generated title")));
  CHECK_FALSE(matches(QStringLiteral("replacement")));

  REQUIRE(replace(false));
  record = read();
  REQUIRE(record.offers.size() == 1);
  CHECK(record.offers.front().id == QStringLiteral("replacement"));
  CHECK(record.createdAt == -500);
  CHECK(record.updatedAt == 300);
  CHECK(record.pinnedAt == 250);
  CHECK(record.keywords == QStringLiteral("manualtag"));
  CHECK_FALSE(record.keywordsGenerated);
  CHECK(matches(QStringLiteral("replacement")));
  CHECK(matches(QStringLiteral("manualtag")));
  CHECK_FALSE(matches(QStringLiteral("generated title")));
  CHECK_FALSE(matches(QStringLiteral("autotag")));
}

TEST_CASE_METHOD(ClipboardDatabaseFixture, "clipboard clear reports every removed selection once",
                 "[clipboard-db]") {
  const auto pinned = QStringLiteral("pinned");
  const auto tagged = QStringLiteral("tagged");
  const auto generated = QStringLiteral("generated");
  const auto untagged = QStringLiteral("untagged");
  const auto offerless = QStringLiteral("offerless");
  seedRetentionSelection(pinned, 0, 0);
  seedRetentionSelection(tagged);
  seedRetentionSelection(generated);
  seedRetentionSelection(untagged);
  seedRetentionSelection(offerless, 0, std::nullopt, false);
  REQUIRE(addTextOffer(untagged, QStringLiteral("extra-offer"), QStringLiteral("extra")));
  REQUIRE(database.setKeywords(tagged, QStringLiteral("manual")));
  REQUIRE(database.applyGeneratedMetadata(generated, QStringLiteral("title"), QStringLiteral("automatic")));

  const auto selective = database.removeAll(true).value_or(RemovedSelections{});
  CHECK(selective.selections == std::vector{generated, offerless, untagged});
  CHECK(selective.offers.size() == 3);
  CHECK(std::ranges::contains(selective.offers, QStringLiteral("extra-offer")));
  CHECK_FALSE(matches(QStringLiteral("automatic")));
  CHECK(matches(QStringLiteral("manual")));

  seedRetentionSelection(offerless, 0, std::nullopt, false);
  const auto full = database.removeAll().value_or(RemovedSelections{});
  CHECK(full.selections.size() == 3);
  CHECK(std::ranges::contains(full.selections, offerless));
  CHECK(std::ranges::contains(full.selections, pinned));
  CHECK(std::ranges::contains(full.selections, tagged));
  CHECK_FALSE(database.findSelection(offerless));
  CHECK(database.query().data.empty());
}

TEST_CASE_METHOD(ClipboardDatabaseFixture, "clipboard eviction includes offerless selections",
                 "[clipboard-db]") {
  using namespace std::chrono_literals;
  const auto recent = QStringLiteral("recent");
  const auto offerless = QStringLiteral("offerless");
  const auto tagged = QStringLiteral("tagged");
  seedRetentionSelection(offerless, 0, std::nullopt, false);
  seedRetentionSelection(tagged);
  seedRetentionSelection(recent, QDateTime::currentSecsSinceEpoch());
  REQUIRE(database.setKeywords(tagged, QStringLiteral("manual")));

  const auto selective = database.evictOlderThan(24h).value_or(RemovedSelections{});
  CHECK(selective.selections == std::vector{offerless});
  CHECK(selective.offers.empty());
  CHECK_FALSE(database.findSelection(offerless));
  CHECK(database.findSelection(tagged));

  const auto unfiltered = database.evictOlderThan(24h, false).value_or(RemovedSelections{});
  CHECK(unfiltered.selections == std::vector{tagged});
  CHECK(unfiltered.offers == std::vector{QStringLiteral("tagged-offer")});
  CHECK_FALSE(matches(QStringLiteral("manual")));
  CHECK(database.findSelection(recent));
}

TEST_CASE_METHOD(ClipboardDatabaseFixture, "clipboard batch removal failure preserves selections and index",
                 "[clipboard-db]") {
  using namespace std::chrono_literals;
  auto connection = db::Database::open(databasePath());
  REQUIRE(connection);
  seedRetentionSelection(QStringLiteral("another"));
  seedSelection();
  REQUIRE(database.setPinned(id, false));
  REQUIRE(connection->exec(R"(
    CREATE TRIGGER reject_removal BEFORE DELETE ON selection
    WHEN old.id = 'selection' BEGIN SELECT RAISE(ABORT, 'test'); END
  )"));

  CHECK_FALSE(database.removeAll());
  CHECK_FALSE(database.removeAll(true));
  CHECK_FALSE(database.evictOlderThan(24h));
  CHECK(database.findSelection(QStringLiteral("another")));
  CHECK(read().offers.size() == 1);
  CHECK(matches(QStringLiteral("original contents")));
}
