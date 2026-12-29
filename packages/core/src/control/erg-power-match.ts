export interface ErgPowerMatchOptions {
  /** Segundos que se ignoran tras cambiar la orden: el rodillo tarda en llegar. */
  settleS?: number;
  /** Segundos de pedaleo que se promedian antes de cada corrección. */
  windowS?: number;
  /** Corrección máxima de una vez (0.08 = 8 %). */
  maxStep?: number;
  /** Límites del factor que se aplica al objetivo. */
  minFactor?: number;
  maxFactor?: number;
  /** Error que no merece corregir (0.015 = 1,5 %). */
  tolerance?: number;
  /** Por debajo de esta cadencia no se aprende nada. */
  minCadenceRpm?: number;
  /** Segundos sin pedales durante los que se mantiene la corrección. */
  holdS?: number;
}

export interface ErgPowerMatchInput {
  /** Objetivo del entreno (W), medido en los pedales. */
  targetW: number;
  /** Potencia de los pedales, o null si no hay. */
  pedalW: number | null;
  /** Potencia que dice el rodillo, o null si no la da. */
  trainerW: number | null;
  cadenceRpm: number | null;
  /** false en pausa: ni se aprende ni corre el tiempo. */
  riding: boolean;
}

/** Cambio de objetivo de golpe a partir del cual se vuelve a esperar (W). */
const TARGET_JUMP_W = 5;

/**
 * Corrige el ERG con los pedales. El rodillo frena según su propia medida, así
 * que si lee menos que los pedales obliga a mover más vatios de los pedidos.
 * Aquí se aprende la relación entre ambos y se le pide lo que haga falta para
 * que sean los pedales los que den el objetivo.
 *
 * Va por tramos: orden → espera a que se asiente → media de unos segundos →
 * corrección. Así nunca corrige con datos de antes de la última orden y no
 * oscila. Es un factor y no una resta, para que valga al cambiar de bloque.
 */
export class ErgPowerMatch {
  private factor = 1;
  private settleLeft: number;
  private sumPedal = 0;
  private sumTarget = 0;
  private time = 0;
  private lastTarget: number | null = null;
  private lostFor = 0;
  private readonly o: Required<ErgPowerMatchOptions>;

  constructor(opts: ErgPowerMatchOptions = {}) {
    this.o = {
      settleS: 5,
      windowS: 8,
      maxStep: 0.08,
      minFactor: 0.7,
      maxFactor: 1.15,
      tolerance: 0.015,
      minCadenceRpm: 60,
      holdS: 15,
      ...opts,
    };
    this.settleLeft = this.o.settleS;
  }

  /** Relación aprendida (1 = rodillo y pedales coinciden). */
  getFactor(): number {
    return this.factor;
  }

  private restart(settleS: number): void {
    this.settleLeft = settleS;
    this.sumPedal = 0;
    this.sumTarget = 0;
    this.time = 0;
  }

  /** Avanza `dtS` y devuelve los vatios que hay que pedir al rodillo. */
  update(i: ErgPowerMatchInput, dtS: number): number {
    if (this.lastTarget == null || Math.abs(i.targetW - this.lastTarget) > TARGET_JUMP_W) {
      this.restart(this.o.settleS);
    }
    this.lastTarget = i.targetW;

    if (i.pedalW == null) {
      // Un corte breve no cambia la dureza; si dura, manda el rodillo sin
      // corregir. Lo aprendido se guarda para cuando vuelvan los pedales.
      if (i.riding) this.lostFor += dtS;
      this.restart(this.o.settleS);
      return this.lostFor < this.o.holdS ? this.command(i.targetW) : Math.round(i.targetW);
    }
    if (this.lostFor > 0) {
      this.lostFor = 0;
      this.restart(this.o.settleS);
    }

    if (!this.steady(i)) this.restart(this.o.settleS);
    else if (this.settleLeft > 0) this.settleLeft -= dtS;
    else {
      this.sumPedal += i.pedalW * dtS;
      this.sumTarget += i.targetW * dtS;
      this.time += dtS;
      if (this.time >= this.o.windowS) this.correct();
    }
    return this.command(i.targetW);
  }

  /**
   * ¿Sirve este instante para comparar? Hay que pedalear con normalidad y el
   * rodillo tiene que estar dando lo que se le pidió. Si no, al que se hunde
   * en un bloque duro le iría subiendo la resistencia.
   */
  private steady(i: ErgPowerMatchInput): boolean {
    if (!i.riding || i.targetW <= 0 || (i.pedalW ?? 0) <= 0) return false;
    if (i.cadenceRpm != null && i.cadenceRpm < this.o.minCadenceRpm) return false;
    const cmd = this.command(i.targetW);
    return i.trainerW == null || Math.abs(i.trainerW - cmd) <= Math.max(15, cmd * 0.15);
  }

  private correct(): void {
    const ratio = this.sumTarget / this.sumPedal;
    if (Math.abs(ratio - 1) <= this.o.tolerance) {
      this.restart(0);
      return;
    }
    const step = clamp(ratio, 1 - this.o.maxStep, 1 + this.o.maxStep);
    this.factor = clamp(this.factor * step, this.o.minFactor, this.o.maxFactor);
    this.restart(this.o.settleS);
  }

  private command(targetW: number): number {
    return Math.round(targetW * this.factor);
  }
}

const clamp = (x: number, lo: number, hi: number) => Math.min(hi, Math.max(lo, x));
