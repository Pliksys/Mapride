import { describe, expect, it } from 'vitest';
import { nextUploadRetryAt } from '../src';

const MIN = 60_000;
const wait = (code: string, attempts: number) => {
  const at = nextUploadRetryAt(code, attempts, 1000);
  return at == null ? null : (at - 1000) / MIN;
};

describe('reintentos de subida a Garmin', () => {
  it('espera cada vez más, hasta un máximo de 6 h', () => {
    expect([1, 2, 3, 4, 5, 6, 7, 50].map((n) => wait('garmin_unavailable', n))).toEqual([2, 5, 15, 60, 180, 360, 360, 360]);
    expect(wait('timeout', 2)).toBe(5);
    expect(wait('http_503', 3)).toBe(15);
  });

  it('sin conexión no alarga la espera', () => {
    expect(wait('network', 1)).toBe(2);
    expect(wait('network', 40)).toBe(2);
  });

  it('con la sesión de Garmin caducada sigue pendiente', () => {
    expect(wait('garmin_reauth', 10)).toBe(360);
    expect(wait('garmin_not_connected', 1)).toBe(2);
  });

  it('deja de insistir si el archivo no vale o Garmin lo rechaza 5 veces', () => {
    expect(wait('bad_fit', 1)).toBeNull();
    expect(wait('unknown', 1)).toBeNull();
    expect(wait('garmin_upload_failed', 4)).toBe(60);
    expect(wait('garmin_upload_failed', 5)).toBeNull();
  });
});
