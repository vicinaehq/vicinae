#include "actions/color-actions.hpp"
#include "actions/clipboard-actions.hpp"
#include "ui/action-panel/action-panel-state.hpp"
#include <array>
#include <utility>

CopyColorAsAction::CopyColorAsAction(const color::Rgba &color)
    : ListSubmenuAction(tr("Copy Color as..."), BuiltinIcon::CopyClipboard), m_color(color) {}

std::unique_ptr<ActionPanelState> CopyColorAsAction::buildState(ApplicationContext *) const {
  using color::Format;

  const auto formats = std::to_array<std::pair<Format, QString>>({
      {Format::Hex, tr("Hex")},
      {Format::HexAlpha, tr("Hex with Alpha")},
      {Format::Rgba, QStringLiteral("RGBA")},
      {Format::RgbaPercent, tr("RGBA (Percentage)")},
      {Format::RgbCss4, QStringLiteral("RGB (CSS4)")},
      {Format::Hsl, QStringLiteral("HSL")},
      {Format::Hsla, tr("HSL with Alpha")},
      {Format::HslCss4, QStringLiteral("HSL (CSS4)")},
      {Format::Hwb, QStringLiteral("HWB")},
      {Format::Lab, QStringLiteral("Lab")},
      {Format::Lch, QStringLiteral("LCH")},
      {Format::Oklab, QStringLiteral("Oklab")},
      {Format::Oklch, QStringLiteral("Oklch")},
#ifdef Q_OS_MACOS
      {Format::NSColor, QStringLiteral("NSColor (macOS)")},
      {Format::UIColor, QStringLiteral("UIColor (iOS)")},
#endif
  });

  auto panel = std::make_unique<ActionPanelState>();
  auto *section = panel->createSection();

  for (const auto &[format, title] : formats) {
    auto text = QString::fromStdString(color::format(m_color, format));
    section->addAction(new CopyToClipboardAction(Clipboard::Text{std::move(text)}, title));
  }

  return panel;
}
