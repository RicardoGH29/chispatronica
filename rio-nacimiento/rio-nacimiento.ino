// Río del nacimiento con agua de verdad — Chispatrónica ⚡
// Un sensor PIR ve que alguien se acerca y prende la mini bomba de 5 V durante 2 minutos.
// Si sigue habiendo movimiento, el tiempo vuelve a empezar. No necesita internet.
//
// Conexiones (ver README.md):
//   PIR HC-SR501:  VCC -> VIN (5 V)   OUT -> GPIO 27   GND -> GND
//   Módulo MOSFET: SIG/IN -> GPIO 26  VCC (si tiene) -> 3V3  GND -> GND
//                  V+ / V- de la carga -> bomba; alimentación de la carga -> 5 V del cargador
//
// Licencia MIT.

const int PIN_PIR   = 27;
const int PIN_BOMBA = 26;
const int PIN_LED   = 2;     // LED azul de la placa: prende junto con la bomba

const unsigned long TIEMPO_RIO   = 2UL * 60UL * 1000UL;  // 2 minutos corriendo
const unsigned long CALENTAR_PIR = 30UL * 1000UL;        // el PIR tarda ~30 s en estabilizarse al encender

unsigned long ultimoMovimiento = 0;
bool corriendo = false;

void bomba(bool on) {
  if (on == corriendo) return;
  corriendo = on;
  digitalWrite(PIN_BOMBA, on ? HIGH : LOW);
  digitalWrite(PIN_LED, on ? HIGH : LOW);
  Serial.println(on ? "Río: corriendo" : "Río: apagado");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_BOMBA, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_BOMBA, LOW);
  Serial.println("Calentando el sensor PIR (30 s)...");
  delay(CALENTAR_PIR);
  Serial.println("Listo: acércate al nacimiento");
}

void loop() {
  if (digitalRead(PIN_PIR) == HIGH) {
    if (!corriendo) Serial.println("¡Llegó alguien!");
    ultimoMovimiento = millis();
    bomba(true);
  }
  if (corriendo && millis() - ultimoMovimiento > TIEMPO_RIO) {
    bomba(false);
  }
  delay(100);
}
