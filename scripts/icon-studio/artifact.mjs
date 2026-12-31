#!/usr/bin/env node
// Writes the review page: every style on both built-in themes, beside the
// reference set, inside a mock of the launcher.
//   node artifact.mjs [--out <dir>] [--shots <dir>]
// --out defaults to build/review. --shots adds captures of the running app
// (PNG files, shown in name order) above everything else.
import { mkdirSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { ROOT, SHIPPED_STYLE, buildStyle, referenceCells } from './build.mjs';
import { icons } from './src/icons.mjs';
import { styles } from './src/styles.mjs';
import { themes } from './src/tokens.mjs';

const outArg = process.argv.indexOf('--out');
const OUT = outArg < 0 ? join(ROOT, 'build', 'review') : process.argv[outArg + 1];
const FONT = join(ROOT, '..', '..', 'src', 'server', 'assets', 'fonts', 'Outfit-Variable.ttf');
const uri = path => `data:image/${path.endsWith('.svg') ? 'svg+xml' : 'png'};base64,${readFileSync(path).toString('base64')}`;

// sets[id] = { label, blurb, icons: { iconId: { big, small } } }
const sets = {};
for (const [id, style] of Object.entries(styles)) {
  sets[id] = { label: style.label, blurb: style.blurb, icons: Object.fromEntries(buildStyle(id).map(c => [c.id, { big: uri(c.big), small: uri(c.small) }])) };
}
const reference = referenceCells();
if (reference.length) {
  sets.reference = { label: 'Reference', blurb: 'Someone else\'s artwork, here to compare against and never to ship.', icons: Object.fromEntries(reference.map(c => [c.id, { big: uri(c.big), small: uri(c.small) }])) };
}

const vars = t => `--bg:${t.background};--bg2:${t.secondaryBackground};--fg:${t.foreground};--sel:${t.listItemSelectionBackground};--border:${t.backgroundBorder};--accent:${t.accent}`;
const data = { sets, icons: icons.map(({ id, title, subtitle }) => ({ id, title, subtitle })), order: Object.keys(sets) };
const count = icons.length;
const shotsArg = process.argv.indexOf('--shots');
const shotsDir = shotsArg < 0 ? null : process.argv[shotsArg + 1];
const shots = shotsDir ? readdirSync(shotsDir).filter(f => f.endsWith('.png')).sort().map(f => `<figure><img src="${uri(join(shotsDir, f))}" alt=""><figcaption>${f.replace(/\.png$/, '')}</figcaption></figure>`).join('') : '';

const html = `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Inkwell command icons</title>
<style>
@font-face{font-family:Outfit;src:url(data:font/ttf;base64,${readFileSync(FONT).toString('base64')}) format('truetype');font-weight:100 900}
*{box-sizing:border-box}
html{background:#0a0b0e}
body{margin:0;font:15px/1.45 Outfit,system-ui,sans-serif;color:#e7e5e4;background:#0a0b0e}
main{max-width:1180px;margin:0 auto;padding:28px 20px 64px}
h1{font-size:26px;font-weight:600;margin:0 0 6px;letter-spacing:-.01em}
h2{font-size:18px;font-weight:600;margin:44px 0 6px}
p{margin:0 0 14px;color:#a9a7a4;max-width:68ch}
.bar{display:flex;flex-wrap:wrap;gap:10px 18px;align-items:center;margin:20px 0 14px}
.seg{display:inline-flex;border:1px solid #373842;border-radius:10px;padding:3px;background:#15161b}
.seg button{font:inherit;font-size:14px;color:#a9a7a4;background:none;border:0;border-radius:7px;padding:6px 12px;cursor:pointer}
.seg button[aria-pressed=true]{background:#272831;color:#e7e5e4}
.seg button:focus-visible,.cmp button:focus-visible{outline:2px solid #b8944e;outline-offset:1px}
#blurb{margin:0 0 14px;min-height:1.45em}
.stage{display:grid;grid-template-columns:repeat(auto-fit,minmax(340px,1fr));gap:16px}
.win{background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:14px;overflow:hidden}
.win header{display:flex;align-items:center;gap:10px;padding:14px 16px;border-bottom:1px solid color-mix(in srgb,var(--border) 55%,transparent);font-size:17px;color:color-mix(in srgb,var(--fg) 50%,transparent)}
.win header i{margin-left:auto;font-style:normal;font-size:12px}
  .rows{max-height:520px;overflow-y:auto}
.win h3{font-size:12.5px;font-weight:500;margin:10px 16px 4px;color:color-mix(in srgb,var(--fg) 55%,transparent)}
.rows{padding:0 8px 8px}
.row{display:flex;align-items:center;gap:10px;height:40px;padding:0 9px;border-radius:9px}
.row:first-child{background:var(--sel)}
.row img{width:22px;height:22px;flex:none}
.row b{font-weight:500;white-space:nowrap}
.row span{color:color-mix(in srgb,var(--fg) 58%,transparent);white-space:nowrap;overflow:hidden;text-overflow:ellipsis;font-size:14px}
.row em{margin-left:auto;font-style:normal;font-size:13px;color:color-mix(in srgb,var(--fg) 58%,transparent)}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(84px,1fr));gap:16px 6px;padding:18px 12px;border-top:1px solid color-mix(in srgb,var(--border) 55%,transparent)}
.grid figure{margin:0;text-align:center}
.grid img{width:64px;height:64px}
.grid figcaption{font-size:11px;margin-top:4px;color:color-mix(in srgb,var(--fg) 55%,transparent)}
.cmpwrap{overflow-x:auto;border:1px solid #373842;border-radius:14px}
table.cmp{border-collapse:collapse;width:100%;min-width:560px}
.cmp th,.cmp td{padding:10px 12px;text-align:center;border-bottom:1px solid #22232b}
.cmp tr:last-child td{border-bottom:0}
.cmp th{font-size:13px;font-weight:500;color:#a9a7a4;background:#15161b;position:sticky;top:0}
.cmp td:first-child,.cmp th:first-child{text-align:left;color:#e7e5e4;font-size:14px}
.cmp td.light{background:${themes.light.background}}
.cmp td.dark{background:${themes.dark.background}}
.cmp img{width:44px;height:44px;vertical-align:middle}
.cmp img.s{width:22px;height:22px;margin-left:10px}
.note{font-size:13px;color:#8a8884}
.shots{display:grid;grid-template-columns:repeat(auto-fit,minmax(320px,1fr));gap:14px}
.shots figure{margin:0}.shots img{width:100%;border-radius:12px;border:1px solid #373842;display:block}
.shots figcaption{font-size:12px;color:#8a8884;margin-top:5px}
</style></head><body><main>
<h1>Inkwell command icons</h1>
<p>${count} original icons, one for every built-in command, drawn once and rendered in every style, shown here on the two built-in themes. ${styles[SHIPPED_STYLE].label} is the one the app ships. The 22 px icons in the rows are rasterised by QtSvg, the renderer Vicinae uses, so they are what the app draws.</p>
${shots ? `<h2>In the running app</h2><p>The launcher window of this branch's build, captured by Vicinae itself.</p><div class="shots">${shots}</div><h2>All styles</h2>` : ''}
<div class="bar"><div class="seg" id="styles" role="group" aria-label="Icon style"></div></div>
<p id="blurb"></p>
<div class="stage">
  <section class="win" style="${vars(themes.dark)}"><header>Search for anything...<i>${themes.dark.name}</i></header><h3>Commands</h3><div class="rows"></div><div class="grid"></div></section>
  <section class="win" style="${vars(themes.light)}"><header>Search for anything...<i>${themes.light.name}</i></header><h3>Commands</h3><div class="rows"></div><div class="grid"></div></section>
</div>
<h2>Concept by concept</h2>
<p>Each row is one icon across every set, at 44 px and at the 22 px list size, on Inkwell. The reference column is filled only where a comparable icon exists.</p>
<div class="cmpwrap"><table class="cmp" id="cmp"></table></div>
${reference.length ? `<p class="note" style="margin-top:14px">The reference column is someone else\'s artwork, shown only so the two can be judged side by side. None of it is in the repository or in the drawings.</p>` : ''}
</main>
<script>
const D = ${JSON.stringify(data)};
const el = (tag, attrs = {}, kids = []) => { const n = Object.assign(document.createElement(tag), attrs); for (const k of kids) n.append(k); return n; };
function show(id) {
  const set = D.sets[id];
  document.getElementById('blurb').textContent = set.blurb;
  for (const b of document.querySelectorAll('#styles button')) b.setAttribute('aria-pressed', b.dataset.id === id);
  const present = D.icons.filter(i => set.icons[i.id]);
  for (const win of document.querySelectorAll('.win')) {
    win.querySelector('.rows').replaceChildren(...present.map(i => el('div', { className: 'row' }, [el('img', { src: set.icons[i.id].small, alt: '' }), el('b', { textContent: i.title }), el('span', { textContent: i.subtitle }), el('em', { textContent: 'Command' })])));
    win.querySelector('.grid').replaceChildren(...present.map(i => el('figure', {}, [el('img', { src: set.icons[i.id].big, alt: i.title }), el('figcaption', { textContent: i.id })])));
  }
}
document.getElementById('styles').append(...D.order.map(id => el('button', { textContent: D.sets[id].label, onclick: () => show(id) }, [])).map((b, i) => (b.dataset.id = D.order[i], b)));
const cmp = document.getElementById('cmp');
cmp.append(el('tr', {}, [el('th', { textContent: 'Command' }), ...D.order.map(id => el('th', { textContent: D.sets[id].label }))]));
for (const i of D.icons) {
  cmp.append(el('tr', {}, [el('td', { textContent: i.title }), ...D.order.map(id => {
    const ic = D.sets[id].icons[i.id];
    return el('td', { className: 'dark' }, ic ? [el('img', { src: ic.big, alt: '' }), el('img', { src: ic.small, alt: '', className: 's' })] : []);
  })]));
}
show(D.order[0]);
</script></body></html>
`;
mkdirSync(OUT, { recursive: true });
writeFileSync(join(OUT, 'index.html'), html);
console.log(`${join(OUT, 'index.html')}  ${(html.length / 1024).toFixed(0)} KB`);
