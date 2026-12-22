import type { SQLiteDatabase } from 'expo-sqlite';
import { encodeActivityFit, nextUploadRetryAt } from '@mapride/core';
import { create } from 'zustand';
import { getActivity } from '../db/activities';
import { backend, backendConfig, BackendError } from './backend';

/**
 * Subida de actividades a Garmin Connect, con cola de reintentos.
 *
 * `garmin_queue` guarda las subidas sin terminar de este móvil. No se copia al
 * servidor: solo reintenta el móvil que la empezó. La actividad entra en la cola
 * antes de subirla, así que también se recupera si la app se cierra a medias.
 */

export type GarminSyncStatus = 'uploaded' | 'duplicate' | 'error';

export interface GarminSync {
  status: GarminSyncStatus | null;
  activityId: string | null;
  syncedAt: number | null;
  error: string | null;
  /** Está en la cola: se volverá a intentar sola. */
  queued: boolean;
}

/** Sube cada vez que cambia el estado de alguna subida (las pantallas recargan). */
export const useGarminUploads = create<{ version: number }>(() => ({ version: 0 }));
const notify = () => useGarminUploads.setState((s) => ({ version: s.version + 1 }));

export async function getGarminSync(db: SQLiteDatabase, activityId: string): Promise<GarminSync> {
  const r = await db.getFirstAsync<{
    garmin_status: string | null;
    garmin_activity_id: string | null;
    garmin_synced_at: number | null;
    garmin_error: string | null;
    queued: number;
  }>(
    `SELECT garmin_status, garmin_activity_id, garmin_synced_at, garmin_error,
       EXISTS (SELECT 1 FROM garmin_queue q WHERE q.activity_id = activities.id) AS queued
     FROM activities WHERE id = ?`,
    activityId,
  );
  return {
    status: (r?.garmin_status as GarminSyncStatus | null) ?? null,
    activityId: r?.garmin_activity_id ?? null,
    syncedAt: r?.garmin_synced_at ?? null,
    error: r?.garmin_error ?? null,
    queued: r?.queued === 1,
  };
}

async function setSync(db: SQLiteDatabase, id: string, s: Pick<GarminSync, 'status' | 'activityId' | 'error'>): Promise<void> {
  // Si se repite el mismo error no se toca la fila: cada cambio vuelve a copiar
  // la actividad entera al servidor.
  await db.runAsync(
    `UPDATE activities SET garmin_status = ?1, garmin_activity_id = ?2, garmin_synced_at = ?3, garmin_error = ?4
     WHERE id = ?5 AND NOT (?1 = 'error' AND garmin_status IS ?1 AND garmin_error IS ?4)`,
    s.status,
    s.activityId,
    Date.now(),
    s.error,
    id,
  );
}

const dequeue = (db: SQLiteDatabase, id: string) => db.runAsync('DELETE FROM garmin_queue WHERE activity_id = ?', id);

/** Subidas en marcha: el botón y la cola no suben a la vez la misma actividad. */
const inFlight = new Map<string, Promise<void>>();

/**
 * Sube una actividad guardada a Garmin Connect a través del backend. El id de la
 * actividad sirve de identificador externo: subirla dos veces no la duplica.
 * Si falla, se queda en la cola (salvo que no sirva de nada repetirlo).
 */
export function uploadActivityToGarmin(db: SQLiteDatabase, backendUrl: string, activityId: string, ftpW: number): Promise<void> {
  let p = inFlight.get(activityId);
  if (!p) {
    p = upload(db, backendUrl, activityId, ftpW).finally(() => {
      inFlight.delete(activityId);
      notify();
    });
    inFlight.set(activityId, p);
  }
  return p;
}

async function upload(db: SQLiteDatabase, backendUrl: string, activityId: string, ftpW: number): Promise<void> {
  await db.runAsync('INSERT OR IGNORE INTO garmin_queue (activity_id, attempts, next_at) VALUES (?, 0, ?)', activityId, Date.now());
  try {
    const cfg = await backendConfig(backendUrl);
    if (!cfg) throw new BackendError('Inicia sesión en Perfil → Cuenta y Garmin.', 'not_configured');
    const a = await getActivity(db, activityId);
    if (!a) throw new BackendError('Actividad no encontrada', 'not_found');
    const bytes = encodeActivityFit({ samples: a.samples, includePosition: a.routeId != null, ftpW });
    const r = await backend.uploadActivity(cfg, bytes, activityId);
    await setSync(db, activityId, { status: r.status, activityId: r.garminActivityId != null ? String(r.garminActivityId) : null, error: null });
    await dequeue(db, activityId);
  } catch (e) {
    await setSync(db, activityId, { status: 'error', activityId: null, error: e instanceof Error ? e.message : String(e) });
    const q = await db.getFirstAsync<{ attempts: number }>('SELECT attempts FROM garmin_queue WHERE activity_id = ?', activityId);
    const attempts = (q?.attempts ?? 0) + 1;
    const nextAt = nextUploadRetryAt(e instanceof BackendError ? e.code : 'unknown', attempts, Date.now());
    if (nextAt == null) await dequeue(db, activityId);
    else await db.runAsync('UPDATE garmin_queue SET attempts = ?, next_at = ? WHERE activity_id = ?', attempts, nextAt, activityId);
    throw e;
  }
}

/** Actividades a la espera de subirse a Garmin. */
export async function garminQueueCount(db: SQLiteDatabase): Promise<number> {
  const r = await db.getFirstAsync<{ n: number }>('SELECT COUNT(*) AS n FROM garmin_queue');
  return r?.n ?? 0;
}

let retrying = false;

/**
 * Reintenta, de una en una, las subidas pendientes a las que ya les toca. Con
 * `now` (al volver a conectar Garmin) no espera a que les toque.
 */
export async function retryGarminUploads(db: SQLiteDatabase, backendUrl: string, ftpW: number, opts: { now?: boolean } = {}): Promise<void> {
  if (retrying) return;
  retrying = true;
  try {
    // Borradas, o ya subidas desde otro dispositivo.
    await db.runAsync(
      "DELETE FROM garmin_queue WHERE activity_id NOT IN (SELECT id FROM activities WHERE garmin_status IS NULL OR garmin_status = 'error')",
    );
    const due = await db.getAllAsync<{ activity_id: string }>(
      'SELECT activity_id FROM garmin_queue WHERE next_at <= ? ORDER BY next_at',
      opts.now ? Number.MAX_SAFE_INTEGER : Date.now(),
    );
    for (const { activity_id } of due) {
      try {
        await uploadActivityToGarmin(db, backendUrl, activity_id, ftpW);
      } catch (e) {
        // Fallo que afectaría a todas (sin red, Garmin caído o sin sesión): se deja para luego.
        if (e instanceof BackendError && !['garmin_upload_failed', 'bad_fit', 'bad_external_id', 'not_found'].includes(e.code)) break;
      }
    }
  } finally {
    retrying = false;
  }
}
