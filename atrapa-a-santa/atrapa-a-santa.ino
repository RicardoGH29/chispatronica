// Atrapa a Santa (o a los Reyes): ESP32-CAM + sensor de movimiento PIR
// Cuando el PIR siente a alguien, la cámara toma una foto y la guarda en la microSD.
// Chispatrónica — https://github.com/RicardoGH29/chispatronica — Licencia MIT
//
// Placa: "AI Thinker ESP32-CAM" (Arduino IDE con el paquete esp32 de Espressif).
// Conexiones del PIR (HC-SR501):  VCC → 5V   ·   GND → GND   ·   OUT → GPIO 13
// La microSD se usa en modo de 1 bit para que el GPIO 13 quede libre.

#include "esp_camera.h"
#include "FS.h"
#include "SD_MMC.h"
#include <Preferences.h>

// ---------- Ajustes ----------
#define PIN_PIR        13     // salida del sensor PIR
#define PIN_FLASH      4      // LED de flash de la placa
#define USAR_FLASH     false  // true = flash en cada foto (Santa se va a dar cuenta 😅)
#define FOTOS_POR_VEZ  3      // cuántas fotos seguidas toma cada vez que detecta movimiento
#define ESPERA_MS      8000   // tiempo mínimo entre una ráfaga y la siguiente
#define CALENTAR_PIR_S 30     // el PIR necesita unos segundos para estabilizarse al prender

// ---------- Pines de la cámara (AI Thinker) ----------
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

Preferences prefs;
unsigned long ultimaRafaga = 0;

bool iniciarCamara() {
  camera_config_t c = {};
  c.ledc_channel = LEDC_CHANNEL_0;
  c.ledc_timer   = LEDC_TIMER_0;
  c.pin_d0 = Y2_GPIO_NUM;  c.pin_d1 = Y3_GPIO_NUM;  c.pin_d2 = Y4_GPIO_NUM;  c.pin_d3 = Y5_GPIO_NUM;
  c.pin_d4 = Y6_GPIO_NUM;  c.pin_d5 = Y7_GPIO_NUM;  c.pin_d6 = Y8_GPIO_NUM;  c.pin_d7 = Y9_GPIO_NUM;
  c.pin_xclk = XCLK_GPIO_NUM;  c.pin_pclk = PCLK_GPIO_NUM;
  c.pin_vsync = VSYNC_GPIO_NUM;  c.pin_href = HREF_GPIO_NUM;
  c.pin_sccb_sda = SIOD_GPIO_NUM;  c.pin_sccb_scl = SIOC_GPIO_NUM;
  c.pin_pwdn = PWDN_GPIO_NUM;  c.pin_reset = RESET_GPIO_NUM;
  c.xclk_freq_hz = 20000000;
  c.pixel_format = PIXFORMAT_JPEG;
  c.grab_mode = CAMERA_GRAB_LATEST;
  if (psramFound()) {            // casi todas las ESP32-CAM traen PSRAM
    c.frame_size = FRAMESIZE_UXGA; // 1600x1200
    c.jpeg_quality = 10;
    c.fb_count = 2;
    c.fb_location = CAMERA_FB_IN_PSRAM;
  } else {
    c.frame_size = FRAMESIZE_SVGA; // 800x600
    c.jpeg_quality = 12;
    c.fb_count = 1;
    c.fb_location = CAMERA_FB_IN_DRAM;
  }
  if (esp_camera_init(&c) != ESP_OK) return false;

  // Un poco más de ganancia para cuartos con poca luz (solo las luces del árbol)
  sensor_t *s = esp_camera_sensor_get();
  s->set_gain_ctrl(s, 1);
  s->set_exposure_ctrl(s, 1);
  s->set_gainceiling(s, GAINCEILING_16X);
  return true;
}

bool tomarFoto() {
  // Las primeras capturas salen oscuras mientras la cámara ajusta la exposición: se tiran.
  for (int i = 0; i < 2; i++) {
    camera_fb_t *basura = esp_camera_fb_get();
    if (basura) esp_camera_fb_return(basura);
  }
  if (USAR_FLASH) { digitalWrite(PIN_FLASH, HIGH); delay(120); }
  camera_fb_t *fb = esp_camera_fb_get();
  if (USAR_FLASH) digitalWrite(PIN_FLASH, LOW);
  if (!fb) { Serial.println("No se pudo tomar la foto"); return false; }

  uint32_t n = prefs.getUInt("n", 0) + 1;
  prefs.putUInt("n", n);
  char ruta[32];
  snprintf(ruta, sizeof(ruta), "/santa_%04u.jpg", n);

  File f = SD_MMC.open(ruta, FILE_WRITE);
  bool ok = f && f.write(fb->buf, fb->len) == fb->len;
  if (f) f.close();
  esp_camera_fb_return(fb);
  Serial.printf(ok ? "📸 Guardada %s\n" : "Error al guardar %s\n", ruta);
  return ok;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_FLASH, OUTPUT);
  digitalWrite(PIN_FLASH, LOW);
  pinMode(PIN_PIR, INPUT_PULLDOWN);
  prefs.begin("santa", false);

  if (!iniciarCamara()) { Serial.println("Falló la cámara: revisa el cable plano"); while (true) delay(1000); }
  // true = modo de 1 bit: libera el GPIO 13 para el PIR y no prende el flash al escribir
  if (!SD_MMC.begin("/sdcard", true)) { Serial.println("No hay microSD (FAT32, 32 GB o menos)"); while (true) delay(1000); }

  Serial.printf("Calentando el PIR %d s… no te muevas enfrente 🎅\n", CALENTAR_PIR_S);
  delay(CALENTAR_PIR_S * 1000UL);
  Serial.println("Listo: esperando a Santa");
}

void loop() {
  if (digitalRead(PIN_PIR) == HIGH && millis() - ultimaRafaga > ESPERA_MS) {
    Serial.println("¡Movimiento!");
    for (int i = 0; i < FOTOS_POR_VEZ; i++) { tomarFoto(); delay(400); }
    ultimaRafaga = millis();
  }
  delay(50);
}
