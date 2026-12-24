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
