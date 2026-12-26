// Palettes come straight out of Vicinae's two built-in themes so the studio
// can never drift from what the app ships.
import { readFileSync } from 'node:fs';

const THEME_SOURCE = new URL('../../../src/server/src/theme/theme-file.cpp', import.meta.url);

function parseTheme(source, fn) {
  const start = source.indexOf(`ThemeFile ThemeFile::${fn}()`);
  if (start < 0) throw new Error(`theme ${fn} not found in theme-file.cpp`);
  const body = source.slice(start, source.indexOf('return ThemeFile(data);', start));
  const theme = { name: /data\.name = "([^"]+)"/.exec(body)[1] };
  for (const [, key, hex] of body.matchAll(/SemanticColor::(\w+), QColor\("(#[0-9a-fA-F]{6})"\)/g)) {
    theme[key[0].toLowerCase() + key.slice(1)] = hex.toLowerCase();
  }
  return theme;
}

const source = readFileSync(THEME_SOURCE, 'utf8');
export const themes = { dark: parseTheme(source, 'vicinaeDark'), light: parseTheme(source, 'vicinaeLight') };

const rgb = hex => [1, 3, 5].map(i => parseInt(hex.slice(i, i + 2), 16));
const hex = c => '#' + c.map(v => Math.round(Math.min(255, Math.max(0, v))).toString(16).padStart(2, '0')).join('');
/** Linear sRGB mix: t=0 gives a, t=1 gives b. */
export const mix = (a, b, t) => hex(rgb(a).map((v, i) => v + (rgb(b)[i] - v) * t));
export const lighten = (c, t) => mix(c, '#ffffff', t);
export const darken = (c, t) => mix(c, '#000000', t);

// ---- other themes ---------------------------------------------------------

const THEME_DIR = new URL('../../../extra/themes/', import.meta.url);
const camel = k => k.replace(/_(\w)/g, (_, c) => c.toUpperCase());

/** Read the colours the studio needs out of one of the bundled .toml themes. */
export function loadTheme(file) {
  const text = readFileSync(new URL(`${file}.toml`, THEME_DIR), 'utf8');
  const theme = { name: /^name = "([^"]+)"/m.exec(text)[1] };
  let section = '';
  for (const line of text.split('\n')) {
    const head = /^\[([\w.]+)\]/.exec(line);
    if (head) section = head[1];
    const pair = /^(\w+) = "(#[0-9a-fA-F]{6})/.exec(line);
    if (!pair) continue;
    if (section === 'colors.core' || section === 'colors.accents') theme[camel(pair[1])] = pair[2].toLowerCase();
    if (section === 'colors.list.item.selection' && pair[1] === 'background') theme.listItemSelectionBackground = pair[2].toLowerCase();
  }
  theme.backgroundBorder = theme.border;
  return theme;
}

/** The themes a style is judged on: the two built-ins, then a spread of the bundled ones. */
export const gallery = {
  'vicinae-dark': themes.dark,
  'vicinae-light': themes.light,
  ...Object.fromEntries(
    ['catppuccin-mocha', 'catppuccin-latte', 'gruvbox-dark', 'nord', 'tokyo-night', 'dracula', 'rose-pine-dawn', 'solarized-light'].map(f => [f, loadTheme(f)]),
  ),
};

// ---- HSL, mirroring QColor so tiles match image-renderer.cpp ---------------

function toHsl(c) {
  const [r, g, b] = rgb(c).map(v => v / 255), max = Math.max(r, g, b), min = Math.min(r, g, b), l = (max + min) / 2, d = max - min;
  if (!d) return [0, 0, l];
  const s = d / (1 - Math.abs(2 * l - 1));
  const h = max === r ? ((g - b) / d + 6) % 6 : max === g ? (b - r) / d + 2 : (r - g) / d + 4;
  return [h / 6, s, l];
}

function fromHsl(h, s, l) {
  const k = n => (n + h * 12) % 12, a = s * Math.min(l, 1 - l);
  return hex([0, 8, 4].map(n => 255 * (l - a * Math.max(-1, Math.min(k(n) - 3, 9 - k(n), 1)))));
}

const clamp = (v, lo, hi) => Math.min(hi, Math.max(lo, v));

/** clampTileTone(): pull any theme tint into the one tonal band tiles use. */
export function tileTone(c) {
  let [h, s, l] = toHsl(c);
  if (s > 0.05) s = clamp(s, 0.55, 0.8);
  return fromHsl(h, s, clamp(l, 0.42, 0.52));
}

/** Shift hue, saturation and lightness, as the tile gradient does. */
export function shift(c, dh, ds, dl) {
  const [h, s, l] = toHsl(c);
  return fromHsl((h + dh + 1) % 1, clamp(s + ds, 0, 1), clamp(l + dl, 0, 1));
}

// ---- contrast -------------------------------------------------------------

function luminance(c) {
  const [r, g, b] = rgb(c).map(v => (v / 255 <= 0.03928 ? v / 255 / 12.92 : ((v / 255 + 0.055) / 1.055) ** 2.4));
  return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

/** WCAG contrast ratio, as ContrastHelper::getContrastRatio. */
export function contrast(a, b) {
  const [hi, lo] = [luminance(a), luminance(b)].sort((x, y) => y - x);
  return (hi + 0.05) / (lo + 0.05);
}

// A white glyph needs this much contrast against the middle of its tile.
export const GLYPH_CONTRAST = 3.6;

/**
 * The tile tone for an illustrated icon: the usual tile tone, then darkened
 * until a white glyph reads on it. Yellows, greens and cyans are bright at the
 * lightness tiles use, and unlike a flat glyph an illustration cannot switch
 * to a dark fill.
 */
export function iconTone(c) {
  let [h, s, l] = toHsl(tileTone(c));
  while (contrast('#ffffff', fromHsl(h, s, l)) < GLYPH_CONTRAST && l > 0.2) l -= 0.01;
  return fromHsl(h, s, l);
}
