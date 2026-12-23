# Boceto del ciclista cartoon

Boceto de las variantes A (suave, la elegida) y B (marcada) del ciclista del mundo 3D.
Diseño propio, sin recursos externos.

- `boceto.png`: lámina con las dos variantes de perfil, por detrás y por delante.
- `ciclista.cpp`: define el ciclista con funciones de distancia (metros; x adelante, y
  arriba, z a la derecha). Las medidas de A están en `S` (primera opción) y `setup()`.
- `lamina.py`: genera la lámina (necesita Pillow).

```bash
g++ -O3 -ffast-math -march=native -pthread ciclista.cpp -o ciclista && python3 lamina.py
```
