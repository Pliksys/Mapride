# Boceto del mapa: Coll de Rates

Boceto aprobado para construir el paisaje del «Mundo 3D» en Unity. El trazado, las pendientes y el
relieve son reales; el decorado es inventado. `boceto.png` no lleva el ciclista.

| Zona | Km | Qué hay |
| --- | --- | --- |
| 1. El pueblo | 0,00-0,35 | Casas de 2-3 plantas en blanco, crema, ocre y teja, contraventanas azules y verdes, balcones con flores, banderines, farolas, aceras, iglesia con torre y cúpula azul |
| 2. Los bancales | 0,35-1,60 | Bancales de 2,6 m con muro de piedra seca; parcelas de almendros en flor, naranjos y olivos en filas |
| 3. Las curvas | 1,60-3,50 | Pinos de copa plana, cipreses, matorral, pretiles de piedra con remate claro en el lado del valle; rampas de más del 9 % |
| 4. La cornisa | 3,50-6,00 | Talud de roca caliza por bloques a un lado; pretil, valle y mar al otro |
| 5. El alto | 6,00-6,28 | Arco rojo «COLL DE RATES», cartel marrón, banderas, bar con terraza y sombrillas |

- **Carretera:** 6,2 m de ancho, bordes y eje discontinuo (4 m sí, 4 m no) en blanco, arcén de tierra de 0,55 m,
  hitos blancos y rojos cada 50 m y carteles de km y pendiente que falta.
- **Estilo:** colores planos con sombra en 2-3 tonos, sombra azulada, contorno fino y oscuro que se
  desvanece con la distancia (unos 160 m), bruma azulada y cúmulos grandes.
- **Colores:** constantes en `mapa.cpp` (bloque `switch(p.m)`).

## Generarlo

```bash
python3 relieve.py && python3 carteles.py
g++ -O3 -ffast-math -march=native -pthread mapa.cpp -o mapa
python3 lamina.py
```

Relieve: Terrain Tiles (Mapzen / AWS Open Data). Ruta: BRouter, © colaboradores de OpenStreetMap; es aproximada.
