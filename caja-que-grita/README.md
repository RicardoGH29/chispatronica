# Caja que grita 🎁😱

La broma del Día de los Inocentes (28 de diciembre): una caja de regalo con un ESP32 adentro. Mientras está cerrada todo está oscuro; cuando la abren entra luz, la fotorresistencia lo nota y un DFPlayer Mini reproduce un grito por la bocinita.

Video: TikTok y YouTube de [@chispatronica](https://youtube.com/@chispatronica), diciembre de 2026.

## Cómo funciona

- **La fotorresistencia (LDR)** cambia su resistencia con la luz: a oscuras tiene cientos de kΩ o más y con luz baja a unos pocos kΩ. Con una resistencia de 10 kΩ forma un **divisor de voltaje**: cuando entra luz, sube el voltaje en el GPIO 34 y el ESP32 lo lee con su ADC (0 a 4095).
- Al prenderla, el ESP32 te da **15 s** para cerrar la caja (el LED azul parpadea) y luego mide cuánta "luz" hay adentro con la caja cerrada.
- Si la lectura sube más de `MARGEN` sobre esa base, la abrieron: elige un MP3 al azar de la microSD y lo manda tocar al **DFPlayer Mini** por serial.
- Grita **una vez por apertura**. Si la vuelven a cerrar, se rearma.

## Conexiones

| Pieza | Pin | ESP32 |
|---|---|---|
| LDR | una pata | 3V3 |
| LDR | otra pata | GPIO 34 |
| Resistencia 10 kΩ | entre | GPIO 34 y GND |
| DFPlayer | VCC | VIN (5 V del USB) |
| DFPlayer | GND | GND |
| DFPlayer | RX | GPIO 17 **a través de una resistencia de 1 kΩ** (quita el zumbido) |
| DFPlayer | TX | GPIO 16 |
| DFPlayer | SPK_1 y SPK_2 | a la bocina (8 Ω, máximo 3 W) |

No conectes la bocina a GND: va directo entre SPK_1 y SPK_2.

## Pasos

1. En Arduino IDE instala el paquete **esp32 de Espressif** y la biblioteca **DFRobotDFPlayerMini** (Gestor de bibliotecas).
2. Sube `caja-que-grita.ino` eligiendo la placa **ESP32 Dev Module**.
3. Formatea la microSD en **FAT32** y copia tus gritos con nombres `0001.mp3`, `0002.mp3`… en la raíz. Elige uno al azar cada vez.
4. Mete todo en la caja. Pega la LDR en la cara de adentro de la tapa (o donde le dé la luz primero) y la bocina viendo hacia arriba.
5. Prende, **cierra la caja antes de 15 s**, envuélvela y entrégala con tu mejor cara de inocente.

### ¿De dónde saco los gritos?

Lo más chistoso es **grabar tu propia voz** con el cel y pasarla a MP3. Si bajas sonidos de internet, usa los de licencia **CC0** (dominio público), por ejemplo en Freesound filtrando por esa licencia. No uses canciones ni audios con derechos.

## Ajustes en el código

| Ajuste | Para qué |
|---|---|
| `VOLUMEN` | De 0 a 30. A 30 con bocina de 3 W se oye en toda la sala |
| `MARGEN` | Más alto = necesita más luz para gritar (si grita sola, súbelo) |
| `ESPERA_INICIO_MS` | Tiempo para cerrar la caja después de prenderla |

## Si algo falla

| Problema | Solución |
|---|---|
| El LED parpadea rápido | No encuentra el DFPlayer: revisa TX↔RX cruzados y que la microSD esté puesta |
| No suena | La bocina va en SPK_1 y SPK_2; revisa que los MP3 se llamen `0001.mp3`… |
| Zumbido | Pon la resistencia de 1 kΩ en el RX del DFPlayer y usa cables cortos |
| Grita sin abrirla | Entra luz por las rendijas: tapa con cinta o sube `MARGEN` |
| Se apaga sola al rato | Muchas power banks se apagan solas si el consumo es bajo. Algunas tienen modo de baja corriente (revisa su manual); si no, usa otra o un cargador de cel. No le pongas más de 5 V: el DFPlayer no lo aguanta |

Seguridad de la broma: que sea con alguien de confianza, nada de sustos a personas mayores o con problemas del corazón, y volumen razonable cerca de los oídos 😉
