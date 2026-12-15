# Termómetro para la pierna de Nochebuena 🔥🍖

Deja de abrir el horno a cada rato: una sonda con **termopar tipo K** mide la temperatura por dentro de la carne, un **MAX6675** la convierte en grados y un **ESP32** te manda un **Telegram** cuando ya quedó.

Video: [YouTube Shorts](https://youtube.com/@chispatronica) · [TikTok](https://www.tiktok.com/@chispatronica)

## ¿A cuántos grados está?

Mide en la parte más gruesa, sin tocar el hueso (el hueso calienta distinto y engaña). Temperaturas mínimas seguras del USDA/FSIS:

| Qué | Por dentro |
|---|---|
| Cerdo en pieza (pierna, lomo) | **63 °C** y 3 minutos de reposo |
| Pavo y pollo | **74 °C** |

Cámbialo en `META` dentro del código.

## Piezas

Ver [piezas.md](piezas.md) (con links).

| Pieza | Para qué |
|---|---|
| ESP32 DevKit (38 o 30 pines) | El cerebro: wifi y Telegram |
| Módulo MAX6675 | Convierte los microvolts del termopar en grados |
| Sonda termopar tipo K de acero inoxidable, **con cable de malla o fibra de vidrio** que aguante el horno | Va dentro de la carne |
| 5 cables dupont hembra-hembra | Conexiones |
| Cable USB y cargador de 5 V | Alimentación |

> La sonda de tornillo que viene con el kit del MAX6675 **no** sirve para carne: usa una sonda de acero para horno o de aguja para alimentos. Y que el cable aguante el horno: los de plástico se derriten.

## Conexiones

| MAX6675 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SCK | GPIO 18 |
| CS | GPIO 5 |
| SO | GPIO 19 |

La sonda se atornilla a las terminales **+** y **−** del módulo. Si al calentarla la temperatura baja, están al revés: voltéalas.

**Al horno sólo entra la sonda.** El ESP32 y el MAX6675 se quedan afuera, lejos del calor; el cable sale por la orilla de la puerta.

## Tu bot de Telegram (5 minutos)

1. En Telegram busca **@BotFather**, mándale `/newbot` y sigue los pasos. Te da un **token**.
2. Abre el chat con tu bot nuevo y mándale cualquier mensaje (si no, no te puede escribir).
3. Busca **@userinfobot** y mándale algo: te responde tu **chat id**.
4. Pon el token y el chat id en el código.

No compartas tu token: quien lo tenga puede mandar mensajes como tu bot.

## Cómo cargarlo

1. Instala el [IDE de Arduino](https://www.arduino.cc/en/software).
2. En **Preferencias → URLs adicionales de tarjetas**, agrega
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   y luego instala **esp32** (de Espressif) en el Gestor de tarjetas.
3. En el Administrador de librerías instala **MAX6675 library** (de Adafruit).
4. Abre `termometro-pierna.ino` y cambia `TU_WIFI`, `TU_CLAVE`, `TU_TOKEN_DEL_BOT` y `TU_CHAT_ID` (sólo wifi de 2.4 GHz).
5. Elige la tarjeta **ESP32 Dev Module**, el puerto, y dale **Subir**.
6. Abre el monitor serie a 115200: verás la temperatura cada segundo y te llegará "Termómetro listo".

## Qué tan preciso es

El MAX6675 da lecturas de 0.25 °C en 0.25 °C, pero su exactitud es de unos ±2 a 3 °C (hoja de datos de Analog Devices). Antes de la cena, pruébalo:

- **Agua con hielo** (bien revuelta): debe marcar cerca de 0 °C.
- **Agua hirviendo:** cerca de 100 °C a nivel del mar; en la CDMX, unos 93 °C por la altura.

Si se va unos grados, súbele esos grados a `META`. Y si tienes un termómetro de cocina, compáralos la primera vez.

## Pruébalo sin armar nada (simulador)

En [`simulacion/`](simulacion/) está la versión para [Wokwi](https://wokwi.com), un simulador gratis de ESP32 en el navegador. Wokwi no trae MAX6675, así que la temperatura sale de una **perilla** (0 a 100 °C): abre un proyecto nuevo de ESP32, pega `sketch.ino` y `diagram.json`, dale play y gira la perilla. Los avisos salen en el monitor serie (o en tu Telegram si le pones tu token).

![Simulación en Wokwi](simulacion/captura-wokwi.png)

## Si algo falla

- **"Sonda desconectada":** revisa que la sonda esté bien atornillada al módulo.
- **Marca al revés (baja cuando calientas):** voltea + y − de la sonda.
- **Brinca mucho:** aleja los cables del termopar de los del cargador; el código ya promedia 5 lecturas.
- **No llega el Telegram:** ¿le mandaste un mensaje primero a tu bot? ¿el chat id es el tuyo? El código usa `setInsecure()` para no lidiar con certificados: es lo más sencillo, pero no verifica que del otro lado sea Telegram.

Licencia MIT. Hecho por [@chispatronica](https://www.tiktok.com/@chispatronica).
