#pragma once
#include <QMimeData>
#include <memory>
#include <optional>
#include <span>
#include "services/clipboard/clipboard-content.hpp"
#include "services/clipboard/clipboard-server.hpp"

namespace Clipboard {

std::optional<ClipboardSelection> selectionFromMimeData(const QMimeData *mimeData);
std::unique_ptr<QMimeData> mimeDataForContent(const Content &content);
std::unique_ptr<QMimeData> mimeDataForSelection(const ClipboardSelection &selection);

/**
 * The most preferred non-empty plain text offer, or `selection.offers.end()` if there is none.
 */
std::vector<ClipboardDataOffer>::const_iterator findPlainTextOffer(const ClipboardSelection &selection);

/**
 * The selection as plain text: its preferred plain text offer, or its HTML converted to text.
 */
std::optional<QString> plainTextForSelection(const ClipboardSelection &selection);

/**
 * Whether a selection made of these formats carries formatting that can be dropped to get plain text.
 */
bool hasDroppableFormatting(std::span<const QString> mimeTypes);

} // namespace Clipboard
