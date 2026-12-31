#!/usr/bin/env node
// Writes a review page that shows a sample of every style on ten bundled
// themes, to judge how a style sits on themes it was not drawn for.
//   node gallery-page.mjs [--out <dir>] [--shots <dir>]
// --out defaults to build/gallery. --shots adds captures of the running app
// (PNG files, shown in name order) above everything else.
import { mkdirSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { ROOT, SAMPLE, SAMPLE_TITLES, SHIPPED_STYLE, buildStyle } from './build.mjs';
import { icons } from './src/icons.mjs';
import { styles } from './src/styles.mjs';
import { gallery } from './src/tokens.mjs';

const outArg = process.argv.indexOf('--out');
const OUT = outArg < 0 ? join(ROOT, 'build', 'gallery') : process.argv[outArg + 1];
const FONT = join(ROOT, '..', '..', 'src', 'server', 'assets', 'fonts', 'Outfit-Variable.ttf');
const uri = path => `data:image/${path.endsWith('.svg') ? 'svg+xml' : 'png'};base64,${readFileSync(path).toString('base64')}`;

const shotsArg = process.argv.indexOf('--shots');
const shotsDir = shotsArg < 0 ? null : process.argv[shotsArg + 1];
const shots = shotsDir ? readdirSync(shotsDir).filter(f => f.endsWith('.png')).sort().map(f => `<figure><img src="${uri(join(shotsDir, f))}" alt=""><figcaption>${f.replace(/\.png$/, '')}</figcaption></figure>`).join('') : '';

const set = SAMPLE.map(id => icons.find(i => i.id === id));
const order = ['neutral', 'plain', 'pigment'].filter(id => styles[id]);
// art[style][theme] = [{ big, small }], with unthemed styles stored once under "*".
const art = {};
for (const id of order) {
  art[id] = {};
  for (const key of styles[id].themed ? Object.keys(gallery) : ['*']) {
    art[id][key] = buildStyle(id, set, key === '*' ? undefined : key).map(c => ({ big: uri(c.big), small: uri(c.small) }));
  }
}
const data = {
  order, art, titles: SAMPLE_TITLES,
  styles: Object.fromEntries(order.map(id => [id, { label: styles[id].label, blurb: styles[id].blurb }])),
  themes: Object.entries(gallery).map(([key, t]) => ({ key, name: t.name, bg: t.background, fg: t.foreground, sel: t.listItemSelectionBackground ?? t.secondaryBackground, border: t.backgroundBorder })),
};

const html = `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Command icons across themes</title>
<style>
@font-face{font-family:Outfit;src:url(data:font/ttf;base64,${readFileSync(FONT).toString('base64')}) format('truetype');font-weight:100 900}
*{box-sizing:border-box}
html,body{background:#0a0b0e}
body{margin:0;font:15px/1.45 Outfit,system-ui,sans-serif;color:#e7e5e4}
main{max-width:1240px;margin:0 auto;padding:28px 20px 64px}
h1{font-size:26px;font-weight:600;margin:0 0 6px;letter-spacing:-.01em}
p{margin:0 0 14px;color:#a9a7a4;max-width:70ch}
.seg{display:inline-flex;flex-wrap:wrap;border:1px solid #373842;border-radius:10px;padding:3px;background:#15161b;margin:14px 0 12px}
.seg button{font:inherit;font-size:14px;color:#a9a7a4;background:none;border:0;border-radius:7px;padding:6px 12px;cursor:pointer}
.seg button[aria-pressed=true]{background:#272831;color:#e7e5e4}
.seg button:focus-visible{outline:2px solid #b8944e;outline-offset:1px}
#blurb{min-height:1.45em}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(340px,1fr));gap:14px}
.theme{background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:14px;padding:14px 14px 10px}
.theme h2{font-size:12.5px;font-weight:500;margin:0 0 10px;opacity:.65}
.strip{display:flex;flex-wrap:wrap;gap:10px;margin-bottom:12px}
.strip img{width:40px;height:40px}
.rows{display:grid;grid-template-columns:repeat(auto-fit,minmax(190px,1fr));gap:2px 8px}
.row{display:flex;align-items:center;gap:10px;height:38px;padding:0 9px;border-radius:9px;font-weight:500;white-space:nowrap}
.row:first-child{background:var(--sel)}
.row img{width:22px;height:22px;flex:none}
main>h2{font-size:18px;font-weight:600;margin:34px 0 6px}
.shots{display:grid;grid-template-columns:repeat(auto-fit,minmax(320px,1fr));gap:14px}
.shots figure{margin:0}.shots img{width:100%;border-radius:12px;border:1px solid #373842;display:block}
.shots figcaption{font-size:12px;color:#8a8884;margin-top:5px}
</style></head><body><main>
<h1>Command icons across themes</h1>
<p>The same fourteen icons on ten of the bundled themes, in every style. ${styles[SHIPPED_STYLE].label} is the one the app ships.</p>
${shots ? `<h2>In the running app</h2><p>The launcher of this branch's build under different themes, captured by Vicinae itself.</p><div class="shots">${shots}</div><h2>Every style, every theme</h2>` : ''}
<div class="seg" id="styles" role="group" aria-label="Icon style"></div>
<p id="blurb"></p>
<div class="grid" id="grid"></div>
</main>
<script>
const D = ${JSON.stringify(data)};
const el = (tag, attrs = {}, kids = []) => { const n = Object.assign(document.createElement(tag), attrs); n.append(...kids); return n; };
function show(id) {
  document.getElementById('blurb').textContent = D.styles[id].blurb;
  for (const b of document.querySelectorAll('#styles button')) b.setAttribute('aria-pressed', b.dataset.id === id);
  document.getElementById('grid').replaceChildren(...D.themes.map(t => {
    const cells = D.art[id][t.key] ?? D.art[id]['*'];
    const box = el('section', { className: 'theme' }, [
      el('h2', { textContent: t.name }),
      el('div', { className: 'strip' }, cells.map(c => el('img', { src: c.big, alt: '' }))),
      el('div', { className: 'rows' }, D.titles.map((title, i) => el('div', { className: 'row' }, [el('img', { src: cells[i].small, alt: '' }), title]))),
    ]);
    box.style.cssText = '--bg:' + t.bg + ';--fg:' + t.fg + ';--sel:' + t.sel + ';--border:' + t.border;
    return box;
  }));
}
document.getElementById('styles').append(...D.order.map(id => { const b = el('button', { textContent: D.styles[id].label, onclick: () => show(id) }); b.dataset.id = id; return b; }));
show(D.order[0]);
</script></body></html>
`;
mkdirSync(OUT, { recursive: true });
writeFileSync(join(OUT, 'index.html'), html);
console.log(`${join(OUT, 'index.html')}  ${(html.length / 1024).toFixed(0)} KB`);
