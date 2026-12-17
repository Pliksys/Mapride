/**
 * Paleta de MapRide, la misma que TrainIQ: fondo marino, cian como color de
 * acción, aguamarina y verde para el progreso.
 */
export const colors = {
  bg: '#0b1424',
  surface: '#121e33',
  surfaceAlt: '#1b2a44',
  overlay: 'rgba(11, 20, 36, 0.82)',
  border: '#22314d',
  text: '#e6edf7',
  textDim: '#8a9ab5',
  /** Relleno de acento (botones, elegido) y texto de acento. */
  accent: '#04c8f8',
  /** Texto sobre `accent` o sobre el degradado de marca. */
  onAccent: '#0b1424',
  accentDim: '#0a74a8',
  /** Fondo suave de acento para lo elegido (segmentos, chips): el texto sigue en blanco. */
  accentSoft: 'rgba(4, 200, 248, 0.24)',
  /** Aguamarina: segundo color de marca (fantasma, detalles). */
  violet: '#0ff2eb',
  /** Verde de marca: progreso, «hoy», avisos positivos. */
  cta: '#18e88f',
  danger: '#f87171',
  ok: '#34d399',
  power: '#ffb224',
  hr: '#ff5d73',
  route: '#04c8f8',
} as const;

/** Degradado de marca (cian → aguamarina → verde), como en TrainIQ. */
export const brandGradient = ['#04c8f8', '#0ff2eb', '#18e88f'] as const;

/** Degradados para tarjetas y mosaicos (de arriba-izquierda a abajo-derecha). */
export const gradients = {
  hero: ['#123257', '#0f2240', '#121e33'],
  week: ['#0f3a4a', '#122a3f'],
  orange: ['#c2410c', '#4a1d0e'],
  violet: ['#0a74a8', '#123257'],
  blue: ['#1d5fa8', '#13294a'],
  green: ['#0d6b52', '#0f2f33'],
  pink: ['#be185d', '#4a1030'],
  teal: ['#0e7c86', '#0f2f3a'],
  slate: ['#3b4a63', '#162238'],
} as const satisfies Record<string, readonly [string, string, ...string[]]>;

export type GradientName = keyof typeof gradients;

export const spacing = (n: number) => n * 4;
