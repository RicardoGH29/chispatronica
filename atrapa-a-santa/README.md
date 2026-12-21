# Atrapa a Santa (o a los Reyes) 🎅📸

Una ESP32-CAM con un sensor de movimiento PIR: cuando alguien pasa frente al árbol, toma 3 fotos y las guarda en la microSD. Al día siguiente sacas la tarjeta y ves quién dejó los regalos… o quién se comió los tamales.

Video: TikTok y YouTube de [@chispatronica](https://youtube.com/@chispatronica), 21-dic-2026.

## Cómo funciona

- **El PIR (HC-SR501)** no ve imágenes: tiene un sensor que mide la radiación infrarroja (el calor) y una lente que divide el cuarto en zonas. Cuando un cuerpo caliente pasa de una zona a otra, el sensor ve el cambio y pone su salida en alto (3.3 V). Alcanza de 3 a 7 m en un cono de unos 110°.
- **La ESP32-CAM** lee ese pulso en el GPIO 13, descarta 2 capturas mientras la cámara ajusta la luz y guarda la buena en `/santa_0001.jpg`, `/santa_0002.jpg`… (el número no se reinicia aunque se apague).
- La microSD va en **modo de 1 bit** para dejar libre el GPIO 13. Además así el LED de flash no parpadea cada vez que escribe.

## Conexiones

| PIR HC-SR501 | ESP32-CAM |
|---|---|
| VCC | 5V |
| GND | GND |
| OUT | GPIO 13 |

Alimenta la ESP32-CAM con **5 V y al menos 2 A** (un cargador de cel sirve). Con menos corriente se reinicia sola al tomar la foto ("brownout").

## Pasos

1. En Arduino IDE instala el paquete **esp32 de Espressif** (Gestor de tarjetas) y elige la placa **AI Thinker ESP32-CAM**.
2. Pon la ESP32-CAM en su adaptador USB (ESP32-CAM-MB), conéctala y sube `atrapa-a-santa.ino`. Si no sube, deja presionado el botón **IO0** del adaptador mientras conecta y suéltalo al empezar a subir.
3. Mete una microSD de 32 GB o menos formateada en **FAT32**.
4. Para dejarla instalada:
   - Puedes dejarla en el adaptador y conectar el PIR a los pines de abajo con cables soldados.
   - O quitarla del adaptador y alimentarla por sus pines 5V y GND. El PIR va a los mismos 5V y GND.
5. Al prenderla espera **30 s** sin pasar enfrente: el PIR se está estabilizando.
6. Apunta la cámara al árbol, **deja prendidas las luces** (la cámara necesita algo de luz) y a dormir.

## Ajustes en el código

| Ajuste | Para qué |
|---|---|
| `USAR_FLASH` | `true` prende el LED de la placa en cada foto. Sale más clara, pero Santa se da cuenta 😅 |
| `FOTOS_POR_VEZ` | Cuántas fotos toma en cada detección (3 por defecto) |
| `ESPERA_MS` | Tiempo mínimo entre ráfagas, para no llenar la tarjeta |

Los potenciómetros del PIR también cuentan:
- **Sx** (sensibilidad) ajusta la distancia.
- **Tx** (tiempo) controla cuánto dura el pulso. Déjalo al mínimo.
- El jumper en **H** (disparo repetible) funciona bien.

## Si algo falla

| Problema | Solución |
|---|---|
| "Falló la cámara" | El cable plano de la cámara está flojo: ábrelo, acomódalo y vuelve a cerrar el seguro |
| "No hay microSD" | Usa una de 32 GB o menos y formatéala en FAT32 |
| Se reinicia al tomar la foto | La fuente no da suficiente corriente: usa 5 V y 2 A y un cable corto |
| Toma fotos sin que pase nadie | Aleja el PIR de calentadores, ventanas al sol y salidas de aire caliente, y baja la sensibilidad (Sx) |
| Fotos negras | Falta luz: deja el árbol prendido o activa `USAR_FLASH` |

Basado en el ejemplo de cámara de Espressif y en el proyecto de [Random Nerd Tutorials](https://randomnerdtutorials.com/esp32-cam-pir-motion-detector-photo-capture/), que usa el mismo GPIO 13 con la microSD en 1 bit.
