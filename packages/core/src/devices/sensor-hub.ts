import type { SensorReadings } from './types';

/** `power` y `cadence` son del rodillo; `pedal*`, del potenciómetro aparte. */
export type SensorChannel = 'power' | 'cadence' | 'heartRate' | 'pedalPower' | 'pedalCadence';

/**
 * Últimas lecturas de los sensores reales con caducidad: si un sensor deja
 * de emitir durante `staleAfterMs`, su valor pasa a null (y la potencia, a 0
 * a efectos de física, lo decide el motor).
 */
export class SensorHub {
  private readonly values = new Map<SensorChannel, { v: number; t: number }>();

  constructor(private readonly staleAfterMs = 3000) {}

  set(channel: SensorChannel, value: number, nowMs: number): void {
    if (Number.isFinite(value)) this.values.set(channel, { v: value, t: nowMs });
  }

  clear(channel?: SensorChannel): void {
    if (channel) this.values.delete(channel);
    else this.values.clear();
  }

  get(channel: SensorChannel, nowMs: number): number | null {
    const e = this.values.get(channel);
    return e && nowMs - e.t <= this.staleAfterMs ? e.v : null;
  }

  /** Rodillo y pulso (el potenciómetro aparte lo elige `PowerSourceSelector`). */
  readings(nowMs: number): SensorReadings {
    return {
      powerW: this.get('power', nowMs),
      cadenceRpm: this.get('cadence', nowMs),
      heartRateBpm: this.get('heartRate', nowMs),
    };
  }
}
