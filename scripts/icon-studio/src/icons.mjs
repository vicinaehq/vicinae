// Every drawing is original geometry on the 108 grid, built from the kit.
//
// Rules of thumb (they are what keeps the set reading as one family):
//   - live area 20..88, optical centre 54,54
//   - no feature thinner than 5 units: at 22 px one unit is 0.2 px
//   - at most one accent per icon, and it marks the thing the command acts on
//   - the accent needs the tile or ink behind it; on bare paper it washes out

// ---- motifs ---------------------------------------------------------------

function crescent(cx, cy, R, ox, oy, r) {
  // Outer disc (cx,cy,R) minus cutter disc (ox,oy,r).
  const d = Math.hypot(ox - cx, oy - cy);
  const a = (R * R - r * r + d * d) / (2 * d);
  const h = Math.sqrt(R * R - a * a);
  const mx = cx + (a * (ox - cx)) / d, my = cy + (a * (oy - cy)) / d;
  const p1 = [mx + (h * (oy - cy)) / d, my - (h * (ox - cx)) / d];
  const p2 = [mx - (h * (oy - cy)) / d, my + (h * (ox - cx)) / d];
  return `M${p1[0].toFixed(2)} ${p1[1].toFixed(2)}A${R} ${R} 0 1 0 ${p2[0].toFixed(2)} ${p2[1].toFixed(2)}A${r} ${r} 0 0 1 ${p1[0].toFixed(2)} ${p1[1].toFixed(2)}z`;
}

function gearPath(k, cx, cy, outer, root, teeth = 8) {
  const pts = [], step = 360 / teeth;
  for (let i = 0; i < teeth; i++) {
    const t = i * step - 90;
    pts.push(k.polar(cx, cy, root, t - step * 0.3), k.polar(cx, cy, outer, t - step * 0.17), k.polar(cx, cy, outer, t + step * 0.17), k.polar(cx, cy, root, t + step * 0.3));
  }
  return k.poly(pts);
}

// Bottom-right coin badge: brass disc, ink mark. One per icon, always last.
const BADGES = {
  plus: k => k.stroke('M81 72V90M72 81H90', 6),
  x: k => k.stroke('M74.5 74.5L87.5 87.5M87.5 74.5L74.5 87.5', 6),
  search: k => [k.stroke(k.arc(79, 79, 6, 0, 359.9) + 'z', 4.8), k.stroke('M84 84L89.5 89.5', 5.2)],
  down: k => k.stroke('M81 72V89M73.5 82.5L81 90L88.5 82.5', 5.6),
  out: k => k.stroke('M75 87L87 75M77.5 74.5H87.5V84.5', 5.6),
  check: k => k.stroke('M73 81.5L78.5 87L89 75.5', 6),
  rotate: k => k.arrowArc(81, 81, 7.5, -20, 250, 4.6, 'start'),
};
const badge = (k, name) => [k.coin(k.fill(k.circ(81, 81, 17))), k.mark(BADGES[name](k))];
const withBadge = (draw, name) => k => [...draw(k), ...badge(k, name)];

const gear = k => [k.paper(k.fill(gearPath(k, 54, 54, 32, 23.5) + k.circ(54, 54, 15), { soft: 5 })), k.accent(k.fill(k.circ(54, 54, 6.5)))];

const clipboard = k => [
  k.paper(k.fill(k.rr(26, 24, 56, 66, 12))),
  k.ink(
    k.fill(k.circ(40, 50, 3.6)), k.stroke('M50 50H68', 6),
    k.fill(k.circ(40, 63, 3.6)), k.stroke('M50 63H68', 6),
    k.fill(k.circ(40, 76, 3.6)), k.stroke('M50 76H60', 6),
  ),
  k.accent(k.fill(k.rr(38, 16, 32, 17, 7))),
];

const snippetCard = k => [
  k.paper(k.fill(k.rr(19, 27, 70, 54, 12))),
  k.ink(k.stroke('M32 45H76', 6, { opacity: 0.45 }), k.stroke('M32 62H46', 6)),
  k.accent(k.stroke('M56 54V70', 5.5)),
];

const bolt = k => [k.accent(k.fill(k.poly([[60, 19], [30, 60], [49, 60], [46, 89], [78, 47], [58, 47]]), { soft: 7 }))];

const viewfinder = k => [
  k.paper(
    k.stroke('M24 41V34a10 10 0 0 1 10-10h7', 8.5), k.stroke('M67 24h7a10 10 0 0 1 10 10v7', 8.5),
    k.stroke('M84 67v7a10 10 0 0 1-10 10h-7', 8.5), k.stroke('M41 84h-7a10 10 0 0 1-10-10v-7', 8.5),
  ),
  k.accent(k.fill(k.circ(54, 54, 11.5))),
];

const globe = k => [
  k.paper(k.fill(k.circ(54, 54, 32))),
  k.ink(k.stroke('M54 22a14 32 0 0 0 0 64a14 32 0 0 0 0-64z', 5, { opacity: 0.7 }), k.stroke('M23 54H85', 5, { opacity: 0.7 })),
];

const clock = k => [
  k.paper(k.fill(k.circ(54, 54, 32))),
  k.ink(k.stroke('M54 35V54L67 62', 6.5)),
  k.accent(k.fill(k.circ(54, 54, 5))),
];

const terminal = k => [
  k.paper(k.fill(k.rr(16, 24, 76, 60, 13))),
  k.ink(k.stroke('M30 43L42 54L30 65', 7)),
  k.accent(k.stroke('M50 66H68', 7)),
];

const speaker = k => k.paper(k.fill('M22 43h11l17-15a3 3 0 0 1 5 2.3v47.4a3 3 0 0 1-5 2.3L33 65H22a5 5 0 0 1-5-5V48a5 5 0 0 1 5-5z', { soft: 3 }));
const wave = (k, r) => k.stroke(k.arc(50, 54, r, -42, 42), 7);

const trash = k => [
  k.accent(k.stroke('M43 30V26a5 5 0 0 1 5-5h12a5 5 0 0 1 5 5v4', 6)),
  k.paper(k.fill('M31 38H77L73.5 82a7 7 0 0 1-7 6.5H41.5a7 7 0 0 1-7-6.5z', { soft: 3 }), k.stroke('M24 31H84', 8.5)),
  k.ink(k.stroke('M46 51V75M62 51V75', 5.5, { opacity: 0.45 })),
];

const hammer = k => [
  k.rot(40, k.accent(k.fill(k.rr(48.5, 40, 11, 52, 5.5))), k.paper(k.fill(k.rr(28, 20, 52, 24, 8)))),
];

const mic = k => [
  k.accent(k.stroke('M30 50a24 24 0 0 0 48 0M54 74V88M42 88H66', 7)),
  k.paper(k.fill(k.rr(41, 16, 26, 46, 13))),
  k.ink(k.stroke('M48 31H60M48 42H60', 4.5, { opacity: 0.4 })),
];

const book = k => [
  k.paper(k.fill(k.rr(24, 18, 60, 72, 10))),
  k.ink(k.stroke('M37 20V88', 5, { opacity: 0.3 }), k.stroke('M48 62H72M48 74H64', 5.5, { opacity: 0.5 })),
  k.accent(k.fill('M56 16h16v30l-8-7l-8 7z', { soft: 2 })),
];

const styleSheet = k => [
  k.paper(k.fill(k.rr(20, 20, 54, 68, 11))),
  k.ink(k.stroke('M32 37H62M32 51H56M32 65H44', 5.5, { opacity: 0.5 })),
  k.accent(k.stroke('M58 82L84 48', 10)),
];

const sparkles = k => [k.paper(k.fill(k.star4(48, 58, 31))), k.accent(k.fill(k.star4(79, 29, 13)))];

const chat = k => [
  k.paper(k.fill(k.rr(17, 24, 66, 48, 15) + k.poly([[32, 68], [32, 87], [52, 68]]), { soft: 3 })),
  k.ink(k.fill(k.star4(50, 48, 15))),
  k.accent(k.fill(k.star4(83, 25, 11))),
];

const aiCommand = k => [
  k.paper(k.fill(k.rr(17, 28, 70, 56, 13))),
  k.ink(k.stroke('M30 46L41 56L30 66', 6.5), k.stroke('M49 67H63', 6.5, { opacity: 0.5 })),
  k.accent(k.fill(k.star4(80, 30, 14))),
];

const feather = k => [
  k.accent(k.stroke('M38 70L22 90', 7)),
  k.paper(k.fill('M84 16C56 15 31 34 28 66c0 4 2 9 6 12c4-3 10-4 16-6c18-8 32-28 34-56z', { soft: 3 })),
  k.ink(k.stroke('M72 29L38 70', 4.5, { opacity: 0.4 })),
];

const cycle = (head, k) => [k.paper(k.arrowArc(54, 54, 25, -40, 250, 9.5, head)), k.accent(k.fill(k.circ(54, 54, 7.5)))];

const configDoc = k => [
  k.paper(k.fill(k.rr(24, 18, 60, 72, 11))),
  k.ink(
    k.stroke('M36 38H72M36 54H72M36 70H72', 4.5, { opacity: 0.35 }),
    k.fill(k.circ(47, 38, 6)), k.fill(k.circ(63, 54, 6)), k.fill(k.circ(44, 70, 6)),
  ),
];

const appWindow = k => [
  k.paper(k.fill(k.rr(16, 24, 76, 60, 13))),
  k.ink(k.fill(k.circ(43, 38, 4.3), { opacity: 0.4 }), k.fill(k.circ(55, 38, 4.3), { opacity: 0.4 })),
  k.accent(k.fill(k.circ(31, 38, 4.6))),
];

const powerSymbol = k => [k.paper(k.stroke(k.arc(54, 58, 25, -52, 232), 9.5)), k.accent(k.stroke('M54 21V52', 9.5))];

// ---- the set --------------------------------------------------------------

export const icons = [
  // AI
  { id: 'ai', group: 'ai', category: 'iris', draw: sparkles },
  { id: 'ai-chat', group: 'ai', category: 'iris', draw: chat },
  { id: 'ai-chat-resume', group: 'ai', category: 'iris', draw: withBadge(chat, 'rotate') },
  { id: 'ai-chat-history', group: 'ai', category: 'iris', draw: withBadge(chat, 'search') },
  { id: 'ai-commands', group: 'ai', category: 'iris', draw: aiCommand },
  { id: 'ai-command-create', group: 'ai', category: 'iris', draw: withBadge(aiCommand, 'plus') },

  // Browser
  { id: 'browser', group: 'browser', category: 'azure', draw: globe },
  {
    id: 'browser-tabs', group: 'browser', category: 'azure',
    draw: k => [
      k.paper(k.fill(k.rr(16, 24, 76, 60, 13))),
      k.ink(k.fill(k.rr(56, 33, 24, 11, 5.5), { opacity: 0.3 }), k.stroke('M28 60H80M28 72H62', 5.5, { opacity: 0.4 })),
      k.accent(k.fill(k.rr(26, 32, 26, 13, 6.5))),
    ],
  },
  {
    id: 'browser-bookmarks', group: 'browser', category: 'azure',
    draw: k => [
      k.paper(k.fill('M33 20h42a6 6 0 0 1 6 6v61L54 70L27 87V26a6 6 0 0 1 6-6z', { soft: 4 })),
      k.accent(k.fill(k.star4(54, 43, 13, 0.34))),
    ],
  },
  { id: 'browser-history', group: 'browser', category: 'azure', draw: clock },
  { id: 'browser-history-clear', group: 'browser', category: 'azure', draw: withBadge(clock, 'x') },
  {
    id: 'browser-tab-shortcut', group: 'browser', category: 'azure',
    draw: withBadge(k => [k.rot(-45, k.paper(k.stroke(k.rr(14, 41, 46, 26, 13), 8.5)), k.accent(k.stroke(k.rr(48, 41, 46, 26, 13), 8.5)))], 'plus'),
  },

  // Calculator
  {
    id: 'calculator', group: 'calculator', category: 'moss',
    draw: k => [
      k.paper(k.fill(k.rr(26, 18, 56, 72, 13))),
      k.ink(
        k.fill(k.rr(35, 27, 38, 18, 6)),
        k.fill(k.circ(41, 58, 5)), k.fill(k.circ(54, 58, 5)), k.fill(k.circ(67, 58, 5)),
        k.fill(k.circ(41, 74, 5)), k.fill(k.circ(54, 74, 5)),
      ),
      k.accent(k.fill(k.circ(67, 74, 5.6))),
    ],
  },
  {
    id: 'calculator-rates', group: 'calculator', category: 'moss',
    draw: k => [
      k.paper(k.fill(k.circ(42, 43, 23))),
      k.ink(k.stroke(k.arc(42, 43, 12.5, 0, 359.9) + 'z', 4.5, { opacity: 0.4 })),
      k.accent(k.fill(k.circ(65, 65, 23))),
      k.ink(k.stroke(k.arc(65, 65, 12.5, 0, 359.9) + 'z', 4.5, { opacity: 0.55 })),
    ],
  },

  // Clipboard
  { id: 'clipboard', group: 'clipboard', category: 'clay', draw: clipboard },
  { id: 'clipboard-clear', group: 'clipboard', category: 'clay', draw: withBadge(clipboard, 'x') },

  // Developer
  { id: 'developer', group: 'developer', category: 'slate', draw: hammer },
  { id: 'developer-create-extension', group: 'developer', category: 'slate', draw: withBadge(hammer, 'plus') },

  // Dictation
  { id: 'dictation', group: 'dictation', category: 'sage', draw: mic },
  { id: 'dictation-history', group: 'dictation', category: 'sage', draw: withBadge(mic, 'search') },
  { id: 'dictation-vocabulary', group: 'dictation', category: 'sage', draw: book },
  { id: 'dictation-vocabulary-add', group: 'dictation', category: 'sage', draw: withBadge(book, 'plus') },
  { id: 'dictation-style', group: 'dictation', category: 'sage', draw: styleSheet },
  { id: 'dictation-style-create', group: 'dictation', category: 'sage', draw: withBadge(styleSheet, 'plus') },

  // Files
  {
    id: 'files', group: 'files', category: 'sage',
    draw: k => [
      k.paper(k.fill(k.rr(24, 18, 46, 62, 10))),
      k.ink(k.stroke('M35 34H59', 6, { opacity: 0.5 }), k.stroke('M35 47H49', 6, { opacity: 0.5 })),
      k.ink(k.fill(k.circ(63, 65, 12), { opacity: 0.8 })),
      k.accent(k.stroke(k.arc(63, 65, 13.5, 0, 359.9) + 'z', 6.5), k.stroke('M74.5 76.5L86 88', 9)),
    ],
  },
  {
    id: 'files-rebuild-index', group: 'files', category: 'sage',
    draw: withBadge(k => [
      k.paper(k.fill(k.rr(20, 20, 68, 68, 12))),
      k.ink(k.stroke('M22 54H86', 5, { opacity: 0.4 }), k.stroke('M45 37H63M45 71H63', 6.5)),
    ], 'rotate'),
  },

  // Fonts
  {
    id: 'fonts', group: 'fonts', category: 'amber',
    draw: k => [k.paper(k.stroke('M28 86L54 22L80 86', 11.5)), k.accent(k.stroke('M40 66H68', 10))],
  },

  // Internal
  {
    id: 'internal', group: 'internal', category: 'slate',
    draw: k => [
      k.paper(
        k.stroke('M42 22c-9 0-12 4-12 11v9c0 7-4 12-9 12c5 0 9 5 9 12v9c0 7 3 11 12 11', 8),
        k.stroke('M66 22c9 0 12 4 12 11v9c0 7 4 12 9 12c-5 0-9 5-9 12v9c0 7-3 11-12 11', 8),
      ),
      k.accent(k.fill(k.circ(54, 54, 7))),
    ],
  },
  {
    id: 'internal-markdown', group: 'internal', category: 'slate',
    draw: k => [
      k.paper(k.fill(k.rr(14, 28, 80, 52, 13))),
      k.ink(k.stroke('M27 67V42L38 55L49 42V67', 6.5), k.stroke('M70 42V65M60 56L70 66L80 56', 6.5)),
    ],
  },

  // Media
  {
    id: 'media-play-pause', group: 'media', category: 'slate',
    draw: k => [k.paper(k.fill(k.poly([[24, 30], [24, 78], [56, 54]]), { soft: 7 })), k.accent(k.fill(k.rr(63, 27, 10, 54, 5) + k.rr(79, 27, 10, 54, 5)))],
  },
  {
    id: 'media-next', group: 'media', category: 'slate',
    draw: k => [k.paper(k.fill(k.poly([[22, 32], [22, 76], [48, 54]]) + k.poly([[49, 32], [49, 76], [75, 54]]), { soft: 6 })), k.accent(k.fill(k.rr(80, 28, 9.5, 52, 4.75)))],
  },
  {
    id: 'media-previous', group: 'media', category: 'slate',
    draw: k => [k.paper(k.fill(k.poly([[86, 32], [86, 76], [60, 54]]) + k.poly([[59, 32], [59, 76], [33, 54]]), { soft: 6 })), k.accent(k.fill(k.rr(18.5, 28, 9.5, 52, 4.75)))],
  },
  {
    id: 'media', group: 'media', category: 'slate',
    draw: k => [k.paper(k.stroke('M44 72V31L80 22V63', 8.5)), k.accent(k.fill(k.circ(33, 73, 12) + k.circ(69, 64, 12)))],
  },
  { id: 'media-volume-up', group: 'media', category: 'slate', draw: k => [speaker(k), k.accent(k.stroke('M66 54H88M77 43V65', 7.5))] },
  { id: 'media-volume-down', group: 'media', category: 'slate', draw: k => [speaker(k), k.accent(k.stroke('M66 54H88', 7.5))] },
  { id: 'media-volume-low', group: 'media', category: 'slate', draw: k => [speaker(k), k.accent(wave(k, 16))] },
  { id: 'media-volume-high', group: 'media', category: 'slate', draw: k => [speaker(k), k.accent(wave(k, 16), wave(k, 30))] },
  { id: 'media-mute', group: 'media', category: 'slate', draw: k => [speaker(k), k.accent(k.stroke('M67 44L87 64M87 44L67 64', 7.5))] },

  // Notes
  { id: 'notes', group: 'notes', category: 'amber', draw: feather },
  { id: 'notes-create', group: 'notes', category: 'amber', draw: withBadge(feather, 'plus') },
  { id: 'notes-search', group: 'notes', category: 'amber', draw: withBadge(feather, 'search') },

  // Power
  {
    id: 'power-lock', group: 'power', category: 'slate',
    draw: k => [
      k.paper(k.stroke('M39 50V37a15 15 0 0 1 30 0V50', 8.5)),
      k.paper(k.fill(k.rr(26, 45, 56, 44, 13))),
      k.accent(k.fill(k.circ(54, 67, 10))),
      k.ink(k.fill(k.circ(54, 64.5, 3.6)), k.stroke('M54 66V72', 3.6)),
    ],
  },
  { id: 'power-off', group: 'power', category: 'clay', draw: powerSymbol },
  { id: 'power-reboot', group: 'power', category: 'clay', draw: k => cycle('start', k) },
  { id: 'power-soft-reboot', group: 'power', category: 'slate', draw: k => cycle('start', k) },
  {
    id: 'power-logout', group: 'power', category: 'clay',
    draw: k => [k.paper(k.stroke('M50 24H34a9 9 0 0 0-9 9v42a9 9 0 0 0 9 9h16', 8.5)), k.accent(k.stroke('M46 54H84M71 40L85 54L71 68', 8.5))],
  },
  {
    id: 'power-sleep', group: 'power', category: 'iris',
    draw: k => [k.paper(k.fill(crescent(50, 57, 30, 66, 43, 25))), k.accent(k.fill(k.circ(70, 37, 6.5)), k.fill(k.circ(84, 55, 3.6)))],
  },
  {
    id: 'power-suspend', group: 'power', category: 'iris',
    draw: k => [k.paper(k.stroke(k.arc(54, 54, 28, 0, 359.9) + 'z', 8.5)), k.accent(k.fill(k.rr(42, 40, 9, 28, 4.5) + k.rr(57, 40, 9, 28, 4.5)))],
  },
  {
    id: 'power-hibernate', group: 'power', category: 'iris',
    draw: k => [
      k.paper(k.fill(k.rr(18, 28, 72, 52, 13))),
      k.ink(k.stroke('M20 56H88', 4.5, { opacity: 0.35 }), k.stroke('M31 68H51', 6)),
      k.accent(k.fill(k.circ(75, 68, 5.5))),
    ],
  },

  // Screenshots
  { id: 'screenshots', group: 'screenshots', category: 'azure', draw: viewfinder },
  { id: 'screenshots-paste-last', group: 'screenshots', category: 'azure', draw: withBadge(viewfinder, 'down') },

  // Shortcuts
  { id: 'shortcuts', group: 'shortcuts', category: 'iris', draw: bolt },
  { id: 'shortcuts-create', group: 'shortcuts', category: 'iris', draw: withBadge(bolt, 'plus') },

  // Snippets
  { id: 'snippets', group: 'snippets', category: 'amber', draw: snippetCard },
  { id: 'snippets-create', group: 'snippets', category: 'amber', draw: withBadge(snippetCard, 'plus') },

  // System
  { id: 'system', group: 'system', category: 'slate', draw: gear },
  { id: 'system-run', group: 'system', category: 'slate', draw: terminal },
  {
    id: 'system-apps', group: 'system', category: 'slate',
    draw: k => [
      k.paper(...[30, 54, 78].flatMap(y => [30, 54, 78].filter(x => !(x === 54 && y === 54)).map(x => k.fill(k.circ(x, y, 8.5))))),
      k.accent(k.fill(k.circ(54, 54, 8.5))),
    ],
  },
  { id: 'system-trash-empty', group: 'system', category: 'slate', draw: withBadge(trash, 'x') },
  { id: 'system-trash-open', group: 'system', category: 'slate', draw: withBadge(trash, 'out') },
  { id: 'system-default-terminal', group: 'system', category: 'slate', draw: withBadge(terminal, 'check') },
  { id: 'system-default-browser', group: 'system', category: 'slate', draw: withBadge(globe, 'check') },

  // Theme
  {
    id: 'theme', group: 'theme', category: 'sage',
    draw: k => [
      k.paper(k.fill(k.rr(42, 30, 24, 22, 5) + k.rr(25, 45, 58, 44, 15))),
      k.ink(k.fill('M54 54C54 54 43.5 65 43.5 71.5a10.5 10.5 0 0 0 21 0C64.5 65 54 54 54 54z')),
      k.accent(k.fill(k.rr(36, 18, 36, 17, 7))),
    ],
  },

  // Vicinae
  { id: 'vicinae-settings', group: 'vicinae', category: 'sand', draw: k => [k.paper(k.fill(gearPath(k, 54, 54, 32, 23.5) + k.circ(54, 54, 13), { soft: 5 }))] },
  {
    id: 'vicinae-fallback', group: 'vicinae', category: 'sand',
    draw: k => [k.paper(k.stroke('M30 43H62a19 19 0 0 1 0 38H42', 9.5), k.stroke('M43 28L28 43L43 58', 9.5))],
  },
  {
    id: 'vicinae-extensions', group: 'vicinae', category: 'sand',
    draw: k => [
      k.paper(k.stroke('M42 22V42M66 22V42', 8.5), k.stroke('M54 68V90', 8.5)),
      k.paper(k.fill('M28 40H80V52a26 26 0 0 1-52 0z', { soft: 4 })),
    ],
  },
  { id: 'vicinae-refresh-apps', group: 'vicinae', category: 'sand', draw: k => [k.paper(k.arrowArc(54, 54, 25, -70, 220, 9.5, 'end'))] },
  {
    id: 'vicinae-report-bug', group: 'vicinae', category: 'sand',
    draw: k => [
      k.paper(k.stroke('M36 50L21 44M36 62H20M36 74L21 80M72 50L87 44M72 62H88M72 74L87 80', 6), k.stroke('M44 24L48 31M64 24L60 31', 5.5)),
      k.paper(k.fill(k.rr(34, 30, 40, 58, 20))),
      k.ink(k.stroke('M34 48H74', 4.5, { opacity: 0.4 }), k.stroke('M54 52V84', 4.5, { opacity: 0.4 })),
    ],
  },
  {
    id: 'vicinae-emoji', group: 'vicinae', category: 'sand',
    draw: k => [
      k.paper(k.fill(k.circ(54, 54, 32))),
      k.ink(k.fill(k.rr(41, 40, 7.5, 14, 3.75)), k.fill(k.rr(59.5, 40, 7.5, 14, 3.75)), k.stroke('M39 62Q54 79 69 62', 6.5)),
    ],
  },
  {
    id: 'vicinae-menu-bar', group: 'vicinae', category: 'sand',
    draw: k => [
      k.paper(k.fill(k.rr(14, 20, 80, 20, 9))),
      k.paper(k.fill(k.rr(24, 46, 48, 44, 10))),
      k.ink(k.stroke('M25 30H37M47 30H59', 5.5, { opacity: 0.5 }), k.stroke('M34 60H62M34 74H52', 5.5, { opacity: 0.45 })),
    ],
  },
  {
    id: 'vicinae-tray', group: 'vicinae', category: 'sand',
    draw: k => [
      k.paper(k.fill(k.rr(12, 36, 84, 36, 14))),
      k.ink(k.fill(k.circ(32, 54, 7.5)), k.fill(k.rr(46.5, 46.5, 15, 15, 4)), k.fill(k.poly([[76, 46.5], [68, 61], [84, 61]]), { soft: 3 })),
    ],
  },
  {
    id: 'vicinae-sponsor', group: 'vicinae', category: 'clay',
    draw: k => [k.paper(k.fill('M54 86C30 70 19 56 19 41a17.5 17.5 0 0 1 35-4a17.5 17.5 0 0 1 35 4c0 15-11 29-35 45z', { soft: 3 }))],
  },
  { id: 'vicinae-config', group: 'vicinae', category: 'sand', draw: configDoc },
  {
    id: 'vicinae-default-config', group: 'vicinae', category: 'sand',
    draw: k => [k.paper2(k.fill(k.rr(34, 12, 56, 68, 11))), k.move(-6, 5, configDoc(k))],
  },
  {
    id: 'vicinae-logs', group: 'vicinae', category: 'sand',
    draw: k => [
      k.paper(k.fill(k.rr(18, 20, 72, 68, 12))),
      k.ink(k.stroke('M31 37H77M31 49H63M31 61H73M31 73H51', 5.5, { opacity: 0.55 })),
    ],
  },
  {
    id: 'vicinae-reload-scripts', group: 'vicinae', category: 'sand',
    draw: withBadge(k => [k.paper(k.stroke('M40 32L20 53L40 74', 9), k.stroke('M68 32L88 53L68 74', 9), k.stroke('M60 24L48 82', 7.5))], 'rotate'),
  },
  {
    id: 'vicinae-forget-telemetry', group: 'vicinae', category: 'sand',
    draw: k => [k.paper(k.fill(k.circ(54, 54, 32))), k.ink(k.stroke('M42 42L66 66M66 42L42 66', 8))],
  },
  {
    id: 'vicinae-oauth', group: 'vicinae', category: 'sand',
    draw: k => [k.paper(k.stroke(k.arc(38, 40, 15, 0, 359.9) + 'z', 10), k.stroke('M49 51L84 86', 10), k.stroke('M70 72L79 63M80 82L87 75', 8))],
  },
  {
    id: 'vicinae-icons', group: 'vicinae', category: 'sand',
    draw: k => [
      k.paper(k.fill(k.circ(36, 36, 14)), k.fill(k.rr(58, 22, 28, 28, 8)), k.fill(k.poly([[36, 59], [22, 84], [50, 84]]), { soft: 6 })),
      k.ink(k.fill(k.star4(72, 71, 17, 0.3))),
    ],
  },
  {
    id: 'vicinae-local-storage', group: 'vicinae', category: 'sand',
    draw: k => [
      k.paper(k.fill('M24 32c0-8 13-13 30-13s30 5 30 13v44c0 8-13 13-30 13s-30-5-30-13z')),
      k.ink(k.stroke('M25 46c0 8 13 13 29 13s29-5 29-13M25 62c0 8 13 13 29 13s29-5 29-13', 4.5, { opacity: 0.4 })),
    ],
  },
  {
    id: 'vicinae-store', group: 'vicinae', category: 'sand',
    draw: withBadge(k => [k.paper(k.stroke('M40 42V33a14 14 0 0 1 28 0V42', 7.5)), k.paper(k.fill(k.rr(22, 37, 64, 52, 12)))], 'down'),
  },

  // Window management
  { id: 'wm', group: 'wm', category: 'azure', draw: appWindow },
  {
    id: 'wm-fullscreen', group: 'wm', category: 'azure',
    draw: k => [
      k.paper(k.fill(k.rr(16, 22, 76, 64, 13))),
      k.ink(k.stroke('M59 35H77V53M77 35L60 52', 6.5), k.stroke('M49 73H31V55M31 73L48 56', 6.5)),
    ],
  },
  {
    id: 'wm-floating', group: 'wm', category: 'azure',
    draw: k => [
      k.paper2(k.fill(k.rr(14, 20, 80, 68, 13))),
      k.paper(k.fill(k.rr(34, 40, 48, 38, 10))),
      k.accent(k.fill(k.circ(45, 51, 4.4))),
    ],
  },
  {
    id: 'wm-overview', group: 'wm', category: 'azure',
    draw: k => [
      k.paper2(k.fill(k.rr(17, 63, 21, 24, 7)), k.fill(k.rr(70, 63, 21, 24, 7))),
      k.paper(k.fill(k.rr(17, 21, 74, 36, 10))),
      k.accent(k.fill(k.rr(43.5, 63, 21, 24, 7))),
    ],
  },
  {
    id: 'wm-switch-windows', group: 'wm', category: 'azure',
    draw: k => [
      k.paper2(k.fill(k.rr(19, 21, 54, 44, 10))),
      k.paper(k.fill(k.rr(33, 39, 56, 48, 10))),
      k.ink(k.stroke('M56 52H78', 5.5, { opacity: 0.4 })),
      k.accent(k.fill(k.circ(45, 52, 4.2))),
    ],
  },
  {
    id: 'wm-switch-workspaces', group: 'wm', category: 'azure',
    draw: k => [
      k.paper2(k.fill(k.rr(57.5, 57.5, 28, 28, 8.5))),
      k.paper(k.fill(k.rr(57.5, 22.5, 28, 28, 8.5)), k.fill(k.rr(22.5, 57.5, 28, 28, 8.5))),
      k.accent(k.fill(k.rr(22.5, 22.5, 28, 28, 8.5))),
    ],
  },
];

const words = id => id.split('-').map(w => w[0].toUpperCase() + w.slice(1));
for (const icon of icons) {
  icon.title ??= words(icon.id).join(' ');
  icon.subtitle ??= words(icon.group).join(' ');
}
