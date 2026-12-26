// A style turns (category, theme tokens) into paints for the five roles an
// icon drawing may use:
//   tile    the squircle ground
//   paper   the main mass of the glyph (casts a shadow)
//   paper2  a mass sitting behind the main one
//   ink     detail drawn on top of paper
//   accent  the highlight each icon is allowed, where it sits on the tile
//   spot    the same highlight where it sits on paper instead
//   coin    the badge disc in the bottom-right corner, and `mark` the sign on it
// Everything here stays inside what QtSvg renders (see README "QtSvg rules").
import { SIZE, squircle } from './kit.mjs';
import { themes, mix, lighten, darken, iconTone, shift } from './tokens.mjs';

const T = themes.dark;
const INK = T.background; // #0f1014
const PARCHMENT = themes.light.background; // #faf8f4

// Category -> pigment. Pigments are the Inkwell semantic colours, so the set
// stays inside the theme's own gamut instead of inventing a second palette.
export const categories = {
  clay: T.red,
  amber: T.orange,
  sand: T.accent,
  moss: T.green,
  sage: T.cyan,
  // The theme's blue and purple are tuned for text on ink; as whole tiles they
  // shout over the earth tones, so they are steeped in ink first.
  azure: mix(T.blue, '#3d4a73', 0.5),
  iris: mix(T.purple, '#5b4a7d', 0.5),
  slate: '#565966',
};

const grad = (id, stops, attrs = `x1="0" y1="0" x2="0" y2="${SIZE}"`) =>
  `<linearGradient id="${id}" gradientUnits="userSpaceOnUse" ${attrs}>${stops
    .map(([o, c, a]) => `<stop offset="${o}" stop-color="${c}"${a === undefined ? '' : ` stop-opacity="${a}"`}/>`)
    .join('')}</linearGradient>`;

const shadow = (id, color, opacity, blur = 2.2, dy = 2.4) =>
  `<filter id="${id}" filterUnits="userSpaceOnUse" x="0" y="0" width="${SIZE}" height="${SIZE}"><feGaussianBlur in="SourceAlpha" stdDeviation="${blur}" result="b"/><feOffset in="b" dy="${dy}" result="o"/><feFlood flood-color="${color}" flood-opacity="${opacity}" result="f"/><feComposite in="f" in2="o" operator="in" result="s"/><feMerge><feMergeNode in="s"/><feMergeNode in="SourceGraphic"/></feMerge></filter>`;

const TILE = squircle(2, 2, 104, 25);
const RIM = squircle(2.75, 2.75, 102.5, 24.4);

function tile({ top, bottom, rimLight = 0.42, rimDark = 0.28, sheen = 0.16 }) {
  return {
    defs:
      grad('tile', [[0, top], [1, bottom]]) +
      grad('rim', [[0, '#ffffff', rimLight], [0.45, '#ffffff', 0], [0.6, '#000000', 0], [1, '#000000', rimDark]]) +
      `<radialGradient id="sheen" gradientUnits="userSpaceOnUse" cx="30" cy="0" r="86"><stop offset="0" stop-color="#ffffff" stop-opacity="${sheen}"/><stop offset="1" stop-color="#ffffff" stop-opacity="0"/></radialGradient>`,
    body: `<path d="${TILE}" fill="url(#tile)"/><path d="${TILE}" fill="url(#sheen)"/><path d="${RIM}" fill="none" stroke="url(#rim)" stroke-width="1.5"/>`,
  };
}

// Category -> tint. A tint is one of the theme's own colours; the app already
// gives each extension's tile one of these.
const TINTS = { clay: 'red', amber: 'orange', sand: 'accent', moss: 'green', sage: 'cyan', azure: 'blue', iris: 'purple', slate: 'neutral' };
const NEUTRAL_TINT = '#80848a';
// The same categories as plain hues, for a look that ignores the theme.
const PLAIN = { red: '#e5534b', orange: '#f08a3c', accent: '#d9a53a', green: '#3fa568', cyan: '#2fa39a', blue: '#3b82f6', purple: '#8b5cf6' };

// White glyphs on a tinted tile: nothing here has a colour of its own, so the
// only hue in an icon is its tile. The accent is a barely tinted white on the
// tile and the tile colour itself on paper, so it reads on either ground.
//
// Every colour that depends on the tint is an XML entity declared at the top
// of the file. That keeps the SVG valid on its own, and lets the app restate
// those few lines for the active theme (retintCommandIcon in image-renderer.cpp
// does the same arithmetic as here).
function neutral(tint, palette) {
  const tone = iconTone(tint === 'neutral' ? NEUTRAL_TINT : palette[tint]);
  return {
    entities: {
      tint,
      tileTop: shift(tone, 0.025, -0.03, 0.1),
      tileBottom: shift(tone, -0.015, 0.06, -0.05),
      tone,
      deep: shift(tone, 0, 0.04, -0.2),
      accentLight: mix('#ffffff', tone, 0.08),
      accentDark: mix('#ffffff', tone, 0.24),
    },
    tile: tile({ top: '&tileTop;', bottom: '&tileBottom;', rimLight: 0.3, rimDark: 0.2, sheen: 0.1 }),
    defs: grad('paper', [[0.15, '#ffffff'], [0.9, '#e2e5eb']]) + grad('accent', [[0.15, '&accentLight;'], [0.9, '&accentDark;']]) + shadow('lift', '&deep;', 0.5),
    roles: {
      paper: { paint: 'url(#paper)', filter: 'lift' },
      paper2: { paint: '#ffffff', opacity: 0.45 },
      ink: { paint: '&deep;' },
      accent: { paint: 'url(#accent)', filter: 'lift' },
      spot: { paint: '&tone;' },
      coin: { paint: 'url(#paper)', filter: 'lift' },
      mark: { paint: '&deep;' },
    },
  };
}

const parchment = id => grad(id, [[0.15, '#ffffff'], [0.9, mix(PARCHMENT, '#cfc5ae', 0.75)]]);
const brass = id => grad(id, [[0.15, lighten(T.syntaxFunction, 0.12)], [0.9, darken(T.accent, 0.14)]]);

export const styles = {
  // Follows the active theme: tiles take the theme's tints, glyphs are white.
  neutral: {
    label: 'Neutral',
    blurb: 'White glyphs on tiles tinted by the active theme, darkened where needed so the glyph always reads.',
    themed: true,
    build: (category, theme) => neutral(TINTS[category], theme),
  },
  // The same treatment on fixed hues, identical under every theme.
  plain: {
    label: 'Neutral, fixed hues',
    blurb: 'The same white glyphs on one fixed set of plain hues, whatever the theme.',
    build: category => neutral(TINTS[category], PLAIN),
  },
  // A: category-coloured grounds, parchment glyphs, one brass accent.
  pigment: {
    label: 'Pigment',
    blurb: 'Pigment-dyed tiles, parchment cut-outs, a single brass accent.',
    build(category) {
      const p = categories[category];
      const deep = mix(darken(p, 0.55), INK, 0.25);
      return {
        tile: tile({ top: lighten(p, 0.14), bottom: mix(darken(p, 0.3), INK, 0.12) }),
        defs: parchment('paper') + brass('accent') + shadow('lift', deep, 0.55),
        roles: {
          paper: { paint: 'url(#paper)', filter: 'lift' },
          paper2: { paint: lighten(p, 0.7), opacity: 0.72 },
          ink: { paint: deep },
          accent: { paint: 'url(#accent)', filter: 'lift' },
          spot: { paint: 'url(#accent)' },
          // Brass on a sand tile disappears, so there the coin is struck in ink.
          coin: category === 'sand' ? { paint: deep, filter: 'lift' } : { paint: 'url(#accent)', filter: 'lift' },
          mark: { paint: category === 'sand' ? '#fbf7ee' : deep },
        },
      };
    },
  },
  // B: every tile is ink; colour only ever arrives as sand.
  ink: {
    label: 'Ink & Sand',
    blurb: 'Every tile is a pool of ink. Parchment glyphs, sand is the only colour.',
    build(category) {
      const p = categories[category];
      const top = mix('#3a3c49', p, 0.1), bottom = mix('#191a20', p, 0.04);
      return {
        tile: tile({ top, bottom, rimLight: 0.3, sheen: 0.1 }),
        defs: parchment('paper') + brass('accent') + shadow('lift', '#000000', 0.5),
        roles: {
          paper: { paint: 'url(#paper)', filter: 'lift' },
          paper2: { paint: '#8b8d99', opacity: 0.7 },
          ink: { paint: mix(INK, '#3a3c49', 0.35) },
          accent: { paint: 'url(#accent)', filter: 'lift' },
          spot: { paint: 'url(#accent)' },
          coin: { paint: 'url(#accent)', filter: 'lift' },
          mark: { paint: mix(INK, '#3a3c49', 0.35) },
        },
      };
    },
  },
  // C: parchment tiles, ink-drawn glyphs, the pigment is the accent.
  paper: {
    label: 'Paper',
    blurb: 'Parchment tiles, glyphs drawn in ink, pigment used as the accent.',
    build(category) {
      const p = categories[category];
      return {
        tile: tile({ top: '#fffdf8', bottom: '#ddd4c0', rimLight: 0.9, rimDark: 0.16, sheen: 0 }),
        defs:
          grad('paper', [[0.15, '#4a4c5a'], [0.9, '#1d1e25']]) +
          grad('accent', [[0.15, lighten(p, 0.12)], [0.9, darken(p, 0.18)]]) +
          shadow('lift', '#6b5c3a', 0.35, 1.6, 1.8),
        roles: {
          paper: { paint: 'url(#paper)', filter: 'lift' },
          paper2: { paint: '#8c8676', opacity: 0.75 },
          ink: { paint: '#f6f1e6' },
          accent: { paint: 'url(#accent)', filter: 'lift' },
          spot: { paint: 'url(#accent)' },
          coin: { paint: 'url(#accent)', filter: 'lift' },
          mark: { paint: '#f6f1e6' },
        },
      };
    },
  },
};

/** Compose one icon in one style into a standalone SVG string. `theme` only matters to themed styles. */
export function compose(icon, styleId, kit, theme = themes.dark) {
  const style = styles[styleId].build(icon.category, theme);
  const role = name => (...shapes) => {
    const r = style.roles[name];
    const attrs = `${r.filter ? ` filter="url(#${r.filter})"` : ''}${r.opacity ? ` opacity="${r.opacity}"` : ''}`;
    return `<g${attrs}>${shapes.flat().join('').replaceAll(kit.PAINT, r.paint)}</g>`;
  };
  const roles = Object.fromEntries(Object.keys(style.roles).map(name => [name, role(name)]));
  const layers = icon.draw({ ...kit, ...roles });
  const prolog = style.entities
    ? `<?xml version="1.0" encoding="UTF-8"?>\n<!DOCTYPE svg [\n${Object.entries(style.entities).map(([name, value]) => `  <!ENTITY ${name} "${value}">`).join('\n')}\n]>\n`
    : '';
  return `${prolog}<svg xmlns="http://www.w3.org/2000/svg" width="${SIZE}" height="${SIZE}" viewBox="0 0 ${SIZE} ${SIZE}"><defs>${style.tile.defs}${style.defs}</defs>${style.tile.body}${layers.flat().join('')}</svg>\n`;
}
