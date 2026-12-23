import { Decoder, Stream } from '@garmin/fitsdk';
import { describe, expect, it } from 'vitest';
import { encodeActivityFit } from '../src/fit/activity';
import { DEFAULT_PHYSICS } from '../src/physics/bike-model';
import { splitsFromSamples } from '../src/ride/laps';
import { RideEngine } from '../src/ride/ride-engine';
import { processRoute } from '../src/route/process';
import { WorkoutEngine } from '../src/workout/engine';
import { stepName, type Workout } from '../src/workout/model';

// Circuito llano de 1 km: con auto lap de 500 m habría muchas vueltas.
const route = processRoute(
  Array.from({ length: 21 }, (_, i) => ({ lat: 39.47 + (1000 * i) / 20 / 111_195, lon: -0.38, ele: 10 })),
);
const workout: Workout = {
  name: 'Z2',
  format: 'mapride',
  steps: [
    { durationS: 100, target: { kind: 'watts', start: 130, end: 130 }, intensity: 'warmup' },
    { durationS: 200, target: { kind: 'watts', start: 200, end: 200 }, intensity: 'active', label: 'Z2 suave' },
    { durationS: 50, target: { kind: 'watts', start: 120, end: 120 }, intensity: 'cooldown' },
  ],
};

const newEngine = () => new RideEngine({ route, physics: DEFAULT_PHYSICS, loop: true, autoLapM: 500 });

/** Un tick como el de la app: entreno, motor y bloque en curso. */
function step(e: RideEngine, w: WorkoutEngine, nowMs: number) {
  const ws = w.tick(0.1);
  e.tick(0.1, { powerW: ws.targetW ?? 90, cadenceRpm: 90, heartRateBpm: 140 }, nowMs);
  e.setBlock(
    ws.step ? { index: ws.stepIndex, name: stepName(ws.step) } : { index: ws.stepIndex, name: 'Después', extra: true },
  );
}

function ride(e: RideEngine, w: WorkoutEngine, seconds: number) {
  e.start();
  const t0 = e.snapshot().elapsedS;
  for (let i = 1; i <= Math.round(seconds * 10); i++) step(e, w, (t0 + i / 10) * 1000);
}

describe('vueltas por bloques del entreno', () => {
  it('una vuelta por bloque, sin auto lap ni vueltas del circuito', () => {
    const e = newEngine();
    const w = new WorkoutEngine(workout, 240);
    ride(e, w, 99);
    expect(e.snapshot().distanceM).toBeGreaterThan(500);
    expect(e.snapshot().lastSplit).toBeNull();
    ride(e, w, 2);
    const first = e.snapshot().lastSplit!;
    expect(first).toMatchObject({ index: 1, name: 'Calentamiento' });
    expect(first.timeS).toBeCloseTo(100, 0);
    expect(first.avgPowerW).toBeCloseTo(130, 0);

    ride(e, w, 255); // hasta 6 s después del final
    expect(e.snapshot().lap).toBeGreaterThan(1);
    expect(e.snapshot().lastSplit).toMatchObject({ index: 3, name: 'Vuelta a la calma' });
    e.finish();

    const splits = splitsFromSamples(e.getSamples());
    expect(splits.map((s) => s.name)).toEqual(['Calentamiento', 'Z2 suave', 'Vuelta a la calma']);
    expect(splits.map((s) => Math.round(s.timeS))).toEqual([100, 200, 56]);
    expect(splits.map((s) => Math.round(s.avgPowerW / 10))).toEqual([13, 20, 12]);

    const bytes = encodeActivityFit({ samples: e.getSamples(), includePosition: true, ftpW: 240 });
    const { messages, errors } = new Decoder(Stream.fromByteArray(bytes)).read({ convertTypesToStrings: true });
    expect(errors).toHaveLength(0);
    const laps = messages.lapMesgs as Record<string, unknown>[];
    expect(laps.map((l) => l.lapTrigger)).toEqual(['time', 'time', 'sessionEnd']);
    expect(Math.round(laps[1]!.totalTimerTime as number)).toBe(200);
  });

  it('si se sigue rodando un rato tras el entreno, es una vuelta aparte', () => {
    const e = newEngine();
    ride(e, new WorkoutEngine(workout, 240), 400);
    e.finish();
    expect(splitsFromSamples(e.getSamples()).map((s) => s.name)).toEqual([
      'Calentamiento',
      'Z2 suave',
      'Vuelta a la calma',
      'Después',
    ]);
  });

  it('saltar un bloque cierra su vuelta; saltar varios seguidos no crea vueltas vacías', () => {
    const e = newEngine();
    const w = new WorkoutEngine(workout, 240);
    ride(e, w, 60.3);
    w.skipStep();
    ride(e, w, 0.2);
    w.skipStep();
    ride(e, w, 40);
    e.finish();
    const splits = splitsFromSamples(e.getSamples());
    expect(splits.map((s) => s.name)).toEqual(['Calentamiento', 'Vuelta a la calma']);
  });

  it('al continuar tras un cierre sigue en el mismo bloque', () => {
    const a = newEngine();
    const wa = new WorkoutEngine(workout, 240);
    ride(a, wa, 150);
    const b = newEngine();
    const wb = new WorkoutEngine(workout, 240);
    b.restore(JSON.parse(JSON.stringify(a.exportState())));
    wb.restore(wa.exportState());
    ride(b, wb, 200);
    b.finish();
    expect(splitsFromSamples(b.getSamples()).map((s) => [s.name, Math.round(s.timeS)])).toEqual([
      ['Calentamiento', 100],
      ['Z2 suave', 200],
      ['Vuelta a la calma', 50],
    ]);
  });
});

describe('stepName', () => {
  it('usa la etiqueta o el tipo, con la repetición', () => {
    const s = { durationS: 30, target: { kind: 'free' }, intensity: 'active', repeat: { index: 2, of: 5 } } as const;
    expect(stepName(s)).toBe('Trabajo 2/5');
    expect(stepName({ ...s, label: 'Serie' })).toBe('Serie 2/5');
  });
});
