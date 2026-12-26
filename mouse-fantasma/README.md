# Mouse fantasma: broma del Día de los Inocentes

Un ESP32 se hace pasar por un **mouse Bluetooth**. La compu lo trata como un mouse más y, cada 20 a 90 segundos al azar, el cursor se mueve unos poquitos pixeles solo. De vez en cuando hace un circulito.

Video: Chispatrónica en TikTok y YouTube Shorts.

## Cómo funciona

- El ESP32 trae Bluetooth Low Energy (BLE). Con el perfil **HID over GATT** se anuncia como un mouse, con el mismo tipo de mensajes que manda uno de verdad.
- Cada mensaje (un "reporte HID") dice: botones, cuánto moverse en X, cuánto en Y y la rueda. El sketch manda, por ejemplo, `x = +3, y = 0`.
- Los tiempos salen de `esp_random()`, que usa ruido del radio, así que no hay patrón.

## Qué ocupas

- Un ESP32 con Bluetooth LE: el clásico ESP32 DevKit, un ESP32-C3 o un ESP32-S3. **El ESP32-S2 no sirve** porque no tiene Bluetooth.
- Un cable USB y una power bank o un cargador para esconderlo.
- Nada más: no lleva conexiones.

## Pasos

1. Instala Arduino IDE y el soporte de placas ESP32 (Espressif, versión 3.x). No hace falta ninguna librería extra: usa la librería BLE que ya viene con el soporte del ESP32.
2. Abre `mouse-fantasma.ino` y súbelo a tu placa.
3. En la compu de tu víctima: **Configuración → Bluetooth → Agregar dispositivo** y elige **"Mouse Logi"**. En Mac: Ajustes del Sistema → Bluetooth. Esto se hace una sola vez; la compu lo recuerda.
4. Esconde el ESP32 cerca (el alcance típico es de unos metros) y espera.
5. **Para acabar la broma:** quita "Mouse Logi" de los dispositivos Bluetooth o desconecta el ESP32.

El LED azul de la placa se prende cuando está conectado.

## Ajustes (arriba del sketch)

| Ajuste | Qué hace | Valor |
|---|---|---|
| `NOMBRE` | Cómo aparece en la lista de Bluetooth | `"Mouse Logi"` |
| `ESPERA_MIN_S` / `ESPERA_MAX_S` | Rango de segundos entre travesuras | 20 / 90 |
| `PIXELES` | Qué tanto se mueve el cursor | 3 |
| `PROB_CIRCULO` | % de veces que hace un circulito | 15 |
| `MODO_PRUEBA` | `true` = una travesura cada 3 s, para probar | `false` |

## Buena onda

Es una broma inofensiva: no hace clic ni escribe nada, sólo mueve el cursor un poquito. Úsala con alguien de confianza, en una compu de la casa, nunca en una del trabajo o la escuela, y cuéntale al final. ¡Inocente palomita!

Basado en el descriptor HID estándar de mouse de la especificación USB HID. Licencia MIT.
