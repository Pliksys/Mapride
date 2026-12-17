import { BIKE_SVG, SADDLE_SVG } from './bike';

/**
 * Ciclista visto desde atrás, en SVG (caja 344×925). Tres capas que se
 * superponen: la bici (fija), las piernas (un fotograma por posición de la
 * biela) y el cuerpo (fijo; la app lo balancea un poco al pedalear).
 * Maillot, casco y piel salen de Personalización.
 */

export const ART_W = 344;
export const ART_H = 925;
/** Punto de apoyo de la rueda en el suelo (fracción del alto). */
export const CONTACT_Y = 0.97;
/** Pivote del balanceo del cuerpo (en la caja): el sillín. */
export const SWAY_PIVOT = { x: 172, y: 520 };

export interface CyclistColors {
  jersey: string;
  helmet: string;
  skin: string;
}

const INK = '#0a1322';
const NAVY = '#13263d';
const NAVY_HI = '#1b3656';
const GREEN = '#18e88f';

type P = { x: number; y: number };

const f = (n: number) => Math.round(n * 10) / 10;
const lerp = (a: P, b: P, t: number): P => ({ x: a.x + (b.x - a.x) * t, y: a.y + (b.y - a.y) * t });

/** Mezcla un color #rrggbb con otro (t = 0 → el primero, 1 → el segundo). */
export function mix(hex: string, to: string, t: number): string {
  const p = (h: string) => [1, 3, 5].map((i) => parseInt(h.slice(i, i + 2), 16));
  const a = p(hex), b = p(to);
  if (a.some(Number.isNaN) || b.some(Number.isNaN)) return hex;
  return '#' + a.map((v, i) => Math.round(v + (b[i]! - v) * t).toString(16).padStart(2, '0')).join('');
}

function palette(c: CyclistColors) {
  return {
    jersey: c.jersey,
    jerseyDark: mix(c.jersey, '#000000', 0.38),
    helmetHi: mix(c.helmet, '#ffffff', 0.4),
    helmet: c.helmet,
    helmetDark: mix(c.helmet, '#000000', 0.38),
    skin: c.skin,
    skinShade: mix(c.skin, '#000000', 0.2),
    skinDeep: mix(c.skin, '#000000', 0.32),
    skinHi: mix(c.skin, '#ffffff', 0.38),
    skinFar: mix(c.skin, '#000000', 0.12),
  };
}

/** Contorno suave (Catmull-Rom → Bézier) por una lista cerrada de puntos. */
function smooth(pts: P[]): string {
  const n = pts.length;
  let d = `M${f(pts[0]!.x)} ${f(pts[0]!.y)}`;
  for (let i = 0; i < n; i++) {
    const p0 = pts[(i - 1 + n) % n]!, p1 = pts[i]!, p2 = pts[(i + 1) % n]!, p3 = pts[(i + 2) % n]!;
    const c1 = { x: p1.x + (p2.x - p0.x) / 6, y: p1.y + (p2.y - p0.y) / 6 };
    const c2 = { x: p2.x - (p3.x - p1.x) / 6, y: p2.y - (p3.y - p1.y) / 6 };
    d += ` C${f(c1.x)} ${f(c1.y)} ${f(c2.x)} ${f(c2.y)} ${f(p2.x)} ${f(p2.y)}`;
  }
  return d + 'Z';
}

/** Punto a lo largo de a→b (fracción t), desplazado d en perpendicular hacia fuera del lado s. */
function at(a: P, b: P, t: number, d: number, s: number): P {
  const dx = b.x - a.x, dy = b.y - a.y, L = Math.hypot(dx, dy) || 1;
  const nx = (-dy / L) * s, ny = (dx / L) * s;
  return { x: a.x + dx * t - nx * d, y: a.y + dy * t - ny * d };
}

const svg = (body: string) => `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${ART_W} ${ART_H}">${body}</svg>`;

/** Capa de la bici (del diseñador). */
export function bikeLayer(): string {
  return svg(BIKE_SVG);
}

interface Leg {
  side: -1 | 1;
  lift: number;
  hip: P;
  knee: P;
  ankle: P;
}

function legAt(side: -1 | 1, phase: number): Leg {
  const lift = Math.sin(phase); // 1 = pie abajo, -1 = arriba
  const out = Math.cos(phase);
  return {
    side,
    lift,
    hip: { x: 172 + side * 42, y: 505 },
    knee: { x: 172 + side * (50 + 5 * out), y: 615 + 22 * lift },
    ankle: { x: 172 + side * (42 + 4 * out), y: 735 + 45 * lift },
  };
}

function drawLeg(l: Leg, far: boolean, c: ReturnType<typeof palette>): string {
  const s = l.side, H = l.hip, K = l.knee, A = l.ankle;
  const outline = smooth([
    at(H, K, 0.0, 38, s), at(H, K, 0.45, 34, s), at(H, K, 0.85, 23, s), at(K, A, 0.0, 21, s),
    at(K, A, 0.22, 28, s), at(K, A, 0.5, 22, s), at(K, A, 0.8, 13, s), at(K, A, 1.02, 12, s),
    at(K, A, 1.02, -12, s), at(K, A, 0.8, -12, s), at(K, A, 0.45, -20, s), at(K, A, 0.18, -22, s),
    at(K, A, 0.0, -19, s), at(H, K, 0.85, -21, s), at(H, K, 0.4, -31, s), at(H, K, 0.0, -36, s),
  ]);
  const calfShade = smooth([at(K, A, 0.08, 20, s), at(K, A, 0.25, 29, s), at(K, A, 0.5, 22, s), at(K, A, 0.62, 12, s), at(K, A, 0.35, 12, s)]);
  const calfHi = smooth([at(K, A, 0.12, -10, s), at(K, A, 0.3, -18, s), at(K, A, 0.5, -14, s), at(K, A, 0.4, -6, s)]);
  const sorted = (p: P, q: P): [P, P] => (p.x < q.x ? [p, q] : [q, p]);
  const [bandA, bandB] = sorted(at(H, K, 0.46, 35, 1), at(H, K, 0.46, -35, 1));
  const [bandD, bandC] = sorted(at(H, K, 0.56, 32, 1), at(H, K, 0.56, -32, 1));
  const sock = smooth([at(K, A, 0.6, 15, s), at(K, A, 1.06, 13, s), at(K, A, 1.06, -13, s), at(K, A, 0.6, -14, s)]);
  // Zapatilla vista desde atrás (talón y suela), algo girada según la biela.
  const tilt = -s * 8 * Math.cos(l.lift);
  const sx = A.x, sy = A.y + 30;
  return `
<path d="${outline}" fill="${far ? c.skinFar : c.skin}" stroke="${INK}" stroke-width="4" stroke-linejoin="round"/>
<path d="${calfShade}" fill="${far ? c.skinDeep : c.skinShade}" opacity=".6"/>
<path d="${calfHi}" fill="${c.skinHi}" opacity="${far ? 0.2 : 0.55}"/>
<path d="M${f(bandA.x)} ${f(bandA.y)} Q${f(H.x - 41)} ${f(H.y + 10)} ${f(H.x - 39)} ${f(H.y - 14)} L${f(H.x + 39)} ${f(H.y - 14)} Q${f(H.x + 41)} ${f(H.y + 10)} ${f(bandB.x)} ${f(bandB.y)} Z" fill="${NAVY}" stroke="${INK}" stroke-width="4" stroke-linejoin="round"/>
<path d="M${f(bandA.x)} ${f(bandA.y)} L${f(bandB.x)} ${f(bandB.y)} L${f(bandC.x)} ${f(bandC.y)} L${f(bandD.x)} ${f(bandD.y)} Z" fill="${GREEN}" stroke="${INK}" stroke-width="3" stroke-linejoin="round"/>
<path d="${sock}" fill="${NAVY}" stroke="${INK}" stroke-width="3.5"/>
<g transform="rotate(${f(tilt)} ${f(sx)} ${f(sy)}) translate(${f(sx)} ${f(sy)}) scale(.85) translate(${f(-sx)} ${f(-sy)})">
<path d="M${f(sx - 24)} ${f(sy - 24)} Q${f(sx)} ${f(sy - 38)} ${f(sx + 24)} ${f(sy - 24)} L${f(sx + 27)} ${f(sy + 22)} Q${f(sx)} ${f(sy + 36)} ${f(sx - 27)} ${f(sy + 22)} Z" fill="${c.jersey}" stroke="${INK}" stroke-width="4"/>
<path d="M${f(sx - 18)} ${f(sy - 20)} Q${f(sx)} ${f(sy - 30)} ${f(sx + 18)} ${f(sy - 20)} L${f(sx + 15)} ${f(sy - 6)} Q${f(sx)} ${f(sy - 12)} ${f(sx - 15)} ${f(sy - 6)} Z" fill="${c.jerseyDark}" opacity=".8"/>
<path d="M${f(sx - 27)} ${f(sy + 14)} Q${f(sx)} ${f(sy + 30)} ${f(sx + 27)} ${f(sy + 14)} L${f(sx + 25)} ${f(sy + 26)} Q${f(sx)} ${f(sy + 42)} ${f(sx - 25)} ${f(sy + 26)} Z" fill="${INK}"/>
</g>`;
}

/**
 * Capa de piernas con la biela en `phase` (radianes; 0 = biela izquierda
 * horizontal hacia delante, π/2 = pie izquierdo abajo).
 */
export function legsLayer(phase: number, colors: CyclistColors): string {
  const c = palette(colors);
  const L = legAt(-1, phase), R = legAt(1, phase + Math.PI);
  // La pierna con el pie más arriba queda detrás (más oscura).
  const far = L.lift < R.lift ? L : R;
  const near = far === L ? R : L;
  return svg(drawLeg(far, true, c) + drawLeg(near, false, c));
}

/** Capa del cuerpo: de cintura para arriba, culotte, manillar y sillín. */
export function bodyLayer(colors: CyclistColors): string {
  const c = palette(colors);
  // Ids propios por combinación de colores: dos ciclistas en pantalla no se pisan los degradados.
  const id = `${colors.jersey}${colors.helmet}`.replace(/#/g, '');
  const body = `
<defs>
<linearGradient id="jg${id}" x1="0" x2="1"><stop offset="0" stop-color="${c.jerseyDark}"/><stop offset=".3" stop-color="${c.jersey}"/><stop offset=".62" stop-color="${c.jersey}"/><stop offset="1" stop-color="${c.jerseyDark}"/></linearGradient>
<linearGradient id="hg${id}" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="${c.helmetHi}"/><stop offset=".6" stop-color="${c.helmet}"/><stop offset="1" stop-color="${c.helmetDark}"/></linearGradient>
<linearGradient id="sg${id}" x1="0" x2="1"><stop offset="0" stop-color="#0e1d31"/><stop offset=".45" stop-color="${NAVY_HI}"/><stop offset="1" stop-color="#0e1d31"/></linearGradient>
</defs>
<g transform="translate(172 49.5) scale(0.93 1.05) translate(-172 0)">
<path d="M50 392 Q38 430 48 468" fill="none" stroke="${INK}" stroke-width="20" stroke-linecap="round"/>
<path d="M294 392 Q306 430 296 468" fill="none" stroke="${INK}" stroke-width="20" stroke-linecap="round"/>
<path d="${smooth([{ x: 66, y: 250 }, { x: 40, y: 262 }, { x: 30, y: 306 }, { x: 38, y: 352 }, { x: 52, y: 388 }, { x: 84, y: 388 }, { x: 80, y: 348 }, { x: 76, y: 304 }, { x: 86, y: 266 }])}" fill="${c.skinFar}" stroke="${INK}" stroke-width="4"/>
<path d="${smooth([{ x: 278, y: 250 }, { x: 304, y: 262 }, { x: 314, y: 306 }, { x: 306, y: 352 }, { x: 292, y: 388 }, { x: 260, y: 388 }, { x: 264, y: 348 }, { x: 268, y: 304 }, { x: 258, y: 266 }])}" fill="${c.skin}" stroke="${INK}" stroke-width="4"/>
<path d="${smooth([{ x: 300, y: 280 }, { x: 306, y: 316 }, { x: 298, y: 356 }, { x: 292, y: 340 }, { x: 296, y: 310 }])}" fill="${c.skinHi}" opacity=".55"/>
<path d="${smooth([{ x: 44, y: 282 }, { x: 40, y: 320 }, { x: 48, y: 356 }, { x: 56, y: 340 }, { x: 52, y: 308 }])}" fill="${c.skinDeep}" opacity=".5"/>
<path d="${smooth([{ x: 40, y: 374 }, { x: 66, y: 366 }, { x: 90, y: 376 }, { x: 88, y: 408 }, { x: 66, y: 418 }, { x: 42, y: 408 }])}" fill="${NAVY}" stroke="${INK}" stroke-width="4"/>
<path d="${smooth([{ x: 304, y: 374 }, { x: 278, y: 366 }, { x: 254, y: 376 }, { x: 256, y: 408 }, { x: 278, y: 418 }, { x: 302, y: 408 }])}" fill="${NAVY}" stroke="${INK}" stroke-width="4"/>
<path d="M50 380 Q66 374 82 381 M262 381 Q278 374 294 380" stroke="${c.jersey}" stroke-width="5" fill="none" stroke-linecap="round"/>
<path d="${smooth([{ x: 96, y: 292 }, { x: 172, y: 300 }, { x: 248, y: 292 }, { x: 268, y: 344 }, { x: 272, y: 404 }, { x: 252, y: 440 }, { x: 172, y: 448 }, { x: 92, y: 440 }, { x: 72, y: 404 }, { x: 76, y: 344 }])}" fill="url(#sg${id})" stroke="${INK}" stroke-width="4"/>
<path d="M172 302 L172 400" stroke="${INK}" stroke-width="3" opacity=".6"/>
<path d="M96 318 Q92 370 104 432 M248 318 Q252 370 240 432" stroke="${c.jersey}" stroke-width="3" fill="none" opacity=".7"/>
<path d="${smooth([{ x: 70, y: 146 }, { x: 46, y: 176 }, { x: 28, y: 232 }, { x: 24, y: 262 }, { x: 68, y: 276 }, { x: 86, y: 220 }, { x: 98, y: 168 }])}" fill="${c.jerseyDark}" stroke="${INK}" stroke-width="4"/>
<path d="${smooth([{ x: 274, y: 146 }, { x: 298, y: 176 }, { x: 316, y: 232 }, { x: 320, y: 262 }, { x: 276, y: 276 }, { x: 258, y: 220 }, { x: 246, y: 168 }])}" fill="${c.jersey}" stroke="${INK}" stroke-width="4"/>
<path d="M25 246 Q46 256 70 260 L68 276 Q44 272 23 262 Z" fill="${GREEN}" stroke="${INK}" stroke-width="3" stroke-linejoin="round"/>
<path d="M319 246 Q298 256 274 260 L276 276 Q300 272 321 262 Z" fill="${GREEN}" stroke="${INK}" stroke-width="3" stroke-linejoin="round"/>
<path d="${smooth([{ x: 136, y: 116 }, { x: 96, y: 126 }, { x: 66, y: 150 }, { x: 72, y: 200 }, { x: 86, y: 250 }, { x: 92, y: 300 }, { x: 172, y: 312 }, { x: 252, y: 300 }, { x: 258, y: 250 }, { x: 272, y: 200 }, { x: 278, y: 150 }, { x: 248, y: 126 }, { x: 208, y: 116 }, { x: 172, y: 124 }])}" fill="url(#jg${id})" stroke="${INK}" stroke-width="4"/>
<path d="${smooth([{ x: 84, y: 168 }, { x: 100, y: 172 }, { x: 112, y: 240 }, { x: 112, y: 298 }, { x: 98, y: 296 }, { x: 90, y: 236 }])}" fill="${GREEN}" opacity=".95"/>
<path d="${smooth([{ x: 260, y: 168 }, { x: 244, y: 172 }, { x: 232, y: 240 }, { x: 232, y: 298 }, { x: 246, y: 296 }, { x: 254, y: 236 }])}" fill="${GREEN}" opacity=".95"/>
<path d="${smooth([{ x: 126, y: 140 }, { x: 172, y: 150 }, { x: 218, y: 140 }, { x: 206, y: 200 }, { x: 172, y: 210 }, { x: 138, y: 200 }])}" fill="#ffffff" opacity=".1"/>
<path d="M100 236 Q172 248 244 236 L250 298 Q172 312 94 298 Z" fill="${c.jerseyDark}" opacity=".6" stroke="${INK}" stroke-width="3"/>
<path d="M148 244 L146 306 M196 244 L198 306" stroke="${INK}" stroke-width="3" opacity=".6"/>
<path d="M100 236 Q172 248 244 236" stroke="${GREEN}" stroke-width="5" fill="none"/>
<path d="M94 298 Q172 314 250 298" stroke="${INK}" stroke-width="6" fill="none"/>
<path d="M144 96 L200 96 L204 124 Q172 132 140 124 Z" fill="${c.skinShade}" stroke="${INK}" stroke-width="3.5"/>
<path d="M138 122 Q172 134 206 122" stroke="${c.jerseyDark}" stroke-width="6" fill="none"/>
<path d="${smooth([{ x: 116, y: 62 }, { x: 128, y: 24 }, { x: 172, y: 10 }, { x: 216, y: 24 }, { x: 228, y: 62 }, { x: 214, y: 86 }, { x: 172, y: 94 }, { x: 130, y: 86 }])}" fill="url(#hg${id})" stroke="${INK}" stroke-width="4"/>
<path d="M150 22 Q144 40 146 58 M172 16 L172 54 M194 22 Q200 40 198 58" stroke="${INK}" stroke-width="9" stroke-linecap="round" opacity=".8"/>
<path d="M128 40 Q134 56 132 70 M216 40 Q210 56 212 70" stroke="${INK}" stroke-width="7" stroke-linecap="round" opacity=".7"/>
<path d="M126 70 Q172 56 218 70" stroke="${GREEN}" stroke-width="7" fill="none"/>
<path d="M140 84 Q172 76 204 84 L200 98 Q172 104 144 98 Z" fill="${INK}"/>
<circle cx="172" cy="90" r="5" fill="#4a5a72"/>
</g>
${SADDLE_SVG}`;
  return svg(body);
}
