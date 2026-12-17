import { Image } from 'react-native';

/**
 * Logo de MapRide: la ruta que dibuja «MR» con el ciclista subiendo, sobre el
 * mapa marino (el mismo que el icono de la app, `assets/icon.png`).
 */
export function Logo({ size = 64 }: { size?: number; background?: boolean }) {
  return (
    <Image
      source={require('../../assets/brand/logo.png')}
      style={{ width: size, height: size, borderRadius: size * 0.22 }}
      accessibilityLabel="MapRide"
    />
  );
}
