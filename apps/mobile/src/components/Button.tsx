import { LinearGradient } from 'expo-linear-gradient';
import { Pressable, StyleSheet, Text, type StyleProp, type ViewStyle } from 'react-native';
import { brandGradient, colors } from '../theme';

interface Props {
  title: string;
  onPress: () => void;
  variant?: 'primary' | 'secondary' | 'danger' | 'ghost' | 'cta';
  disabled?: boolean;
  style?: StyleProp<ViewStyle>;
  compact?: boolean;
}

export function Button({ title, onPress, variant = 'primary', disabled, style, compact }: Props) {
  return (
    <Pressable
      onPress={onPress}
      disabled={disabled}
      hitSlop={6}
      style={({ pressed }) => [
        styles.base,
        compact && styles.compact,
        styles[variant],
        pressed && styles.pressed,
        disabled && styles.disabled,
        style,
      ]}
    >
      {variant === 'cta' && (
        <LinearGradient colors={brandGradient} start={{ x: 0, y: 0.5 }} end={{ x: 1, y: 0.5 }} style={StyleSheet.absoluteFill} />
      )}
      <Text
        style={[
          styles.text,
          variant === 'primary' && { color: colors.onAccent },
          variant === 'ghost' && { color: colors.text },
          variant === 'cta' && styles.ctaText,
        ]}
      >
        {title}
      </Text>
    </Pressable>
  );
}

const styles = StyleSheet.create({
  base: {
    paddingHorizontal: 18,
    paddingVertical: 12,
    borderRadius: 10,
    alignItems: 'center',
    justifyContent: 'center',
  },
  compact: { paddingHorizontal: 12, paddingVertical: 8 },
  primary: { backgroundColor: colors.accent },
  secondary: { backgroundColor: colors.surfaceAlt, borderWidth: 1, borderColor: colors.border },
  danger: { backgroundColor: colors.danger },
  ghost: { backgroundColor: 'transparent' },
  cta: { backgroundColor: colors.accent, borderRadius: 22, paddingHorizontal: 22, overflow: 'hidden' },
  ctaText: { color: colors.onAccent, fontWeight: '900', letterSpacing: 0.5, textTransform: 'uppercase' },
  pressed: { opacity: 0.7 },
  disabled: { opacity: 0.4 },
  text: { color: '#fff', fontWeight: '700', fontSize: 15 },
});
