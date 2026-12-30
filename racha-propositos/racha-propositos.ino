// Racha de propósitos de Año Nuevo — Chispatrónica
// ESP32 + tira de 31 LEDs WS2812B + un botón. Cada LED es un día del mes.
// Picas el botón el día que cumpliste tu propósito (gym, leer, no refresco…) y ese LED se pone verde.
// Si un día pasó y no lo picaste, se queda ROJO para siempre (bueno, hasta el otro mes).
// Hoy parpadea amarillo; después de la HORA_REGANO parpadea rojo y te pita para que no se te olvide.
// La hora la saca de internet (NTP) y los días se guardan en la memoria del ESP32 aunque se vaya la luz.
// Código: github.com/RicardoGH29/chispatronica/tree/main/racha-propositos

#include <WiFi.h>
#include <time.h>
#include <Preferences.h>
#include <Adafruit_NeoPixel.h>

// ---------- Ajustes ----------
const char *WIFI_NOMBRE  = "TU_WIFI";   // en el simulador Wokwi: "Wokwi-GUEST"
const char *WIFI_CLAVE   = "TU_CLAVE";  // en el simulador Wokwi: ""
const char *ZONA_HORARIA = "CST6";      // centro de México (UTC-6, sin horario de verano)
const int  HORA_REGANO   = 21;          // a partir de las 9 de la noche te regaña si no has picado
const int  BRILLO        = 40;          // 0–255 (40 alcanza y no deslumbra)
const bool CON_BOCINA    = true;        // buzzer pasivo opcional en PIN_BOCINA
// -----------------------------

const int PIN_TIRA   = 13;  // DIN de la tira WS2812B
const int PIN_BOTON  = 14;  // botón a GND (usa la resistencia interna)
const int PIN_BOCINA = 25;  // buzzer pasivo: + al GPIO 25, - a GND
const int NUM_LEDS   = 31;

Adafruit_NeoPixel tira(NUM_LEDS, PIN_TIRA, NEO_GRB + NEO_KHZ800);
Preferences memoria;

uint32_t hechos = 0;   // bit n = día n+1 cumplido
int mesGuardado = -1;  // año*12+mes al que pertenecen los bits
unsigned long ultimoPite = 0;

int diasDelMes(int anio, int mes0) {  // mes0: 0 = enero
  const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
  return (mes0 == 1 && bisiesto) ? 29 : d[mes0];
}

void guardar() {
  memoria.putUInt("hechos", hechos);
  memoria.putInt("mes", mesGuardado);
}

// Si cambió el mes, empieza de cero
void revisarMes(const struct tm &t) {
  int clave = (t.tm_year + 1900) * 12 + t.tm_mon;
  if (clave != mesGuardado) {
    mesGuardado = clave;
    hechos = 0;
    guardar();
    Serial.println("Mes nuevo: racha en blanco. ¡Ahora sí!");
  }
}

// Días seguidos cumplidos contando hacia atrás desde hoy (o desde ayer si hoy aún no picas)
int racha(int hoy) {
  int n = 0;
  int d = (hechos >> (hoy - 1)) & 1 ? hoy : hoy - 1;
  while (d >= 1 && ((hechos >> (d - 1)) & 1)) { n++; d--; }
  return n;
}

void pitar(int frec, int ms) {
  if (CON_BOCINA) tone(PIN_BOCINA, frec, ms);
}

void festejo() {
  const int notas[] = {659, 784, 1047};
  for (int i = 0; i < 3; i++) { pitar(notas[i], 110); delay(130); }
}

void pintar(const struct tm &t) {
  int hoy = t.tm_mday;
  int total = diasDelMes(t.tm_year + 1900, t.tm_mon);
  bool parpadeo = (millis() / 500) % 2;
  bool hoyHecho = (hechos >> (hoy - 1)) & 1;

  for (int i = 0; i < NUM_LEDS; i++) {
    int dia = i + 1;
    uint32_t c = 0;                                     // apagado: días futuros o que no existen
    if (dia > total) c = 0;
    else if ((hechos >> i) & 1) c = tira.Color(0, 255, 0);         // verde: cumpliste
    else if (dia < hoy) c = tira.Color(255, 0, 0);                  // rojo: fallaste
    else if (dia == hoy) {
      if (parpadeo) c = (t.tm_hour >= HORA_REGANO) ? tira.Color(255, 0, 0) : tira.Color(255, 160, 0);
    }
    tira.setPixelColor(i, c);
  }
  tira.show();

  // Regaño: después de la hora, si no has picado, un pitido corto cada 30 minutos
  if (!hoyHecho && t.tm_hour >= HORA_REGANO && millis() - ultimoPite > 30UL * 60 * 1000) {
    ultimoPite = millis();
    pitar(440, 300);
    Serial.println("¿Y tu propósito de hoy? 👀");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOTON, INPUT_PULLUP);
  tira.begin();
  tira.setBrightness(BRILLO);
  tira.clear();
  tira.show();

  memoria.begin("racha", false);
  hechos = memoria.getUInt("hechos", 0);
  mesGuardado = memoria.getInt("mes", -1);

  Serial.print("Conectando a ");
  Serial.println(WIFI_NOMBRE);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NOMBRE, WIFI_CLAVE);
  for (int i = 0; WiFi.status() != WL_CONNECTED; i++) {
    tira.setPixelColor(i % NUM_LEDS, tira.Color(0, 0, 255));  // lucecita azul mientras conecta
    tira.show();
    delay(150);
    tira.clear();
  }
  Serial.println(" listo");

  configTzTime(ZONA_HORARIA, "pool.ntp.org", "time.google.com");
  while (time(nullptr) < 1700000000) delay(200);
  Serial.println("Hora lista. Pica el botón cuando cumplas tu propósito.");
}

void loop() {
  time_t ahora = time(nullptr);
  struct tm t;
  localtime_r(&ahora, &t);
  revisarMes(t);

  // Botón con antirrebote: un picón marca (o desmarca, si te equivocaste) el día de hoy
  static bool antes = HIGH;
  static unsigned long cambio = 0;
  bool ahoraBoton = digitalRead(PIN_BOTON);
  if (ahoraBoton != antes && millis() - cambio > 50) {
    cambio = millis();
    antes = ahoraBoton;
    if (ahoraBoton == LOW) {
      hechos ^= (1UL << (t.tm_mday - 1));
      guardar();
      bool marcado = (hechos >> (t.tm_mday - 1)) & 1;
      if (marcado) festejo(); else pitar(300, 150);
      Serial.print(marcado ? "¡Bien! Racha: " : "Desmarcado. Racha: ");
      Serial.print(racha(t.tm_mday));
      Serial.println(" días");
    }
  }

  pintar(t);
  delay(20);
}
