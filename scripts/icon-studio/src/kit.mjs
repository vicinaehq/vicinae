// Drawing kit. Icons live on a 108-unit canvas; the tile spans 2..106.
// Shapes carry the placeholder paint "§"; a role wrapper (styles.mjs) swaps in
// the real paint, which is what lets one drawing be rendered in any style.
export const SIZE = 108;
export const PAINT = '§';

const n = v => +v.toFixed(3);

/** Rounded rectangle as path data (so it can be combined with holes). */
export function rr(x, y, w, h, r) {
  r = Math.min(r, w / 2, h / 2);
  return `M${n(x + r)} ${n(y)}h${n(w - 2 * r)}a${r} ${r} 0 0 1 ${r} ${r}v${n(h - 2 * r)}a${r} ${r} 0 0 1 ${-r} ${r}h${n(-(w - 2 * r))}a${r} ${r} 0 0 1 ${-r} ${-r}v${n(-(h - 2 * r))}a${r} ${r} 0 0 1 ${r} ${-r}z`;
}

/** Circle as path data. */
export const circ = (cx, cy, r) => `M${n(cx - r)} ${n(cy)}a${r} ${r} 0 1 0 ${2 * r} 0a${r} ${r} 0 1 0 ${-2 * r} 0z`;

/** Closed polygon as path data. */
export const poly = pts => 'M' + pts.map(p => `${n(p[0])} ${n(p[1])}`).join('L') + 'z';

/** Filled path. Pass several subpaths to punch holes (even-odd). `soft` rounds hard corners. */
export const fill = (d, { soft = 0, opacity } = {}) =>
  `<path d="${d}" fill="${PAINT}" fill-rule="evenodd"${soft ? ` stroke="${PAINT}" stroke-width="${soft}" stroke-linejoin="round"` : ''}${opacity ? ` opacity="${opacity}"` : ''}/>`;

/** Stroked open path with round caps. */
export const stroke = (d, width, { opacity } = {}) =>
  `<path d="${d}" fill="none" stroke="${PAINT}" stroke-width="${width}" stroke-linecap="round" stroke-linejoin="round"${opacity ? ` opacity="${opacity}"` : ''}/>`;

export const polar = (cx, cy, r, deg) => {
  const a = (deg * Math.PI) / 180;
  return [n(cx + r * Math.cos(a)), n(cy + r * Math.sin(a))];
};

/** Circular arc from angle a0 to a1 (degrees, clockwise, 0 = east) as path data. */
export function arc(cx, cy, r, a0, a1) {
  const [x0, y0] = polar(cx, cy, r, a0);
  const [x1, y1] = polar(cx, cy, r, a1);
  return `M${x0} ${y0}A${r} ${r} 0 ${a1 - a0 > 180 ? 1 : 0} 1 ${x1} ${y1}`;
}

/**
 * Continuous-corner rounded square (the "squircle" every modern launcher tile
 * uses), built from the widely published three-Bezier-per-corner approximation.
 */
export function squircle(x, y, side, r) {
  const X = x + side, Y = y + side;
  const a = 1.528665, b = 1.08849296, c = 0.86840694, d = 0.63149379, e = 0.07491139, f = 0.37282383, g = 0.16905956;
  const tr = (u, v) => `${n(X - u * r)} ${n(y + v * r)}`;
  const br = (u, v) => `${n(X - u * r)} ${n(Y - v * r)}`;
  const bl = (u, v) => `${n(x + u * r)} ${n(Y - v * r)}`;
  const tl = (u, v) => `${n(x + u * r)} ${n(y + v * r)}`;
  // Each corner runs clockwise; `flip` is for corners entered from a vertical edge.
  const corner = (p, flip) => {
    const q = (u, v) => (flip ? p(v, u) : p(u, v));
    return `C${q(b, 0)} ${q(c, 0)} ${q(d, e)}C${q(f, g)} ${q(g, f)} ${q(e, d)}C${q(0, c)} ${q(0, b)} ${q(0, a)}`;
  };
  return `M${tl(a, 0)}L${tr(a, 0)}${corner(tr, false)}L${br(0, a)}${corner(br, true)}L${bl(a, 0)}${corner(bl, false)}L${tl(0, a)}${corner(tl, true)}z`;
}

/** Rotate shapes about the canvas centre. */
export const rot = (deg, ...shapes) => `<g transform="rotate(${deg} 54 54)">${shapes.flat().join('')}</g>`;

/** Translate shapes. */
export const move = (dx, dy, ...shapes) => `<g transform="translate(${dx} ${dy})">${shapes.flat().join('')}</g>`;

/** Four-point sparkle as path data. `pinch` is how far the waist is drawn in. */
export function star4(cx, cy, R, pinch = 0.24) {
  const q = R * pinch;
  return `M${n(cx)} ${n(cy - R)}Q${n(cx + q)} ${n(cy - q)} ${n(cx + R)} ${n(cy)}Q${n(cx + q)} ${n(cy + q)} ${n(cx)} ${n(cy + R)}Q${n(cx - q)} ${n(cy + q)} ${n(cx - R)} ${n(cy)}Q${n(cx - q)} ${n(cy - q)} ${n(cx)} ${n(cy - R)}z`;
}

/**
 * Arc with an arrowhead. The arc runs clockwise from a0 to a1; `head` says
 * which end carries the arrow ('end' points clockwise, 'start' anticlockwise).
 */
export function arrowArc(cx, cy, r, a0, a1, width, head = 'end') {
  const at = head === 'end' ? a1 : a0, rad = (at * Math.PI) / 180, dir = head === 'end' ? 1 : -1;
  const [bx, by] = polar(cx, cy, r, at);
  const t = [-Math.sin(rad) * dir, Math.cos(rad) * dir], nrm = [Math.cos(rad), Math.sin(rad)];
  const L = width * 1.35, H = width * 1.2;
  const tip = [bx + t[0] * L, by + t[1] * L];
  return [
    stroke(arc(cx, cy, r, a0, a1), width),
    fill(poly([tip, [bx + nrm[0] * H, by + nrm[1] * H], [bx - nrm[0] * H, by - nrm[1] * H]]), { soft: 3 }),
  ];
}
