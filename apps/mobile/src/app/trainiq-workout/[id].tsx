import { router, Stack, useLocalSearchParams } from 'expo-router';
import { useSQLiteContext } from 'expo-sqlite';
import { useCallback, useEffect, useRef, useState } from 'react';
import { ActivityIndicator, StyleSheet, Text, View } from 'react-native';
import { Button } from '../../components/Button';
import { saveWorkout } from '../../db/workouts';
import { connectTrainiq, isTrainiqConnected, trainiqWorkout, trainiqWorkoutId, TrainiqError } from '../../services/trainiq';
import { useAccount } from '../../state/account';
import { colors } from '../../theme';

type Phase = { kind: 'loading' } | { kind: 'connect' } | { kind: 'error'; message: string; retry: boolean };

/**
 * `mapride://trainiq-workout/<id>`: abre un entreno de Trainiq (botón «Abrir en MapRide» de
 * Trainiq o su QR). Espera a que haya sesión en MapRide, conecta Trainiq si hace falta, lo
 * guarda en la biblioteca (como desde Entrena → Trainiq) y abre su pantalla.
 */
export default function OpenTrainiqWorkout() {
  const { id } = useLocalSearchParams<{ id: string }>();
  const db = useSQLiteContext();
  const status = useAccount((s) => s.status);
  const restoring = useAccount((s) => s.restoring);
  const [phase, setPhase] = useState<Phase>({ kind: 'loading' });
  const started = useRef(false);

  const load = useCallback(async () => {
    setPhase({ kind: 'loading' });
    try {
      if (!(await isTrainiqConnected())) return setPhase({ kind: 'connect' });
      const t = await trainiqWorkout(String(id));
      const localId = trainiqWorkoutId(t.id);
      await saveWorkout(db, { ...t.workout, name: t.title || t.workout.name, author: 'Trainiq', id: localId, origin: 'imported', category: 'trainiq' });
      // Debajo, Entrena: al volver desde el entreno no se sale de la app.
      router.replace('/entrena');
      router.push({ pathname: '/workout/[id]', params: { id: localId } });
    } catch (e) {
      if (e instanceof TrainiqError && e.code === 'not_connected') return setPhase({ kind: 'connect' });
      const message =
        e instanceof TrainiqError && e.code === 'not_found'
          ? 'Ese entreno ya no está en Trainiq o no es de bici con estructura.'
          : e instanceof Error
            ? e.message
            : String(e);
      setPhase({ kind: 'error', message, retry: !(e instanceof TrainiqError && e.code === 'not_found') });
    }
  }, [db, id]);

  // Con la sesión de MapRide lista (la puerta de entrada va por encima hasta entonces).
  useEffect(() => {
    if (status !== 'active' || restoring || started.current) return;
    started.current = true;
    void load();
  }, [status, restoring, load]);

  const connect = async () => {
    try {
      await connectTrainiq();
      await load();
    } catch (e) {
      if (e instanceof TrainiqError && e.code === 'cancelled') return setPhase({ kind: 'connect' });
      setPhase({ kind: 'error', message: e instanceof Error ? e.message : String(e), retry: true });
    }
  };

  return (
    <View style={styles.screen}>
      <Stack.Screen options={{ title: 'Entreno de Trainiq' }} />
      <View style={styles.card}>
        {phase.kind === 'loading' ? (
          <>
            <ActivityIndicator color={colors.accent} />
            <Text style={styles.title}>Abriendo el entreno de Trainiq…</Text>
          </>
        ) : phase.kind === 'connect' ? (
          <>
            <Text style={styles.title}>Conecta Trainiq</Text>
            <Text style={styles.dim}>
              Para abrir el entreno, MapRide necesita permiso para leer tus entrenos de bici de Trainiq. Se abre Trainiq, pulsas
              «Permitir» y vuelves aquí con el entreno abierto.
            </Text>
            <Button title="Conectar con Trainiq" onPress={() => void connect()} />
            <Button title="Ahora no" variant="secondary" onPress={() => router.replace('/entrena')} />
          </>
        ) : (
          <>
            <Text style={styles.title}>No se ha podido abrir</Text>
            <Text style={styles.dim}>{phase.message}</Text>
            {phase.retry && <Button title="Reintentar" onPress={() => void load()} />}
            <Button title="Ir a Entrena" variant="secondary" onPress={() => router.replace('/entrena')} />
          </>
        )}
      </View>
    </View>
  );
}

const styles = StyleSheet.create({
  screen: { flex: 1, backgroundColor: colors.bg, alignItems: 'center', justifyContent: 'center', padding: 24 },
  card: { width: '100%', maxWidth: 460, gap: 14, padding: 22, borderRadius: 16, backgroundColor: colors.surface, borderWidth: 1, borderColor: colors.border, alignItems: 'stretch' },
  title: { color: colors.text, fontSize: 20, fontWeight: '700', textAlign: 'center' },
  dim: { color: colors.textDim, fontSize: 15, lineHeight: 21, textAlign: 'center' },
});
