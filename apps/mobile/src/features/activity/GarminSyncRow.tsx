import { router } from 'expo-router';
import { useSQLiteContext } from 'expo-sqlite';
import { useCallback, useEffect, useRef, useState } from 'react';
import { ActivityIndicator, StyleSheet, Text, View } from 'react-native';
import { Button } from '../../components/Button';
import { getBackendToken } from '../../services/backend';
import { getGarminSync, uploadActivityToGarmin, useGarminUploads, type GarminSync } from '../../services/garmin-sync';
import { useAccount } from '../../state/account';
import { useSettings } from '../../state/settings';
import { colors } from '../../theme';

const dateFmt = new Intl.DateTimeFormat('es-ES', { dateStyle: 'short', timeStyle: 'short' });

/**
 * Estado de la actividad en Garmin Connect y botón para subirla. Con `auto`
 * (recién guardada) la sube sola si está activada la subida automática; si falla,
 * se reintenta en segundo plano (ver `retryGarminUploads`). Después la copia al
 * servidor de MapRide, también si la subida a Garmin falla o está desactivada.
 */
export function GarminSyncRow({ activityId, auto }: { activityId: string; auto?: boolean }) {
  const db = useSQLiteContext();
  const { backendUrl, garminAutoUpload, ftpW } = useSettings((s) => s.settings);
  const [sync, setSync] = useState<GarminSync | null>(null);
  const [configured, setConfigured] = useState(false);
  const [busy, setBusy] = useState(false);
  const autoDone = useRef(false);
  const version = useGarminUploads((s) => s.version);

  const upload = useCallback(async () => {
    setBusy(true);
    try {
      await uploadActivityToGarmin(db, backendUrl, activityId, ftpW);
    } catch {
      // El motivo queda guardado en la actividad.
    } finally {
      setSync(await getGarminSync(db, activityId));
      setBusy(false);
      // Copia al servidor sin esperar a la próxima sincronización periódica. Va
      // después de Garmin para subir la actividad una sola vez, ya con su estado.
      void useAccount.getState().sync(db);
    }
  }, [db, backendUrl, activityId, ftpW]);

  useEffect(() => {
    void (async () => {
      const [s, token] = await Promise.all([getGarminSync(db, activityId), getBackendToken()]);
      setSync(s);
      const ok = !!backendUrl && !!token;
      setConfigured(ok);
      if (auto && ok && !autoDone.current) {
        autoDone.current = true;
        if (garminAutoUpload && !s.status) void upload();
        else void useAccount.getState().sync(db);
      }
    })();
  }, [db, activityId, backendUrl, auto, garminAutoUpload, upload, version]);

  if (!configured) {
    return (
      <View style={styles.box}>
        <Text style={styles.dim}>Inicia sesión y conecta Garmin Connect para subir tus actividades automáticamente.</Text>
        <Button title="Configurar Garmin" variant="secondary" compact onPress={() => router.push('/garmin')} />
      </View>
    );
  }
  const done = sync?.status === 'uploaded' || sync?.status === 'duplicate';
  return (
    <View style={styles.box}>
      {busy ? (
        <View style={styles.row}>
          <ActivityIndicator color={colors.accent} />
          <Text style={styles.text}>Subiendo a Garmin Connect…</Text>
        </View>
      ) : done ? (
        <Text style={styles.ok}>
          ✓ En Garmin Connect{sync?.syncedAt ? ` · ${dateFmt.format(new Date(sync.syncedAt))}` : ''}
        </Text>
      ) : (
        <>
          {sync?.status === 'error' && <Text style={styles.error}>No se pudo subir: {sync.error}</Text>}
          {sync?.queued && garminAutoUpload && <Text style={styles.dim}>Se volverá a intentar sola con la app abierta.</Text>}
          <Button title={sync?.status === 'error' ? 'Reintentar ahora' : 'Subir a Garmin Connect'} variant="cta" compact onPress={() => void upload()} />
        </>
      )}
    </View>
  );
}

const styles = StyleSheet.create({
  box: { backgroundColor: colors.surface, borderRadius: 12, padding: 12, gap: 8 },
  row: { flexDirection: 'row', alignItems: 'center', gap: 10 },
  text: { color: colors.text, fontWeight: '600' },
  ok: { color: colors.ok, fontWeight: '800' },
  error: { color: colors.danger, fontWeight: '600' },
  dim: { color: colors.textDim },
});
