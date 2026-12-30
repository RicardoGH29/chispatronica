# Racha de propósitos de Año Nuevo 🟩🟥

La mayoría de los propósitos se muere en enero. Este tablero le pone un jefe al tuyo: una tira de **31 LEDs** (uno por día del mes), un **botón** y un **ESP32**.

- Picas el botón el día que cumpliste (gym, leer, no refresco, lo que sea) → ese LED se pone **verde**.
- Si un día pasó y no picaste → se queda **rojo**. Sin perdón.
- El LED de hoy parpadea **amarillo**; después de las 9 de la noche parpadea **rojo** y te pita cada media hora para que no se te olvide.
- ¿Te equivocaste? Vuelve a picar y se desmarca.
- La hora la saca de internet (NTP) y los días se guardan en la memoria del ESP32: si se va la luz no pierdes tu racha. Cada mes empieza en blanco.

Video: TikTok y YouTube de [@chispatronica](https://youtube.com/@chispatronica), diciembre de 2026.

## Conexiones

| Pieza | Pin | ESP32 |
|---|---|---|
| Tira WS2812B (31 LEDs) | DIN | GPIO 13 |
| Tira WS2812B | 5V | VIN (5 V del USB) |
| Tira WS2812B | GND | GND |
| Botón | una pata | GPIO 14 |
| Botón | otra pata | GND |
| Buzzer **pasivo** (opcional) | + | GPIO 25 |
| Buzzer pasivo | − | GND |

El botón no necesita resistencia: el código usa la interna del ESP32 (`INPUT_PULLUP`). Con `BRILLO = 40` la tira gasta poquito y aguanta bien con el USB de la compu o un cargador de cel. Si subes mucho el brillo, alimenta la tira con un cargador de 5 V de 2 A.

## Pasos

1. En Arduino IDE instala el paquete **esp32 de Espressif** (Gestor de tarjetas) y la librería **Adafruit NeoPixel** (Gestor de librerías).
2. Abre `racha-propositos.ino` y cambia `TU_WIFI` y `TU_CLAVE` por los de tu casa (sólo wifi de 2.4 GHz).
3. Súbelo. Mientras conecta verás una lucecita azul corriendo; luego aparecen los días del mes.
4. Pega la tira en un marco o en la pared junto a la puerta, y a picar.

## Ajustes

| Variable | Qué hace |
|---|---|
| `HORA_REGANO` | A partir de qué hora te regaña si no has picado (21 = 9 p. m.) |
| `BRILLO` | 0 a 255 |
| `CON_BOCINA` | `false` si no quieres que te pite |
| `ZONA_HORARIA` | `CST6` para el centro de México; Quintana Roo `EST5`, Sonora `MST7`, Tijuana `PST8PDT,M3.2.0,M11.1.0` |

## Pruébalo sin armar nada (simulador)

En [`simulacion/`](simulacion/) está la versión para [Wokwi](https://wokwi.com), un simulador gratis de ESP32 en el navegador: abre un proyecto nuevo de ESP32 y pega `sketch.ino`, `diagram.json` y `libraries.txt`. Ya trae el wifi `Wokwi-GUEST`. Pícale al botón verde y mira cómo se marca el día de hoy.

## Licencia

MIT. Úsalo, cámbialo y presúmelo. Si tu racha llega a 31, etiquétame 😎
