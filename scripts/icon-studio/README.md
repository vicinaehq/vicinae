# Icon studio

Draws the full-colour icons of Vicinae's built-in commands, and shows them the
way the app draws them, so they can be designed by looking rather than guessing.

The shipped set lives in `src/server/command-icons/` and is generated from
here. Do not edit those SVGs by hand.

## The loop

1. Draw or change an icon in `src/icons.mjs` (geometry) or a style in
   `src/styles.mjs` (materials and colour).
2. `node build.mjs --small` (a second or two). It shows every icon at 22 and 16
   real pixels, magnified with hard pixels. That is what a 1x display draws,
   and most Linux desktops are 1x, so judge the drawing here first.
3. `node build.mjs --style neutral --group power` for the same icons large and
   in launcher rows, once they hold up small. `--only id,id` picks single icons.
4. `node build.mjs --emit` writes the shipping set and its `.qrc`, and fails if
   the app refers to an icon that is not drawn.

`node artifact.mjs [--out dir]` writes a single-file HTML review page with every
style side by side. `node build.mjs --gallery` and `node gallery-page.mjs` show a
sample of each style on ten of the bundled themes, which is how to tell whether
a style only works on the theme it was drawn for.

In C++ an icon is `CommandIcon::url("power-lock")`
(`src/server/src/ui/image/command-icon.hpp`).

## Layout

| Path | What it is |
| --- | --- |
| `src/tokens.mjs` | Palettes, parsed out of `theme-file.cpp` so they cannot drift from the app |
| `src/kit.mjs` | Shape helpers and the squircle tile, on a 108-unit canvas |
| `src/styles.mjs` | Styles: how the tile and the roles `paper`, `paper2`, `ink`, `accent`, `spot`, `coin`, `mark` are painted |
| `src/icons.mjs` | The drawings. One drawing serves every style |
| `tools/qtsvg-render.cpp` | Rasteriser built on QtSvg, mirroring `image-renderer.cpp` |

The sheets need the rasteriser; `--emit` does not. Build it once:

```sh
Q=~/Qt/6.11.1/macos   # any Qt 6 with QtSvg
clang++ -std=c++17 -O2 tools/qtsvg-render.cpp -o bin/qtsvg-render -F$Q/lib \
  -framework QtCore -framework QtGui -framework QtSvg -Wl,-rpath,$Q/lib \
  -I$Q/lib/QtCore.framework/Headers -I$Q/lib/QtGui.framework/Headers -I$Q/lib/QtSvg.framework/Headers
```

## Following the theme

The shipped style, `neutral`, has no colours of its own beyond white: each icon
names one theme tint (`red`, `orange`, `yellow`, `accent`, `green`, `cyan`,
`blue`, `purple` or `neutral`) and every colour derived from it is an XML entity
declared at the top of the file:

```xml
<!DOCTYPE svg [
  <!ENTITY tint "red">
  <!ENTITY tileTop "#d27558">
  ...
]>
```

The file is a valid SVG on its own, drawn for Inkwell. When the app renders it,
`retintCommandIcon()` in `image-renderer.cpp` restates that block from the
active theme. The tile starts from the tone tinted glyph tiles use and is then
darkened until a white glyph has a 3.6:1 contrast on it, since an illustration
cannot switch to a dark fill the way a flat glyph does. If you change the
arithmetic in `neutral()` (`src/styles.mjs`), change it there too.
A style without entities, such as `pigment`, is drawn as is under every theme.

## QtSvg rules

Measured against Qt 6.11.1. Re-check on the oldest Qt the project supports
before leaning on anything new.

| Works | Does not work |
| --- | --- |
| Linear and radial gradients, on fills and on strokes | `clip-path` (silently ignored: shapes spill out) |
| `mask` with `maskUnits="userSpaceOnUse"` | `feDropShadow`, `feComponentTransfer`, `feColorMatrix` |
| Shadow as `feGaussianBlur` > `feOffset` > `feFlood` > `feComposite in` > `feMerge` | An `<image>` that points at another SVG |
| `<use>`, group opacity and transforms, even-odd holes | |

So: no clipping (build the shape instead), and one shadow recipe (`shadow()` in
`styles.mjs`).

## Drawing rules

- Canvas 108 units, tile 2..106, live area 20..88, optical centre 54,54.
- Nothing thinner than 5 units: at 22 px one unit is a fifth of a pixel.
- At most one accent per icon, and it marks the thing the command acts on.
- `accent` goes on the tile and `spot` on paper. A shape that crosses both
  gets an ink halo under it (`haloed`), as badges do.
- If a detail does not survive at 22 px, leave it out at every size.
- A drawing never picks a colour. It picks roles, and the style paints them.
- Variants of a command share its drawing and add a badge (`withBadge`).
- An icon's `category` is its tile tint, and it is the tint the command had
  before it got artwork. Do not recolour a command to balance the set.
- Ink detail is solid, at least 7 units wide, and there are at most two
  marks of it per icon. Faded hairlines turn to smudges at 22 px.
- Third-party marks (Raycast, Discord) and the Vicinae logo are not redrawn.

## Reference artwork

Sheets can show another icon set beside ours for comparison. Such artwork is
someone else's: point `ICON_STUDIO_REFS` at a directory outside the repository
holding the images and a `map.json` (`{ "our-icon-id": "their-file-prefix" }`).
Take the lesson (weight, depth, legibility), never the drawing: nothing from a
reference set is traced, redrawn or committed.
