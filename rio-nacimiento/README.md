# El río del nacimiento con agua de verdad 🌊⭐

Cambia el río de papel aluminio por agua que corre. Una **mini bomba de 5 V** escondida en un tóper sube el agua por una manguerita hasta el inicio del río, y el agua regresa al tóper. Un **ESP32** con un **sensor PIR** la prende cuando alguien se acerca al nacimiento y la apaga sola a los 2 minutos.

Video: [YouTube Shorts](https://youtube.com/@chispatronica) · [TikTok](https://www.tiktok.com/@chispatronica)

## Piezas

Ver [piezas.md](piezas.md) (con links). En resumen: mini bomba USB de 5 V, ESP32, sensor PIR HC-SR501, módulo MOSFET de nivel lógico, manguerita, diodo 1N4007, capacitor de 470 µF y un cargador de cel de 5 V y 2 A.

## Cómo funciona

- **La bomba** pide más corriente de la que da un pin del ESP32 (un pin da unos 20 mA y este tipo de bomba pide del orden de cientos de mA). Por eso el ESP32 no la conecta directo: le manda una señal al **MOSFET**, que hace de switch.
- **El PIR** detecta el calor de una persona que se mueve frente a él y pone su salida en alto.
- **El código** prende la bomba al detectar movimiento y la apaga 2 minutos después del último movimiento.

## Conexiones

| De | A |
|---|---|
| Cargador 5 V (+) | VIN del ESP32, VCC del PIR, + de la carga del módulo MOSFET |
| Cargador GND (−) | GND del ESP32, GND del PIR, GND del módulo MOSFET |
| PIR OUT | GPIO 27 |
| Módulo MOSFET SIG / IN | GPIO 26 |
| Salida del MOSFET (V+ / V−) | Cables rojo (+) y negro (−) de la bomba |

- **Diodo 1N4007** en paralelo con la bomba, con la raya (cátodo) hacia el + (muchos módulos D4184 ya lo traen).
- **Capacitor de 470 µF** entre 5 V y GND, cerca del ESP32. Así el arranque de la bomba no reinicia la placa.
- Para usar el conector USB de la bomba, corta el cable y pela los dos hilos: rojo es +, negro es −.
- En el PIR, pon el jumper en **H** (repetir) y la perilla de tiempo al mínimo. El tiempo lo controla el código.

## Cómo cargarlo

1. Instala el [IDE de Arduino](https://www.arduino.cc/en/software).
2. En **Preferencias → URLs adicionales de tarjetas** agrega
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   y luego instala **esp32** (de Espressif) en el Gestor de tarjetas.
3. Abre `rio-nacimiento.ino`, elige **ESP32 Dev Module** y el puerto, y dale **Subir**.
4. En el monitor serie (115200) espera "Listo", pásale la mano enfrente al PIR y verás "Río: corriendo".

Puedes cambiar `TIEMPO_RIO` en el código: por ejemplo, 5 minutos para cuando llegue toda la familia.

## Para que no se quede seco ni haga cortos

- **Nunca la prendas sin agua:** la bomba se enfría con el agua y en seco se quema en poco tiempo. Deja el tóper bien lleno y revísalo cada día, porque el agua se evapora.
- **Todo va a 5 V.** Nada de 127 V cerca del agua: la serie de luces conéctala lejos del río y del tóper.
- El ESP32, el MOSFET y las conexiones van **fuera del agua**, en una cajita seca, arriba del nivel del tóper.
- Para el cauce usa plástico negro o una charola, con piedritas encima, para que el agua no moje el musgo ni la mesa.
- Si la bomba no avanza el agua hasta arriba, acorta la manguera o baja el inicio del río: estas bombas suben el agua de unos 40 cm a 1 m, según el modelo.

## Si algo falla

- **La bomba nunca prende:** si tu módulo es IRF520, no alcanza con 3.3 V; usa un D4184 o un relevador.
- **El ESP32 se reinicia al prender la bomba:** falta el capacitor de 470 µF o el cargador es de menos de 1 A.
- **Se prende solo a cada rato:** el PIR detecta corrientes de aire calientes o la luz de la ventana. Muévelo, o bájale la perilla de sensibilidad.

Licencia MIT. Hecho por [@chispatronica](https://www.tiktok.com/@chispatronica).
