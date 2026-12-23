import type { RideSample, SplitInfo } from './ride-engine';

/** Vuelta de una muestra: bloque o automática; en actividades antiguas, la del circuito. */
export const splitOf = (s: RideSample): number => s.split ?? s.lap;

/** Muestras agrupadas por vuelta. */
export function groupBySplit(samples: readonly RideSample[]): RideSample[][] {
  const groups: RideSample[][] = [];
  for (const s of samples) {
    const last = groups.at(-1);
    if (!last || splitOf(last[0]!) !== splitOf(s)) groups.push([s]);
    else last.push(s);
  }
  return groups;
}

/** Nombre del bloque de una vuelta (el último anotado); undefined si no es un bloque. */
export const splitNameOf = (group: readonly RideSample[]): string | undefined =>
  group.reduce<string | undefined>((name, s) => s.splitName ?? name, undefined);

/**
 * Vueltas de una actividad grabada (las mismas que los laps del .fit). Cada
 * vuelta empieza donde terminó la anterior para no perder tiempo ni distancia.
 */
export function splitsFromSamples(samples: readonly RideSample[]): SplitInfo[] {
  const groups = groupBySplit(samples);
  const out: SplitInfo[] = [];
  groups.forEach((g, i) => {
    const first = i > 0 ? groups[i - 1]!.at(-1)! : g[0]!;
    const last = g.at(-1)!;
    const timeS = last.elapsedS - first.elapsedS;
    if (timeS <= 0) return;
    const distanceM = last.distanceM - first.distanceM;
    const name = splitNameOf(g);
    const power = g.filter((s) => s.powerW != null);
    out.push({
      index: out.length + 1,
      timeS,
      distanceM,
      avgPowerW: power.length ? power.reduce((a, s) => a + s.powerW!, 0) / power.length : 0,
      avgSpeedMs: distanceM / timeS,
      ...(name != null ? { name } : {}),
    });
  });
  return out;
}
