/*
  Esfera navideña con cuenta regresiva — Chispatrónica ⚡
  ESP32 + pantalla redonda GC9A01 (1.28", 240x240, SPI)

  Qué hace:
    - Se conecta a tu wifi y pide la hora a un servidor NTP.
    - Usa la zona de México centro (CST6, UTC-6, sin horario de verano)
      para que el día cambie a medianoche y no a las 6 de la tarde.
    - Muestra cuántos días faltan para Navidad, con horas, minutos y
      segundos, copos de nieve y un anillo de foquitos.
    - El 25 de diciembre dice "Feliz Navidad!" y luego cuenta para el
      siguiente año.

  Librerías (Administrador de librerías del IDE de Arduino):
    "Adafruit GC9A01A" y "Adafruit GFX Library".
  Tarjeta: "ESP32 Dev Module" (paquete esp32 de Espressif).

  Conexiones (ESP32 DevKit -> módulo GC9A01):
    VCC -> 3V3        GND -> GND
    SCL -> GPIO 18    SDA -> GPIO 23
    CS  -> GPIO 5     DC  -> GPIO 16
    RST -> GPIO 4     BLK -> 3V3 (o sin conectar, según el módulo)

  Otra zona horaria: cambia ZONA_HORARIA (formato POSIX), por ejemplo
    Quintana Roo: "EST5"   Sonora: "MST7"
    Baja California: "PST8PDT,M3.2.0,M11.1.0"
*/

#include <WiFi.h>
#include <time.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>  // Wokwi: usamos la ILI9341 que trae el simulador

// ---------- Cambia esto ----------
const char *WIFI_NOMBRE = "Wokwi-GUEST";
const char *WIFI_CLAVE  = "";
const char *ZONA_HORARIA = "CST6";  // México centro
// ---------------------------------

// Pines de la pantalla (SCL -> 18 y SDA -> 23 son el SPI del ESP32)
#define PIN_CS    5
#define PIN_DC   16
#define PIN_RST   4

Adafruit_ILI9341 pantalla(PIN_CS, PIN_DC, PIN_RST);

// Dibujamos en memoria y luego mandamos la imagen: así no parpadea.
// Una imagen de 240x240 ocupa 115 KB y el ESP32 casi nunca tiene un bloque
// libre tan grande, así que dibujamos en dos mitades de 240x120 (57 KB).
const int ANCHO = 240, ALTO = 240, MITAD = 120;
const int PANTALLA_Y = 40;  // la ILI9341 mide 240x320: centramos la imagen
GFXcanvas16 *lienzo;
int offsetY = 0;           // qué mitad estamos dibujando

// Colores (RGB565)
const uint16_t AZUL_NOCHE = 0x0884;  // fondo
const uint16_t ROJO       = 0xE8E4;
const uint16_t VERDE      = 0x2E8A;
const uint16_t ORO        = 0xFE60;
const uint16_t BLANCO     = 0xFFFF;
const uint16_t GRIS       = 0xA534;

// Copos de nieve
const int NUM_COPOS = 28;
float coposX[NUM_COPOS], coposY[NUM_COPOS], coposV[NUM_COPOS];

// ----- Dibujo (con coordenadas de la imagen completa de 240x240) -----

void circulo(int x, int y, int r, uint16_t color) {
  lienzo->fillCircle(x, y - offsetY, r, color);
}

void textoCentrado(const char *txt, int y, uint8_t tam, uint16_t color) {
  int16_t x1, y1;
  uint16_t w, h;
  lienzo->setTextSize(tam);
  lienzo->getTextBounds(txt, 0, 0, &x1, &y1, &w, &h);
  lienzo->setTextColor(color);
  lienzo->setCursor(ANCHO / 2 - w / 2 - x1, y - offsetY);
  lienzo->print(txt);
}

// Llama a dibujar() dos veces, una por mitad, y manda cada mitad a la pantalla.
void mostrar(void (*dibujar)()) {
  for (offsetY = 0; offsetY < ALTO; offsetY += MITAD) {
    lienzo->fillScreen(AZUL_NOCHE);
    dibujar();
    pantalla.drawRGBBitmap(0, PANTALLA_Y + offsetY, lienzo->getBuffer(), ANCHO, MITAD);
  }
}

// ----- La escena -----

const char *mensaje1 = "";
const char *mensaje2 = "";
struct tm ahora;

void dibujarMensaje() {
  textoCentrado(mensaje1, 100, 2, BLANCO);
  textoCentrado(mensaje2, 130, 1, GRIS);
}

void mensaje(const char *linea1, const char *linea2) {
  mensaje1 = linea1;
  mensaje2 = linea2;
  mostrar(dibujarMensaje);
}

// Devuelve el instante (epoch) de la próxima Navidad a las 00:00 hora local.
time_t proximaNavidad(const struct tm &hoy) {
  struct tm navidad = {};
  navidad.tm_year = hoy.tm_year;
  navidad.tm_mon = 11;   // diciembre (enero = 0)
  navidad.tm_mday = 25;
  navidad.tm_isdst = -1;
  // Si ya pasó el 25 (desde el 26 en adelante), contamos para el año que sigue.
  if (hoy.tm_mon == 11 && hoy.tm_mday > 25) {
    navidad.tm_year += 1;
  }
  return mktime(&navidad);
}

void moverCopos() {
  for (int i = 0; i < NUM_COPOS; i++) {
    coposY[i] += coposV[i];
    coposX[i] += sinf(coposY[i] * 0.05f) * 0.3f;
    if (coposY[i] > ALTO) {
      coposY[i] = -4;
      coposX[i] = random(0, ANCHO);
    }
  }
}

void dibujarEscena() {
  // Copos
  for (int i = 0; i < NUM_COPOS; i++) {
    circulo((int)coposX[i], (int)coposY[i], coposV[i] > 1.2f ? 2 : 1, BLANCO);
  }
  // Anillo de foquitos que cambian de color cada segundo
  for (int i = 0; i < 24; i++) {
    float a = i * (2 * PI / 24);
    int k = (i + ahora.tm_sec) % 3;
    circulo(120 + cosf(a) * 112, 120 + sinf(a) * 112, 4, k == 0 ? ROJO : (k == 1 ? VERDE : ORO));
  }

  if (ahora.tm_mon == 11 && ahora.tm_mday == 25) {
    textoCentrado("Feliz", 80, 3, ORO);
    textoCentrado("Navidad!", 115, 3, ORO);
    textoCentrado("@chispatronica", 170, 1, GRIS);
    return;
  }

  struct tm copia = ahora;
  time_t falta = proximaNavidad(ahora) - mktime(&copia);
  long dias = falta / 86400;
  int horas = (falta % 86400) / 3600;
  int minutos = (falta % 3600) / 60;
  int segundos = falta % 60;

  char txt[24];
  textoCentrado("Faltan", 52, 2, BLANCO);
  snprintf(txt, sizeof(txt), "%ld", dias);
  textoCentrado(txt, 80, 7, ORO);
  textoCentrado(dias == 1 ? "dia para" : "dias para", 142, 2, BLANCO);
  textoCentrado("Navidad", 164, 2, ROJO);
  snprintf(txt, sizeof(txt), "%02d:%02d:%02d", horas, minutos, segundos);
  textoCentrado(txt, 192, 2, VERDE);
}

void setup() {
  Serial.begin(115200);
  pantalla.begin();
  pantalla.fillScreen(0);
  lienzo = new GFXcanvas16(ANCHO, MITAD);
  if (lienzo->getBuffer() == nullptr) {
    Serial.println("No hay memoria para el lienzo");
    while (true) delay(1000);
  }

  for (int i = 0; i < NUM_COPOS; i++) {
    coposX[i] = random(0, ANCHO);
    coposY[i] = random(0, ALTO);
    coposV[i] = random(5, 18) / 10.0f;
  }

  mensaje("Conectando...", WIFI_NOMBRE);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NOMBRE, WIFI_CLAVE, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWifi conectado");

  // Hora por NTP con la zona horaria. El ESP32 vuelve a sincronizar solo
  // (por defecto cada hora), así que no se atrasa.
  configTzTime(ZONA_HORARIA, "pool.ntp.org", "time.google.com");
  mensaje("Pidiendo la hora", "servidor NTP");
  while (!getLocalTime(&ahora, 1000)) {
    Serial.println("Esperando la hora...");
  }
  Serial.println(&ahora, "Hora local: %d/%m/%Y %H:%M:%S");
}

void loop() {
  if (!getLocalTime(&ahora, 100)) {
    return;
  }
  moverCopos();
  mostrar(dibujarEscena);
  delay(30);
}
