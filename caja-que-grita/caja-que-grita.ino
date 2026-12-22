// Caja que grita (broma del Día de los Inocentes) — Chispatrónica
// ESP32 + fotorresistencia (LDR) + DFPlayer Mini + bocinita.
// Mientras la caja está cerrada todo está oscuro. Cuando la abren entra luz,
// la LDR baja su resistencia, sube el voltaje en el GPIO 34 y el DFPlayer
// reproduce un grito al azar de la microSD.
// Código: github.com/RicardoGH29/chispatronica/tree/main/caja-que-grita

#include <DFRobotDFPlayerMini.h>

// ---------- Ajustes ----------
const int  VOLUMEN          = 25;     // 0 a 30
const int  MARGEN           = 400;    // cuánta luz extra (de 0 a 4095) cuenta como "la abrieron"
const unsigned long ESPERA_INICIO_MS = 15000;  // tiempo para cerrar la caja después de prenderla
// -----------------------------

const int PIN_LDR = 34;   // divisor: 3V3 — LDR — GPIO 34 — resistencia 10 kΩ — GND
const int RX_DF   = 16;   // ESP32 RX2  <- TX del DFPlayer
const int TX_DF   = 17;   // ESP32 TX2  -> RX del DFPlayer (con resistencia de 1 kΩ)
const int LED     = 2;    // LED azul de la placa

HardwareSerial dfSerial(2);
DFRobotDFPlayerMini df;

int  oscuro = 0;       // lectura con la caja cerrada
bool armada = true;    // true = lista para gritar
int  pistas = 1;

int leerLuz() {
  long suma = 0;
  for (int i = 0; i < 16; i++) { suma += analogRead(PIN_LDR); delay(2); }
  return suma / 16;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  analogSetAttenuation(ADC_11db);   // rango completo de 0 a 3.3 V

  dfSerial.begin(9600, SERIAL_8N1, RX_DF, TX_DF);
  delay(1500);                      // el DFPlayer tarda en despertar
  if (!df.begin(dfSerial)) {
    Serial.println("No encuentro el DFPlayer: revisa TX/RX y que la microSD esté puesta.");
    while (true) { digitalWrite(LED, !digitalRead(LED)); delay(150); }  // parpadeo rápido = error
  }
  df.volume(VOLUMEN);
  int n = df.readFileCounts();
  if (n > 0) pistas = n;
  Serial.printf("Gritos en la microSD: %d\n", pistas);

  // Tiempo para envolver y cerrar la caja. El LED parpadea lento.
  unsigned long t0 = millis();
  while (millis() - t0 < ESPERA_INICIO_MS) {
    digitalWrite(LED, (millis() / 500) % 2);
    delay(20);
  }
  digitalWrite(LED, LOW);           // a oscuras: que no se vea por las rendijas

  oscuro = leerLuz();
  randomSeed(esp_random());
  Serial.printf("Lista. Luz con la caja cerrada: %d\n", oscuro);
}

void loop() {
  int luz = leerLuz();

  if (armada && luz > oscuro + MARGEN) {
    int pista = random(1, pistas + 1);
    Serial.printf("¡La abrieron! luz=%d -> grito %d\n", luz, pista);
    df.play(pista);
    armada = false;                 // un grito por cada vez que la abren
  } else if (!armada && luz < oscuro + MARGEN / 2) {
    delay(1000);                    // la volvieron a cerrar: se rearma
    armada = true;
    Serial.println("Cerrada otra vez, lista para el siguiente.");
  } else if (armada && luz < oscuro + MARGEN / 4) {
    oscuro = (oscuro * 63 + luz) / 64;  // sigue cambios muy lentos (de día a noche)
  }

  delay(50);
}
