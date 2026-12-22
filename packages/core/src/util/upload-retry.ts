/**
 * Reintentos de las subidas a Garmin que fallan: según el código del error se
 * decide si merece la pena insistir y cuándo.
 */

const MIN = 60_000;
/** Espera tras cada fallo; a partir del último, siempre la misma. */
const BACKOFF_MS = [2 * MIN, 5 * MIN, 15 * MIN, 60 * MIN, 3 * 60 * MIN, 6 * 60 * MIN];

/** Garmin rechaza el archivo: puede ser un fallo suyo pasajero, pero no se insiste sin fin. */
const MAX_REJECTED = 5;

/** Fallos que se repetirían siempre igual (archivo o actividad no válidos). */
const PERMANENT = new Set(['bad_fit', 'bad_external_id', 'not_found', 'unknown', 'http_413', 'http_422']);

/**
 * Cuándo volver a intentar una subida (ms), o null si no hay que reintentarla sola.
 *
 * @param code código del error (`BackendError.code`)
 * @param attempts intentos fallidos, contando el último
 */
export function nextUploadRetryAt(code: string, attempts: number, now: number): number | null {
  if (PERMANENT.has(code)) return null;
  if (code === 'garmin_upload_failed' && attempts >= MAX_REJECTED) return null;
  // Sin conexión no se ha molestado a nadie: se prueba en cuanto se pueda.
  if (code === 'network') return now + BACKOFF_MS[0]!;
  const i = Math.min(Math.max(attempts, 1), BACKOFF_MS.length) - 1;
  return now + BACKOFF_MS[i]!;
}
