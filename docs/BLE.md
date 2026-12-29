# Bluetooth: rodillo, potencia y pulso

Librería: `react-native-ble-manager` (TurboModule, nueva arquitectura). La
decodificación de protocolos es TypeScript puro en `packages/core/src/devices/ble`
(con tests); la app sólo mueve bytes.

## Servicios soportados

| Servicio | UUID | Uso |
|---|---|---|
| Fitness Machine (FTMS) | `0x1826` | Rodillo: *Indoor Bike Data* `0x2AD2` (potencia, cadencia), *Control Point* `0x2AD9` (ERG `0x05`, simulación `0x11`), características `0x2ACC`, rango de potencia `0x2AD8` |
| Cycling Power | `0x1818` | Potenciómetros o rodillos sin FTMS (sólo lectura). Cadencia a partir de eventos de biela |
| Heart Rate | `0x180D` | Pulsómetros (`0x2A37`) |

## Control del rodillo

- Al conectar: lectura de características → `Request Control` → `Start`.
- Cada orden espera la indicación de respuesta (3 s). Si el rodillo contesta
  "control no permitido" (otra app tomó el control o se reinició), se vuelve a pedir el
  control y se reintenta una vez.
- `ResistanceController` (core) limita a 1 orden/s, no reenvía cambios de pendiente
  menores de 0,1 %, nunca solapa órdenes y repite el estado cada 10 s.
- Simulación: se envía `pendiente × dificultad` (por defecto 50 %), Crr del perfil y
  Cw = ½·ρ·CdA. Opción de enviar las bajadas como llano.
- Al terminar o salir de la sesión, el rodillo vuelve a pendiente 0.

## Pedales además del rodillo

Con un potenciómetro (Cycling Power) emparejado en *Dispositivos → Pedales o potenciómetro*:

- **Potencia y cadencia salen de los pedales** (`PowerSourceSelector`, core) y son las que
  se ven, se guardan y mueven al ciclista. El rodillo pone la resistencia. Si los pedales
  dejan de emitir 3 s, se usa la potencia del rodillo y sale un aviso; se vuelve a ellos
  tras 3 s estables.
- **El ERG se corrige** (`ErgPowerMatch`, core; se puede quitar en Ajustes → Rodillo). El
  rodillo frena según su propia medida: medido el 2026-12-23, un D500 a 150 W eran 175 W en
  unos Assioma. Se espera 5 s a que la orden se asiente, se promedian 8 s de pedaleo y se
  ajusta un factor sobre el objetivo (como mucho un 8 % cada vez, entre 0,70 y 1,15). No se
  aprende en pausa, por debajo de 60 rpm ni si el rodillo no está dando lo pedido.
- Si se pierden los pedales, la orden corregida se mantiene 15 s y luego vuelve al objetivo
  tal cual. Lo aprendido se recupera al volver la señal.
- En las muestras, `trainer.targetW` es lo pedido al rodillo y `trainer.powerW` lo que él
  decía, para poder comparar los dos.

## Permisos (Android)

- Android 12+: "Dispositivos cercanos" (`BLUETOOTH_SCAN` con `neverForLocation`, `BLUETOOTH_CONNECT`).
- Android ≤ 11: permiso de ubicación **y** la ubicación del sistema activada para escanear.

## Diagnóstico

1. *Dispositivos → Buscar*: el rodillo debe aparecer como "Rodillo FTMS".
2. Tras conectar se ven potencia/cadencia en vivo y las capacidades (ERG ✓ · Simulación ✓).
3. Botones de prueba: "ERG 200 W" debe endurecer el rodillo hasta mantener 200 W;
   "Pendiente 6 %" debe notarse más duro que "Pendiente 0 %".
4. Si algo falla, nRF Connect (Android) permite ver servicios y características.

## Pendiente (fase 6)

Mandos Zwift Click/Play: protocolo propio (documentado por la comunidad), se
añadirán como otro tipo de dispositivo con acciones abstractas (`ControllerAction`).
