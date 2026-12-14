# Esfera navideña con cuenta regresiva ⚡🎄

Una esfera para tu árbol que sabe cuántos días faltan para Navidad y nunca se atrasa: un **ESP32** pide la hora por internet (NTP) y la muestra en una **pantalla redonda GC9A01**.

Video: [YouTube Shorts](https://youtube.com/@chispatronica) · [TikTok](https://www.tiktok.com/@chispatronica)

## Piezas

Ver [piezas.md](piezas.md) (con links).

| Pieza | Para qué |
|---|---|
| ESP32 DevKit (38 o 30 pines) | El cerebro: wifi y la cuenta |
| Pantalla redonda GC9A01 de 1.28" (240×240, SPI) | La cara de la esfera |
| 7 cables dupont hembra-hembra | Conexiones |
| Esfera de plástico transparente para manualidades (8–10 cm) | La carcasa |
| Cable USB y cargador de 5 V | Alimentación |

## Conexiones

| Pantalla GC9A01 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SCL | GPIO 18 |
| SDA | GPIO 23 |
| CS | GPIO 5 |
| DC | GPIO 16 |
| RST | GPIO 4 |
| BLK (si tiene) | 3V3 |

La pantalla trabaja a **3.3 V**: no la conectes a 5 V.

## Cómo cargarlo

1. Instala el [IDE de Arduino](https://www.arduino.cc/en/software).
2. En **Preferencias → URLs adicionales de tarjetas**, agrega
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   y luego instala **esp32** (de Espressif) en el Gestor de tarjetas.
3. En el Administrador de librerías instala **Adafruit GC9A01A** y **Adafruit GFX Library** (si te pregunta por dependencias, acepta todas).
4. Abre `esfera-navidad.ino` y cambia `TU_WIFI` y `TU_CLAVE` por los de tu casa (sólo wifi de 2.4 GHz).
5. Elige la tarjeta **ESP32 Dev Module**, el puerto, y dale **Subir**.

## La zona horaria (el error más común)

El servidor NTP manda la hora en UTC. Si no le pones zona, en el centro de México la cuenta cambia de día a las **6 de la tarde**. Por eso el código usa `CST6` (UTC−6, sin horario de verano desde 2022). Si vives en otra zona:

| Dónde | Valor |
|---|---|
| Centro (CDMX, Puebla, Guadalajara, Monterrey) | `CST6` |
| Quintana Roo | `EST5` |
| Sonora | `MST7` |
| Baja California (Tijuana) | `PST8PDT,M3.2.0,M11.1.0` |

## Pruébalo sin armar nada (simulador)

En la carpeta [`simulacion/`](simulacion/) está la versión para [Wokwi](https://wokwi.com), un simulador gratis de ESP32 en el navegador: abre un proyecto nuevo de ESP32 y pega `sketch.ino`, `diagram.json` y `libraries.txt`. Usa la pantalla ILI9341 que trae Wokwi (240×320) en lugar de la redonda, pero el dibujo, el wifi, la hora y la cuenta son el mismo código.

![Simulación en Wokwi](simulacion/captura-wokwi.png)

## Si algo falla

- **Pantalla negra:** revisa VCC a 3V3, GND, y que BLK tenga 3.3 V. Algunos módulos no tienen BLK.
- **Se queda en "Conectando...":** el ESP32 sólo ve redes de 2.4 GHz; revisa nombre y clave.
- **Imagen girada:** agrega `pantalla.setRotation(1);` (o 2 o 3) después de `pantalla.begin();`.
- **Se queda en "No hay memoria para el lienzo" (monitor serie):** usa un ESP32 normal (WROOM-32); el código ya dibuja en dos mitades para que quepa.

Licencia MIT. Hecho por [@chispatronica](https://www.tiktok.com/@chispatronica).
