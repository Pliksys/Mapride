import { describe, expect, it } from 'vitest';
import { ErgPowerMatch } from '../src/control/erg-power-match';
import { PowerSourceSelector } from '../src/devices/power-source';
import { SensorHub } from '../src/devices/sensor-hub';
import { mulberry32 } from '../src/util/random';

const DT = 0.1;

/**
 * Rodillo + pedales como los medidos el 2026-12-23: el rodillo tarda unos
 * segundos en llegar a la orden y repite el objetivo; los pedales leen más.
 */
class Rig {
  real = 0;
  cmd = 0;
  private readonly rand = mulberry32(7);
  constructor(
    readonly match: ErgPowerMatch,
    readonly gain: number,
    readonly offset = 0,
  ) {}
  /** Rueda `s` segundos y devuelve la media de los pedales en los últimos 10. */
  run(s: number, target: (t: number) => number, o: { cadence?: number; riding?: boolean; lost?: boolean; trainerW?: number } = {}): number {
    let sum = 0;
    let n = 0;
    for (let t = 0; t < s; t += DT) {
      const pedal = Math.max(0, this.real * this.gain + this.offset + (this.rand() - 0.5) * 30);
      this.cmd = this.match.update(
        {
          targetW: target(t),
          pedalW: o.lost ? null : pedal,
          trainerW: o.trainerW ?? this.cmd,
          cadenceRpm: o.cadence ?? 89,
          riding: o.riding ?? true,
        },
        DT,
      );
      this.real += (this.cmd - this.real) * (1 - Math.exp(-DT / 2));
      if (t >= s - 10) {
        sum += pedal;
        n += 1;
      }
    }
    return sum / n;
  }
}

describe('ErgPowerMatch', () => {
  it('baja la orden hasta que los pedales dan el objetivo (caso real: 150 → 175)', () => {
    const rig = new Rig(new ErgPowerMatch(), 175 / 150);
    expect(rig.run(60, () => 150)).toBeGreaterThan(145);
    expect(Math.abs(rig.run(60, () => 150) - 150)).toBeLessThan(5);
    expect(Math.abs(rig.cmd - 129)).toBeLessThanOrEqual(3);
  });

  it('sube la orden si los pedales leen menos, sin pasar del límite', () => {
    const rig = new Rig(new ErgPowerMatch(), 0.95);
    expect(Math.abs(rig.run(120, () => 200) - 200)).toBeLessThan(6);
    const roto = new Rig(new ErgPowerMatch(), 0.5);
    roto.run(300, () => 200);
    expect(roto.cmd).toBe(230);
  });

  it('no oscila una vez ajustado', () => {
    const rig = new Rig(new ErgPowerMatch(), 1.16);
    rig.run(90, () => 150);
    const cmds: number[] = [];
    for (let k = 0; k < 60; k++) {
      rig.run(10, () => 150);
      cmds.push(rig.cmd);
    }
    expect(Math.max(...cmds) - Math.min(...cmds)).toBeLessThanOrEqual(6);
  });

  it('lo aprendido vale al cambiar de bloque y en rampas', () => {
    const rig = new Rig(new ErgPowerMatch(), 1.16);
    rig.run(90, () => 150);
    rig.match.update({ targetW: 240, pedalW: 150, trainerW: 129, cadenceRpm: 89, riding: true }, DT);
    expect(rig.match.getFactor() * 240).toBeLessThan(215);
    expect(Math.abs(rig.run(30, () => 240) - 240)).toBeLessThan(10);
    // Rampa de test: 20 W por minuto.
    const end = rig.run(180, (t) => 100 + Math.round(t / 3));
    expect(Math.abs(end - 158)).toBeLessThan(8);
  });

  it('al hundirse la cadencia o si el rodillo no da la orden, no aprende', () => {
    const lento = new Rig(new ErgPowerMatch(), 0.7);
    lento.run(120, () => 300, { cadence: 45 });
    expect(lento.match.getFactor()).toBe(1);
    const flojo = new Rig(new ErgPowerMatch(), 0.7);
    flojo.run(120, () => 300, { trainerW: 200 });
    expect(flojo.match.getFactor()).toBe(1);
  });

  it('en pausa no cambia nada', () => {
    const rig = new Rig(new ErgPowerMatch(), 1.16);
    rig.run(120, () => 150, { riding: false });
    expect(rig.match.getFactor()).toBe(1);
  });

  it('sin pedales mantiene la orden un momento y luego manda el rodillo', () => {
    const rig = new Rig(new ErgPowerMatch(), 1.16);
    rig.run(90, () => 150);
    const factor = rig.match.getFactor();
    rig.run(10, () => 150, { lost: true });
    expect(rig.cmd).toBe(Math.round(150 * factor));
    rig.run(10, () => 150, { lost: true });
    expect(rig.cmd).toBe(150);
    rig.run(1, () => 150);
    expect(rig.cmd).toBe(Math.round(150 * factor)); // al volver, sin aprender otra vez
  });
});

describe('PowerSourceSelector', () => {
  const trainer = { powerW: 150, cadenceRpm: 88 };

  it('sin pedales usa el rodillo', () => {
    expect(new PowerSourceSelector().pick(new SensorHub(3000), trainer, 0)).toEqual({ source: 'trainer', ...trainer });
  });

  it('con pedales manda su potencia; la cadencia, si la dan', () => {
    const hub = new SensorHub(3000);
    const s = new PowerSourceSelector();
    hub.set('pedalPower', 175, 0);
    expect(s.pick(hub, trainer, 0)).toEqual({ source: 'pedals', powerW: 175, cadenceRpm: 88 });
    hub.set('pedalCadence', 90, 100);
    expect(s.pick(hub, trainer, 100).cadenceRpm).toBe(90);
    // Dejar de pedalear (0 W) no es perder los pedales.
    hub.set('pedalPower', 0, 200);
    expect(s.pick(hub, trainer, 200)).toMatchObject({ source: 'pedals', powerW: 0 });
  });

  it('si callan vuelve al rodillo, y a los pedales cuando son estables', () => {
    const hub = new SensorHub(3000);
    const s = new PowerSourceSelector(3000);
    hub.set('pedalPower', 175, 0);
    s.pick(hub, trainer, 0);
    expect(s.pick(hub, trainer, 3500)).toEqual({ source: 'trainer', ...trainer });
    hub.set('pedalPower', 176, 5000);
    expect(s.pick(hub, trainer, 5000).source).toBe('trainer');
    hub.set('pedalPower', 176, 8000);
    expect(s.pick(hub, trainer, 8000).source).toBe('pedals');
  });

  it('las lecturas del rodillo no se mezclan con las de los pedales', () => {
    const hub = new SensorHub(3000);
    hub.set('power', 150, 0);
    hub.set('pedalPower', 175, 0);
    expect(hub.readings(0).powerW).toBe(150);
  });
});
