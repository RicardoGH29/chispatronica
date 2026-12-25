// Las 12 campanadas a la hora exacta — Chispatrónica
// ESP32 + buzzer pasivo (o bocinita). Pide la hora a internet (NTP), cuenta los
// últimos 10 segundos del año con bips y a las 00:00:00 toca 12 campanadas,
// una por uva. Nada de depender de la tele atrasada.
// Código: github.com/RicardoGH29/chispatronica/tree/main/campanadas-ano-nuevo

#include <WiFi.h>
#include <time.h>
#include <sys/time.h>

// ---------- Ajustes ----------
const char *WIFI_NOMBRE  = "TU_WIFI";    // en el simulador Wokwi: "Wokwi-GUEST"
const char *WIFI_CLAVE   = "TU_CLAVE";   // en el simulador Wokwi: ""
const char *ZONA_HORARIA = "CST6";       // centro de México (UTC-6, sin horario de verano). Ver README.
const bool MODO_PRUEBA   = true;         // true = finge que la medianoche es 25 s después de prender
const int  SEG_ENTRE_CAMPANADAS = 3;     // segundos entre campanada y campanada (una uva cada una)
// -----------------------------

const int PIN_BOCINA = 25;  // buzzer PASIVO: + al GPIO 25, - a GND
const int PIN_LED    = 2;   // LED azul de la placa

time_t medianoche = 0;      // el momento objetivo, en segundos desde 1970 (UTC)

// Espera hasta que el reloj del ESP32 llegue al segundo "objetivo" (precisión de ~5 ms)
void esperarHasta(time_t objetivo) {
  while (true) {
    struct timeval tv;
    gettimeofday(&tv, nullptr);
    if (tv.tv_sec >= objetivo) return;
    delay(5);
  }
}

void bip() {
  digitalWrite(PIN_LED, HIGH);
  tone(PIN_BOCINA, 2000, 90);
  delay(100);
  digitalWrite(PIN_LED, LOW);
}

// "Ding-dong" de campana: nota alta corta y luego una más grave que se sostiene
void campanada() {
  digitalWrite(PIN_LED, HIGH);
  tone(PIN_BOCINA, 1319, 150);
  delay(160);
  tone(PIN_BOCINA, 880, 900);
  delay(900);
  noTone(PIN_BOCINA);
  digitalWrite(PIN_LED, LOW);
}

// Fanfarria cortita de "¡feliz año!"
void fiesta() {
  const int notas[]    = {523, 659, 784, 1047, 784, 1047};
  const int duracion[] = {120, 120, 120, 300, 120, 600};
  for (int i = 0; i < 6; i++) {
    tone(PIN_BOCINA, notas[i], duracion[i]);
    digitalWrite(PIN_LED, i % 2);
    delay(duracion[i] + 30);
  }
  noTone(PIN_BOCINA);
  digitalWrite(PIN_LED, LOW);
}

// Próximo 1 de enero a las 00:00:00 en tu zona horaria
time_t proximoAnioNuevo(time_t ahora) {
  struct tm t;
  localtime_r(&ahora, &t);
  struct tm m = {};
  m.tm_year  = t.tm_year + 1;  // años desde 1900
  m.tm_mon   = 0;              // enero
  m.tm_mday  = 1;
  m.tm_isdst = -1;
  return mktime(&m);           // mktime usa la zona de configTzTime
}

void imprimirHora(time_t momento) {
  struct tm t;
  localtime_r(&momento, &t);
  char txt[40];
  strftime(txt, sizeof(txt), "%d/%m/%Y %H:%M:%S", &t);
  Serial.print(txt);
}

void elegirObjetivo() {
  time_t ahora = time(nullptr);
  medianoche = MODO_PRUEBA ? ahora + 25 : proximoAnioNuevo(ahora);
  Serial.print("Campanadas programadas para: ");
  imprimirHora(medianoche);
  Serial.println(MODO_PRUEBA ? "  (modo prueba)" : "");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);

  Serial.print("Conectando a ");
  Serial.println(WIFI_NOMBRE);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NOMBRE, WIFI_CLAVE);
  while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print("."); }
  Serial.println(" listo");

  // Hora por NTP: servidores públicos ligados a relojes atómicos.
  // El ESP32 vuelve a sincronizar solo cada hora.
  configTzTime(ZONA_HORARIA, "pool.ntp.org", "time.google.com");
  Serial.print("Pidiendo la hora");
  while (time(nullptr) < 1700000000) { delay(300); Serial.print("."); }
  Serial.print(" ok: ");
  imprimirHora(time(nullptr));
  Serial.println();

  bip();
  elegirObjetivo();
}

void loop() {
  time_t ahora = time(nullptr);
  long falta = (long)(medianoche - ahora);

  // Mientras falte mucho, sólo muestra cuánto falta (cada minuto, o cada segundo en el último minuto)
  if (falta > 11) {
    static time_t ultimo = 0;
    if (ahora != ultimo && (falta <= 60 || falta % 60 == 0)) {
      ultimo = ahora;
      Serial.print("Faltan ");
      Serial.print(falta);
      Serial.println(" s");
    }
    delay(50);
    return;
  }

  // Cuenta regresiva: un bip en cada uno de los últimos 10 segundos
  for (int s = 10; s >= 1; s--) {
    if (medianoche - s < time(nullptr)) continue;  // si ya pasó ese segundo, sáltalo
    esperarHasta(medianoche - s);
    Serial.println(s);
    bip();
  }

  // ¡Las 12 campanadas! La primera justo a las 00:00:00
  for (int i = 0; i < 12; i++) {
    esperarHasta(medianoche + (time_t)i * SEG_ENTRE_CAMPANADAS);
    Serial.print("Uva ");
    Serial.println(i + 1);
    campanada();
  }

  delay(500);
  fiesta();
  Serial.println("¡Feliz año nuevo!");

  if (MODO_PRUEBA) {
    delay(5000);
  }
  elegirObjetivo();
}
