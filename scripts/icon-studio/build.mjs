#!/usr/bin/env node
// Builds every icon in every style and writes one review sheet per style.
//
//   node build.mjs                       all styles + the reference sheet
//   node build.mjs --style pigment       one style
//   node build.mjs --group power,media   only those groups
//   node build.mjs --only theme,notes    only those icons
//   node build.mjs --small               the shipping set at 22 and 16 real pixels, magnified
//   node build.mjs --overview            the whole shipping set on one page, both themes
//   node build.mjs --gallery             a sample of each style across ten bundled themes
//   node build.mjs --emit                write the shipping set into src/server/command-icons
//
// Every pixel on a sheet comes out of QtSvg, the rasteriser Vicinae uses, so
// what you critique is what the app would draw. No browser is involved.
import { execFileSync } from 'node:child_process';
import { mkdirSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import * as kit from './src/kit.mjs';
import { icons } from './src/icons.mjs';
import { compose, styles } from './src/styles.mjs';
import { gallery, themes } from './src/tokens.mjs';

export const ROOT = dirname(fileURLToPath(import.meta.url));
// Optional comparison artwork. It is someone else's, so it lives outside the
// repository: a directory of images plus map.json ({ "our-icon-id": "their-file-prefix" }).
export const REFS = process.env.ICON_STUDIO_REFS;
export const SHIPPED_STYLE = 'neutral';
const SHIPPED_DIR = join(ROOT, '..', '..', 'src', 'server', 'command-icons');
const BUILD = join(ROOT, 'build');
const BIG = 88, SMALL = 22, SCALE = 2;

const qt = jobs => {
  if (jobs.length) execFileSync(join(ROOT, 'bin', 'qtsvg-render'), jobs.flat().map(String), { stdio: ['ignore', 'inherit', 'ignore'] });
};

/** Compose + rasterise one style, for one theme if the style follows themes. Returns cells: { ...icon, svg, big, small } (paths). */
export function buildStyle(styleId, set = icons, themeKey = 'vicinae-dark') {
  const sub = styles[styleId].themed ? join(styleId, themeKey) : styleId;
  const dist = join(ROOT, 'dist', sub), raster = join(BUILD, 'raster', sub);
  mkdirSync(dist, { recursive: true });
  mkdirSync(raster, { recursive: true });
  const cells = set.map(icon => {
    const svg = join(dist, `${icon.id}.svg`);
    writeFileSync(svg, compose(icon, styleId, kit, gallery[themeKey]));
    return { ...icon, svg, big: join(raster, `${icon.id}@${BIG * SCALE}.png`), small: join(raster, `${icon.id}@${SMALL * SCALE}.png`) };
  });
  qt(cells.map(c => [c.svg, c.big, BIG * SCALE, c.svg, c.small, SMALL * SCALE]));
  return cells;
}

/** The reference set, for the icons map.json pairs up. Empty when none is configured. */
export function referenceCells(set = icons) {
  let files, map;
  try {
    files = readdirSync(REFS);
    map = JSON.parse(readFileSync(join(REFS, 'map.json'), 'utf8'));
  } catch {
    return [];
  }
  const find = (name, suffix) => files.find(f => new RegExp(`^${name}${suffix}-[A-Za-z0-9_-]{8}\\.(png|svg)$`).test(f));
  const raster = join(BUILD, 'raster', 'reference');
  mkdirSync(raster, { recursive: true });
  const jobs = [];
  const cells = set.filter(i => map[i.id]).flatMap(icon => {
    const large = find(map[icon.id], '_large') ?? find(map[icon.id], ''), small = find(map[icon.id], '') ?? large;
    if (!large) return [];
    const cell = { ...icon, big: join(REFS, large), small: join(REFS, small) };
    for (const key of ['big', 'small']) {
      if (!cell[key].endsWith('.svg')) continue;
      const px = (key === 'big' ? BIG : SMALL) * SCALE, out = join(raster, `${icon.id}@${px}.png`);
      jobs.push([cell[key], out, px]);
      cell[key] = out;
    }
    return [cell];
  });
  qt(jobs);
  return cells;
}

const esc = s => String(s).replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
const text = (x, y, s, { size = 13, weight = 400, fill, opacity = 1, anchor = 'start' } = {}) =>
  `<text x="${x}" y="${y}" font-family="Helvetica Neue" font-size="${size}" font-weight="${weight}" fill="${fill}" opacity="${opacity}" text-anchor="${anchor}">${esc(s)}</text>`;
const image = (x, y, size, path) => `<image x="${x}" y="${y}" width="${size}" height="${size}" xlink:href="${esc(path)}"/>`;

// One theme ground: a grid of large icons, then the icons in launcher rows.
function ground(x, y, w, theme, cells) {
  const t = themes[theme], cols = 5, pad = 18, cellW = (w - 2 * pad) / cols, cellH = BIG + 30;
  const gridRows = Math.ceil(cells.length / cols), listRows = Math.ceil(cells.length / 2), rowH = 38;
  const top = 22;
  const h = pad + top + gridRows * cellH + 8 + listRows * (rowH + 2) + pad;
  let out = `<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="14" fill="${t.background}" stroke="${t.backgroundBorder}"/>`;
  out += text(x + pad, y + pad + 6, t.name, { size: 11, weight: 600, fill: t.foreground, opacity: 0.5 });
  cells.forEach((c, i) => {
    const cx = x + pad + (i % cols) * cellW + cellW / 2, cy = y + pad + top + Math.floor(i / cols) * cellH;
    out += image(cx - BIG / 2, cy, BIG, c.big) + text(cx, cy + BIG + 15, c.id, { size: 10, fill: t.foreground, opacity: 0.55, anchor: 'middle' });
  });
  const listY = y + pad + top + gridRows * cellH + 8, colW = (w - 2 * pad - 10) / 2;
  cells.forEach((c, i) => {
    const rx = x + pad + (i % 2) * (colW + 10), ry = listY + Math.floor(i / 2) * (rowH + 2);
    if (i === 0) out += `<rect x="${rx}" y="${ry}" width="${colW}" height="${rowH}" rx="9" fill="${t.listItemSelectionBackground}"/>`;
    out += image(rx + 9, ry + (rowH - SMALL) / 2, SMALL, c.small);
    out += text(rx + 41, ry + 24, c.title, { weight: 600, fill: t.foreground });
    out += text(rx + colW - 9, ry + 24, c.subtitle, { size: 12, fill: t.foreground, opacity: 0.55, anchor: 'end' });
  });
  return { svg: out, h };
}

/** Rasterise a sheet: title, blurb, and the cells on both built-in themes. */
export function writeSheet(name, title, blurb, cells) {
  const W = 1500, pad = 24, gap = 16, gw = (W - 2 * pad - gap) / 2;
  const dark = ground(pad, 64, gw, 'dark', cells), light = ground(pad + gw + gap, 64, gw, 'light', cells);
  const H = 64 + dark.h + pad;
  const svg = `<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="${W}" height="${H}" viewBox="0 0 ${W} ${H}"><rect width="${W}" height="${H}" fill="#08090b"/>${text(pad, 34, title, { size: 16, weight: 600, fill: '#e7e5e4' })}${text(pad, 53, blurb, { size: 12, fill: '#e7e5e4', opacity: 0.6 })}${dark.svg}${light.svg}</svg>`;
  const file = join(BUILD, `sheet-${name}.svg`), png = join(BUILD, `sheet-${name}.png`);
  writeFileSync(file, svg);
  qt([[file, png, W * SCALE]]);
  return png;
}

// A handful of icons that between them use every tile colour and every role.
export const SAMPLE = ['clipboard', 'files', 'power-off', 'power-sleep', 'power-lock', 'calculator', 'snippets-create', 'ai', 'browser', 'notes', 'media-volume-high', 'theme', 'vicinae-settings', 'wm-switch-workspaces'];
export const SAMPLE_TITLES = ['Clipboard History', 'Search Files', 'Power Off System', 'Put System to Sleep', 'Lock Session', 'Calculator History'];

/** One style across the theme gallery: does it sit well on themes it was not drawn for? */
export function writeGallery(styleId) {
  const set = SAMPLE.map(id => icons.find(i => i.id === id));
  const pad = 22, icon = 44, gap = 14, colW = 2 * pad + SAMPLE.length * (icon + gap) - gap, blockH = 196;
  const keys = Object.keys(gallery), perCol = Math.ceil(keys.length / 2), W = 2 * colW, H = 46 + perCol * blockH;
  let out = `<rect width="${W}" height="${H}" fill="#08090b"/>` + text(pad, 30, `${styles[styleId].label}: ${styles[styleId].blurb}`, { size: 14, weight: 600, fill: '#e7e5e4' });
  keys.forEach((key, n) => {
    const t = gallery[key], cells = buildStyle(styleId, set, key), x = Math.floor(n / perCol) * colW, y = 46 + (n % perCol) * blockH;
    out += `<rect x="${x}" y="${y}" width="${colW}" height="${blockH}" fill="${t.background}"/>` + text(x + pad, y + 24, t.name, { size: 11, weight: 600, fill: t.foreground, opacity: 0.6 });
    cells.forEach((c, i) => { out += image(x + pad + i * (icon + gap), y + 36, icon, c.big); });
    const rowW = (colW - 2 * pad - 2 * 10) / 3;
    cells.slice(0, 6).forEach((c, i) => {
      const rx = x + pad + (i % 3) * (rowW + 10), ry = y + 94 + Math.floor(i / 3) * 42;
      if (i === 0) out += `<rect x="${rx}" y="${ry}" width="${rowW}" height="38" rx="9" fill="${t.listItemSelectionBackground ?? t.secondaryBackground}"/>`;
      out += image(rx + 9, ry + 8, SMALL, c.small) + text(rx + 41, ry + 24, SAMPLE_TITLES[i], { weight: 600, fill: t.foreground });
    });
  });
  const file = join(BUILD, `gallery-${styleId}.svg`), png = join(BUILD, `gallery-${styleId}.png`);
  writeFileSync(file, `<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="${W}" height="${H}" viewBox="0 0 ${W} ${H}">${out}</svg>`);
  qt([[file, png, W * SCALE]]);
  return png;
}

/** The whole set at a glance: no rows, no captions, one block per theme. */
function writeOverview(styleId) {
  const cells = buildStyle(styleId), cols = 12, size = 64, step = 92, pad = 28;
  const W = 2 * pad + cols * step, blockH = 2 * pad + Math.ceil(cells.length / cols) * step - (step - size);
  const block = (theme, y) => {
    const t = themes[theme];
    return `<rect x="0" y="${y}" width="${W}" height="${blockH}" fill="${t.background}"/>` +
      cells.map((c, i) => image(pad + (i % cols) * step + (step - size) / 2, y + pad + Math.floor(i / cols) * step, size, c.big)).join('');
  };
  const svg = `<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="${W}" height="${2 * blockH}" viewBox="0 0 ${W} ${2 * blockH}">${block('dark', 0)}${block('light', blockH)}</svg>`;
  const file = join(BUILD, `overview-${styleId}.svg`), png = join(BUILD, `overview-${styleId}.png`);
  writeFileSync(file, svg);
  qt([[file, png, W * SCALE]]);
  return png;
}

/**
 * The set as it lands on a 1x display: every icon rasterised at 22 and 16
 * real pixels, shown magnified with hard pixels beside the true size. Most
 * Linux desktops run at 1x, so this is the sheet that decides what a drawing
 * can afford.
 */
function writeSmall(styleId, set = icons) {
  const raster = join(BUILD, 'raster', 'small', styleId);
  mkdirSync(raster, { recursive: true });
  const cells = buildStyle(styleId, set).map(c => ({ ...c, at22: join(raster, `${c.id}@22.png`), at16: join(raster, `${c.id}@16.png`) }));
  qt(cells.map(c => [c.svg, c.at22, 22, c.svg, c.at16, 16]));
  const cols = 10, zoom = 4, cellW = 22 * zoom + 16 * zoom + 34, cellH = 22 * zoom + 34, pad = 20;
  const W = 2 * pad + cols * cellW, H = 2 * pad + Math.ceil(cells.length / cols) * cellH;
  const hard = (x, y, size, path) => `<image x="${x}" y="${y}" width="${size}" height="${size}" image-rendering="optimizeSpeed" xlink:href="${esc(path)}"/>`;
  const t = themes.dark;
  let out = `<rect width="${W}" height="${H}" fill="${t.background}"/>`;
  cells.forEach((c, i) => {
    const x = pad + (i % cols) * cellW, y = pad + Math.floor(i / cols) * cellH;
    out += hard(x, y, 22 * zoom, c.at22) + hard(x + 22 * zoom + 8, y + 6 * zoom, 16 * zoom, c.at16);
    out += hard(x, y + 22 * zoom + 4, 22, c.at22) + hard(x + 28, y + 22 * zoom + 7, 16, c.at16);
    out += text(x + 52, y + 22 * zoom + 19, c.id, { size: 9, fill: t.foreground, opacity: 0.55 });
  });
  const file = join(BUILD, `small-${styleId}.svg`), png = join(BUILD, `small-${styleId}.png`);
  writeFileSync(file, `<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="${W}" height="${H}" viewBox="0 0 ${W} ${H}">${out}</svg>`);
  qt([[file, png, Math.max(W, H)]]);
  return png;
}

/** Write the shipping style where the app picks it up, plus its resource list. */
function emit() {
  mkdirSync(SHIPPED_DIR, { recursive: true });
  for (const f of readdirSync(SHIPPED_DIR)) if (f.endsWith('.svg')) rmSync(join(SHIPPED_DIR, f));
  const ids = icons.map(i => i.id).sort();
  for (const icon of icons) writeFileSync(join(SHIPPED_DIR, `${icon.id}.svg`), compose(icon, SHIPPED_STYLE, kit, themes.dark));
  writeFileSync(join(SHIPPED_DIR, 'command-icons.qrc'), `<!DOCTYPE RCC>\n<RCC version="1.0">\n\t<qresource prefix="/command-icons">\n${ids.map(id => `\t\t<file>${id}.svg</file>`).join('\n')}\n\t</qresource>\n</RCC>\n`);
  console.log(`${ids.length} icons -> ${SHIPPED_DIR}`);
  checkReferences(new Set(ids));
}

/** Every CommandIcon::url("name") in the app must name a drawing, and every drawing should be used. */
function checkReferences(ids) {
  const used = new Set(), sources = join(ROOT, '..', '..', 'src', 'server', 'src');
  for (const entry of readdirSync(sources, { recursive: true, withFileTypes: true })) {
    if (!entry.isFile() || !/\.(hpp|cpp|mm)$/.test(entry.name)) continue;
    for (const [, args] of readFileSync(join(entry.parentPath, entry.name), 'utf8').matchAll(/CommandIcon::url\(([^;]*?)\);/g)) {
      for (const [, name] of args.matchAll(/"([a-z0-9-]+)"/g)) used.add(name);
    }
  }
  const missing = [...used].filter(n => !ids.has(n)), unused = [...ids].filter(n => !used.has(n));
  if (unused.length) console.log(`not referenced by the app: ${unused.join(', ')}`);
  if (missing.length) {
    console.error(`referenced by the app but not drawn: ${missing.join(', ')}`);
    process.exitCode = 1;
  }
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const arg = name => { const i = process.argv.indexOf(`--${name}`); return i < 0 ? null : process.argv[i + 1]; };
  if (process.argv.includes('--emit')) {
    emit();
    process.exit(0);
  }
  if (process.argv.includes('--gallery')) {
    mkdirSync(BUILD, { recursive: true });
    for (const id of arg('style') ? [arg('style')] : Object.keys(styles)) console.log(writeGallery(id));
    process.exit(0);
  }
  if (process.argv.includes('--small')) {
    mkdirSync(BUILD, { recursive: true });
    const groups = arg('group')?.split(',');
    console.log(writeSmall(arg('style') ?? SHIPPED_STYLE, icons.filter(i => !groups || groups.includes(i.group))));
    process.exit(0);
  }
  if (process.argv.includes('--overview')) {
    mkdirSync(BUILD, { recursive: true });
    console.log(writeOverview(arg('style') ?? SHIPPED_STYLE));
    process.exit(0);
  }
  const only = arg('only')?.split(','), groups = arg('group')?.split(',');
  const set = icons.filter(i => (!only || only.includes(i.id)) && (!groups || groups.includes(i.group)));
  const tag = groups ? `-${groups.join('-')}` : '';
  mkdirSync(BUILD, { recursive: true });
  for (const id of arg('style') ? [arg('style')] : Object.keys(styles)) {
    console.log(writeSheet(id + tag, styles[id].label, styles[id].blurb, buildStyle(id, set)));
  }
  if (!arg('style')) {
    const cells = referenceCells(set);
    if (cells.length) console.log(writeSheet('reference' + tag, 'Reference (comparison only)', 'The same concepts from the reference set. Never ship, trace, or commit these.', cells));
  }
}
