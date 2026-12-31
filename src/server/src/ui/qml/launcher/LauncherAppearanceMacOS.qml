pragma ComponentBehavior: Bound
import QtQuick
import Vicinae

LauncherAppearance {
    windowBackground: MaterialColorsMacOS.tint(Theme.background, Config.windowOpacity)
    dividerComponent: ContentDividerMacOS {}
    searchDividerVisible: Config.searchBarDivider ?? false
    overlaySearchBar: true
    contentInset: 0
    floatingStatusBar: true
    contentBottomInset: 24
    rowInset: Config.listItemInset ?? 8
    rowLeftPadding: rowInset + (Config.listItemPadding ?? 6)
    rowRightPadding: rowInset + (Config.listItemPadding ?? 8)
    rowContentMargin: rowInset + (Config.listItemPadding ?? 4) + 4
    rowTextSpacing: 10
    sectionHeaderHeight: 24
    selectedText: Config.blurEnabled ? Theme.foreground : Theme.listItemSelectionFg
    selectedSecondaryText: Config.blurEnabled ? Theme.textMuted : Theme.listItemSecondarySelectionFg
    hoveredText: Config.blurEnabled ? Theme.foreground : Theme.listItemHoverFg
    hoveredSecondaryText: Config.blurEnabled ? Theme.textMuted : Theme.listItemSecondaryHoverFg
    gridSelectionOutline: {
        if (!Config.blurEnabled)
            return Config.withAlpha(Theme.foreground, Theme.isDark ? 0.72 : 0.5);
        return Config.withAlpha(Theme.foreground, Theme.isDark ? (active ? 0.32 : 0.18) : (active ? 0.26 : 0.14));
    }
    gridHoverOutline: Config.withAlpha(Theme.foreground, Config.blurEnabled ? (Theme.isDark ? 0.12 : 0.10) : (Theme.isDark ? 0.28 : 0.22))
    gridSelectionBorderWidth: Config.blurEnabled ? 1 : 2
    gridHoverBorderWidth: Config.blurEnabled ? 1 : 2
    gridFill: Config.blurEnabled ? Config.withAlpha(Theme.foreground, Theme.isDark ? 0.025 : 0.02) : Config.withAlpha(Qt.tint(Theme.gridItemBackground, Config.withAlpha(Theme.foreground, Theme.isDark ? 0.07 : 0.02)), Config.surfaceOpacity)
    gridSelectionFill: Config.blurEnabled ? MaterialColorsMacOS.selection(active) : gridFill
    gridHoverFill: Config.blurEnabled ? MaterialColorsMacOS.hover : gridFill
    gridContentEffect: RoundedClipMacOS {}
    delegateBackdrop: "transparent"
    selectionFill: Config.blurEnabled ? MaterialColorsMacOS.selection(active) : Config.withAlpha(Theme.listItemSelectionBg, Config.surfaceOpacity)
    hoverFill: Config.blurEnabled ? MaterialColorsMacOS.hover : Config.withAlpha(Theme.foreground, Theme.isDark ? 0.055 : 0.035)
}
