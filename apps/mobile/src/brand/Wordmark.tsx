import { StyleSheet, Text } from 'react-native';
import { colors } from '../theme';

/** Letras "MapRide": "Map" en cian y "Ride" en verde, en cursiva gruesa (como el logo). */
export function Wordmark({ size = 32 }: { size?: number }) {
  return (
    <Text style={[styles.text, { fontSize: size, letterSpacing: -size * 0.03 }]} accessibilityRole="header">
      Map<Text style={styles.ride}>Ride</Text>
    </Text>
  );
}

const styles = StyleSheet.create({
  text: { color: colors.accent, fontWeight: '900', fontStyle: 'italic' },
  ride: { color: colors.cta },
});
