import type { SensorHub } from './sensor-hub';

export type PowerSource = 'pedals' | 'trainer';

export interface PowerSourceReading {
  /** De dónde salen la potencia y la cadencia de la sesión. */
  source: PowerSource;
  powerW: number | null;
  cadenceRpm: number | null;
}

/**
 * Elige la fuente de potencia cuando hay potenciómetro (pedales) además del
 * rodillo: mandan los pedales mientras emiten y, si callan, el rodillo.
 *
 * Los pedales caducan a los pocos segundos en el `SensorHub`. Para no ir y
 * venir con una conexión inestable, sólo se vuelve a ellos cuando llevan
 * `returnAfterMs` emitiendo sin cortes.
 */
export class PowerSourceSelector {
  private source: PowerSource = 'trainer';
  private aliveSince: number | null = null;
  private everUsed = false;

  constructor(private readonly returnAfterMs = 3000) {}

  /**
   * `trainer` son las lecturas del rodillo ya filtradas. La cadencia sale de
   * los pedales si la dan (es medida; la del rodillo suele ser estimada).
   */
  pick(
    hub: SensorHub,
    trainer: { powerW: number | null; cadenceRpm: number | null },
    nowMs: number,
  ): PowerSourceReading {
    const pedalW = hub.get('pedalPower', nowMs);
    if (pedalW == null) {
      this.source = 'trainer';
      this.aliveSince = null;
    } else {
      this.aliveSince ??= nowMs;
      // La primera vez se usan enseguida; tras un corte, cuando son estables.
      if (!this.everUsed || nowMs - this.aliveSince >= this.returnAfterMs) {
        this.source = 'pedals';
        this.everUsed = true;
      }
    }
    if (this.source === 'trainer') return { source: 'trainer', ...trainer };
    return {
      source: 'pedals',
      powerW: pedalW,
      cadenceRpm: hub.get('pedalCadence', nowMs) ?? trainer.cadenceRpm,
    };
  }
}
