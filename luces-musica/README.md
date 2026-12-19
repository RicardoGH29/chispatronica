# Luces que bailan con la música 🎶✨

Para que en Nochebuena las luces no se queden tiesas mientras suena la cumbia. Un **micrófono MAX9814** escucha la música, un **ESP32** lo lee unas 9,000 veces por segundo, y cada golpe del ritmo prende más LEDs de una **tira WS2812B** desde el centro y le cambia el color. Cuando baja la música, se apagan suavecito.

Video: [YouTube Shorts](https://youtube.com/@chispatronica) · [TikTok](https://www.tiktok.com/@chispatronica)

## Piezas

Ver [piezas.md](piezas.md) (con links). En resumen: tira WS2812B de 5 V, ESP32, módulo de micrófono MAX9814, fuente de 5 V, resistencia de 330 Ω y capacitor de 1000 µF.

## Cómo funciona

- **La tira WS2812B:** cada LED trae su propio chip. Por un solo cable de datos le llegan los colores de todos, uno tras otro, así que cada foquito puede tener un color distinto.
- **El micrófono** convierte el sonido en un voltaje que sube y baja. El MAX9814 ajusta solo su ganancia para que la señal no se sature cuando subes el volumen.
- **El ESP32** toma unas 200 lecturas en 20 ms y calcula el volumen (la diferencia entre el voltaje más alto y el más bajo). Lleva además un promedio lento: cuando el volumen salta muy por encima del promedio, eso es un golpe.
- **En cada golpe** prende toda la tira y cambia de color. Entre golpes, la tira sigue el volumen y se va apagando poco a poco.

## Conexiones

| De | A |
|---|---|
| Fuente 5 V (+) | 5V / VCC (rojo) de la tira y VIN del ESP32 |
| Fuente GND (−) | GND (blanco o negro) de la tira y GND del ESP32 — **las tierras unidas** |
| GPIO 13 del ESP32 | Resistencia de 330 Ω → DIN (verde) de la tira |
| 3V3 del ESP32 | VDD del MAX9814 |
| GND del ESP32 | GND del MAX9814 |
| GPIO 34 del ESP32 | OUT del MAX9814 |
| GAIN del MAX9814 | Al aire = 60 dB (música bajita) · a GND = 50 dB · a VDD = 40 dB (bocina fuerte cerca) |

- **Capacitor de 1000 µF** entre el + y el − de la tira, en la entrada (la raya del capacitor va al −).
- La flecha impresa en la tira indica hacia dónde viajan los datos: conecta el ESP32 en el lado de **DIN**, no en DOUT.
- Si tu tira es la de 5 m con control Bluetooth: el controlador original va en el conector de entrada. Desconéctalo y usa ese conector para el ESP32 y la fuente, o corta en la línea marcada del primer tramo.

## La corriente (importante)

- Cada LED a todo blanco y a todo brillo jala hasta **unos 60 mA**. 60 LEDs serían 3.6 A; 300 LEDs, 18 A. Por eso la tira va **con su propia fuente** y nunca del pin de 5 V del ESP32: se calienta o se reinicia.
- El código limita la corriente con `MAX_MA` (FastLED baja el brillo solo). Ponlo un poco abajo de lo que da tu fuente: con una de 3 A, deja 2500.
- Para tiras largas (5 m) conviene llevar también 5 V y GND al otro extremo de la tira, para que los últimos LEDs no se vean amarillentos.

## Cómo cargarlo

1. Instala el [IDE de Arduino](https://www.arduino.cc/en/software).
2. En **Preferencias → URLs adicionales de tarjetas** agrega
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   y luego instala **esp32** (de Espressif) en el Gestor de tarjetas.
3. En **Herramientas → Administrar bibliotecas** instala **FastLED**.
4. Abre `luces-musica.ino`, cambia `NUM_LEDS` por los LEDs de tu tira, elige **ESP32 Dev Module** y el puerto, y dale **Subir**.
5. Pon música cerca del micrófono. 🎶

## Calibrar

- Pon `DEBUG` en `true`, sube el código y abre **Herramientas → Serial Plotter**: verás el volumen, el promedio y una raya en cada golpe.
- **Bailan aunque no haya música:** sube `RUIDO_MIN`.
- **Casi no marcan los golpes:** baja `SENSIBILIDAD` (por ejemplo a 1.3), o acerca el micrófono a la bocina.
- **Parpadean como locas todo el tiempo:** sube `SENSIBILIDAD` o conecta GAIN a VDD (menos ganancia).

## Si algo falla

- **No prende ningún LED:** revisa que estés en DIN (la flecha) y que el GND de la tira y el del ESP32 estén unidos.
- **Colores al azar o parpadeos raros:** falta la tierra común o la resistencia de 330 Ω; acorta el cable de datos (menos de 1 m).
- **El ESP32 se reinicia con la música fuerte:** la fuente es chica; baja `BRILLO` o `MAX_MA`, o usa una fuente más grande.

Licencia MIT. Hecho por [@chispatronica](https://www.tiktok.com/@chispatronica).
