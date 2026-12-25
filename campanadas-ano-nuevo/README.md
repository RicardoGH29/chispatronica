# Las 12 campanadas a la hora exacta 🍇🔔

Este año tus 12 uvas no dependen de la tele atrasada: un **ESP32** pide la hora a internet (NTP), pita los últimos 10 segundos del año y a las **00:00:00** toca **12 campanadas**, una cada 3 segundos (una uva por campanada).

Video: TikTok y YouTube de [@chispatronica](https://youtube.com/@chispatronica), diciembre de 2026.

## Cómo funciona

- **NTP** (Network Time Protocol): el ESP32 se conecta a tu wifi y le pide la hora a `pool.ntp.org` y `time.google.com`, servidores que la toman de relojes atómicos y GPS. Por internet llega con un error típico de unos milisegundos, mucho menos que la tele (la señal digital va ~1 s atrás, el cable ~5 s y el streaming de 10 a 45 s).
- La función `esperarHasta()` revisa el reloj cada 5 ms, así cada bip y cada campanada sale justo al empezar su segundo.
- Bips en 23:59:50 … 23:59:59, campanadas desde las 00:00:00 y una fanfarria al final.
- El LED azul de la placa parpadea con cada sonido.

## Conexiones

| Pieza | Pin | ESP32 |
|---|---|---|
| Buzzer **pasivo** | + (o S) | GPIO 25 |
| Buzzer pasivo | − | GND |

Tiene que ser **pasivo** (el que no suena solo al darle 5 V), porque el ESP32 le manda la nota con `tone()`. ¿Quieres que suene más fuerte? Usa una bocinita de 8 Ω con un transistor 2N2222: base al GPIO 25 con una resistencia de 1 kΩ, emisor a GND y la bocina entre el colector y 5 V (VIN).

## Pasos

1. En Arduino IDE instala el paquete **esp32 de Espressif** (Gestor de tarjetas). No ocupa librerías extra.
2. Abre `campanadas-ano-nuevo.ino` y cambia `TU_WIFI` y `TU_CLAVE` por los de tu casa (sólo wifi de 2.4 GHz).
3. Déjalo en `MODO_PRUEBA = true` la primera vez: finge que la medianoche llega 25 s después de prender, para que escuches todo sin esperar al 31.
4. Cuando te guste, cambia a `MODO_PRUEBA = false`, vuelve a subirlo y conéctalo a un cargador de cel antes de la cena.
5. Abre el Monitor Serie a 115200 para ver cuánto falta.

## La zona horaria (el error más común)

El servidor NTP manda la hora en UTC. Si no le pones zona, en el centro de México las campanadas suenan **a las 6 de la tarde**. Por eso el código usa `CST6` (UTC−6, sin horario de verano desde 2022). Si vives en otra zona:

| Dónde | Valor |
|---|---|
| Centro (CDMX, Puebla, Guadalajara, Monterrey) | `CST6` |
| Quintana Roo | `EST5` |
| Sonora | `MST7` |
| Baja California (Tijuana) | `PST8PDT,M3.2.0,M11.1.0` |

## Pruébalo sin armar nada (simulador)

En la carpeta [`simulacion/`](simulacion/) está la versión para [Wokwi](https://wokwi.com), un simulador gratis de ESP32 en el navegador: abre un proyecto nuevo de ESP32 y pega `sketch.ino` y `diagram.json`. Ya trae el wifi `Wokwi-GUEST` y el modo prueba, así que en 25 segundos escuchas la cuenta regresiva y las campanadas.

## Ajustes

- `SEG_ENTRE_CAMPANADAS`: si en tu casa las uvas van más rápido (o más lento), cámbialo.
- Las notas de la campana están en `campanada()` y la fanfarria en `fiesta()`.
