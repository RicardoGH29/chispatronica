// Luces que bailan con la música — Chispatrónica ⚡
// ESP32 + micrófono MAX9814 + tira WS2812B (FastLED)
// Cada golpe de la música (un pico de volumen arriba del promedio) prende más LEDs
// desde el centro y cambia el color; luego se apagan suavecito.
// Licencia MIT.

#include <FastLED.h>

// ---- Ajustes ----
#define PIN_MIC       34     // salida OUT del MAX9814 (pin analógico del ADC1)
#define PIN_DATOS     13     // DIN de la tira (con resistencia de ~330 Ω en serie)
#define NUM_LEDS      60     // cuántos LEDs tiene tu tira (1 m de 60 LED/m = 60; 5 m = 300)
#define BRILLO        120    // 0–255; más bajo = menos corriente
#define MAX_MA        2000   // mA máximos que dejamos jalar a la tira (un poco menos que tu fuente)
#define RUIDO_MIN     60     // pico a pico mínimo para considerar que hay música (súbelo si bailan con el silencio)
#define SENSIBILIDAD  1.45   // qué tanto arriba del promedio cuenta como golpe (más alto = menos golpes)
#define DEBUG         false  // true: imprime el volumen en el Serial Plotter para calibrar

CRGB leds[NUM_LEDS];
float promedio = 0;          // volumen promedio (se mueve lento)
float nivel = 0;             // qué tanto de la tira está prendida (0 a 1)
uint8_t tono = 0;            // color base (0–255 en la rueda de color)
unsigned long ultimoGolpe = 0;

// Lee ~20 ms de audio (unas 9,000 lecturas por segundo) y regresa el volumen como pico a pico.
float leerVolumen() {
  const int N = 200;
  int minV = 4095, maxV = 0;
  for (int i = 0; i < N; i++) {
    int v = analogRead(PIN_MIC);
    if (v < minV) minV = v;
    if (v > maxV) maxV = v;
    delayMicroseconds(100);
  }
  return maxV - minV;
}

void dibujar() {
  fadeToBlackBy(leds, NUM_LEDS, 60);              // lo que no se vuelva a prender, se apaga suave
  int mitad = NUM_LEDS / 2;
  int prendidos = (int)(nivel * mitad);
  for (int i = 0; i < prendidos; i++) {
    CRGB c = CHSV(tono + i * 4, 255, 255);        // arcoíris desde el centro
    leds[mitad + i] = c;
    leds[mitad - 1 - i] = c;
  }
  FastLED.show();
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(PIN_MIC, ADC_11db);
  FastLED.addLeds<WS2812B, PIN_DATOS, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(BRILLO);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, MAX_MA);   // FastLED baja el brillo si se pasaría de MAX_MA
  FastLED.clear(true);

  // Promedio inicial: un segundo de "silencio" (o de lo que esté sonando)
  for (int i = 0; i < 50; i++) promedio += leerVolumen() / 50.0;
  Serial.println("Listo: pon música 🎶");
}

void loop() {
  float vol = leerVolumen();
  promedio = promedio * 0.97 + vol * 0.03;

  bool golpe = vol > promedio * SENSIBILIDAD && vol > RUIDO_MIN && millis() - ultimoGolpe > 180;
  if (golpe) {
    ultimoGolpe = millis();
    tono += 40;          // cada golpe, otro color
    nivel = 1.0;         // ¡pum! toda la tira
  } else {
    float objetivo = constrain((vol - RUIDO_MIN) / (promedio * 2.5 + 1), 0.0, 1.0);
    nivel = max(nivel * 0.88f, objetivo * 0.6f);   // baja suavecito, pero sigue el volumen
  }

  if (DEBUG) {
    Serial.print("vol:"); Serial.print(vol);
    Serial.print(" promedio:"); Serial.print(promedio);
    Serial.print(" golpe:"); Serial.println(golpe ? 300 : 0);
  }
  dibujar();
}
