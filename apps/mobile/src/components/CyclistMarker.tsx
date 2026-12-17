import { useEffect, useMemo, useRef, useState } from 'react';
import { StyleSheet, View } from 'react-native';
import { SvgXml } from 'react-native-svg';
import { ART_H, ART_W, bikeLayer, bodyLayer, CONTACT_Y, legsLayer, SWAY_PIVOT } from './cyclist/art';

/** Fotogramas de piernas por vuelta de biela. */
const FRAMES = 16;
/** Balanceo máximo del cuerpo al pedalear (grados). */
const SWAY_DEG = 1.4;

const DEFAULT_HELMET = '#04c8f8';
const DEFAULT_SKIN = '#e8b28b';

/**
 * Ciclista visto desde atrás (la cámara le sigue), apoyado sobre la ruta. Las
 * piernas pedalean al ritmo de la cadencia real y el cuerpo se balancea un
 * poco; con cadencia 0 se queda quieto. Colores de Personalización.
 */
export function CyclistMarker({
  x,
  y,
  cadenceRpm,
  color,
  helmet = DEFAULT_HELMET,
  skin = DEFAULT_SKIN,
  height = 112,
}: {
  x: number;
  y: number;
  cadenceRpm: number | null;
  /** Color del maillot. */
  color: string;
  helmet?: string;
  skin?: string;
  /** Alto en pantalla (pt). */
  height?: number;
}) {
  const layers = useMemo(() => {
    const c = { jersey: color, helmet, skin };
    return {
      bike: bikeLayer(),
      body: bodyLayer(c),
      legs: Array.from({ length: FRAMES }, (_, i) => legsLayer((i / FRAMES) * 2 * Math.PI, c)),
    };
  }, [color, helmet, skin]);

  const [frame, setFrame] = useState(0);
  const cadRef = useRef(cadenceRpm ?? 0);
  cadRef.current = cadenceRpm ?? 0;

  useEffect(() => {
    let raf = 0;
    let last = Date.now();
    let ph = 0;
    const loop = () => {
      const now = Date.now();
      const dt = (now - last) / 1000;
      last = now;
      ph = (ph + dt * (cadRef.current / 60)) % 1;
      // Solo cambia de estado al pasar de fotograma (como mucho ~25 veces por segundo).
      setFrame(Math.floor(ph * FRAMES) % FRAMES);
      raf = requestAnimationFrame(loop);
    };
    raf = requestAnimationFrame(loop);
    return () => cancelAnimationFrame(raf);
  }, []);

  const H = height;
  const W = (H * ART_W) / ART_H;
  const k = H / ART_H;
  const sway = SWAY_DEG * Math.sin((frame / FRAMES) * 2 * Math.PI);

  return (
    <View pointerEvents="none" style={[styles.wrap, { left: x - W / 2, top: y - H * CONTACT_Y, width: W, height: H }]}>
      <SvgXml xml={layers.bike} width={W} height={H} style={StyleSheet.absoluteFill} />
      <SvgXml xml={layers.legs[frame]!} width={W} height={H} style={StyleSheet.absoluteFill} />
      <View
        style={[
          StyleSheet.absoluteFill,
          { transform: [{ rotate: `${sway.toFixed(2)}deg` }], transformOrigin: [SWAY_PIVOT.x * k, SWAY_PIVOT.y * k, 0] },
        ]}
      >
        <SvgXml xml={layers.body} width={W} height={H} />
      </View>
    </View>
  );
}

const styles = StyleSheet.create({
  wrap: { position: 'absolute' },
});
