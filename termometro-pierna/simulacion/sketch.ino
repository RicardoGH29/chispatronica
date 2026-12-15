/*
  Termómetro para la pierna (o el pavo) de Nochebuena — Chispatrónica ⚡
  ESP32 + sonda con termopar tipo K + módulo MAX6675 + aviso por Telegram

  *** VERSIÓN PARA EL SIMULADOR WOKWI ***
  Wokwi no trae MAX6675, así que la temperatura sale de un potenciómetro
  en el GPIO 34 (0 a 100 °C). Mueve la perilla para "cocinar".
  Si no pones tu token de Telegram, los mensajes salen en el monitor serie.

  Qué hace:
    - Lee la temperatura por dentro de la carne cada segundo.
    - Te manda un Telegram cuando faltan 5 °C y otro cuando ya llegó.
    - Si la sonda se desconecta, también te avisa.

  Temperaturas (USDA/FSIS, medidas en lo más grueso, sin tocar el hueso):
    Cerdo en pieza (pierna, lomo): 63 °C y 3 minutos de reposo.
    Pavo y pollo: 74 °C.

  Librerías (Administrador de librerías del IDE de Arduino):
    "MAX6675 library" (de Adafruit).
  Tarjeta: "ESP32 Dev Module" (paquete esp32 de Espressif).

  Conexiones (módulo MAX6675 -> ESP32):
    VCC -> 3V3      GND -> GND
    SCK -> GPIO 18  CS  -> GPIO 5
    SO  -> GPIO 19
  La sonda del termopar se atornilla al módulo: + y - (si marca al revés,
  la temperatura baja cuando calientas: voltea los cables).

  IMPORTANTE: al horno sólo entra la sonda. El ESP32 y el MAX6675 se
  quedan afuera; el cable de la sonda debe ser de fibra de vidrio o malla
  metálica (los de plástico se derriten).
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// ---------- Cambia esto ----------
const char *WIFI_NOMBRE = "Wokwi-GUEST";
const char *WIFI_CLAVE  = "";
const char *TELEGRAM_TOKEN = "TU_TOKEN_DEL_BOT";  // te lo da @BotFather
const char *TELEGRAM_CHAT  = "TU_CHAT_ID";        // te lo da @userinfobot
const float META = 63.0;        // cerdo 63, pavo 74
const float AVISO_ANTES = 5.0;  // te avisa cuando falten estos grados
const char *QUE_COCINAS = "la pierna";
// ---------------------------------

#define PIN_SCK  18
#define PIN_CS    5
#define PIN_SO   19

// En el simulador: potenciómetro en lugar del MAX6675
#define PIN_POT 34
float leerTemperatura() {
  return analogRead(PIN_POT) * 100.0 / 4095.0;
}

// Promedio de las últimas lecturas para que no brinque
const int N = 5;
float lecturas[N];
int indice = 0, llenas = 0;

bool avisoPrevio = false;
bool avisoListo = false;
bool avisoSonda = false;

// Telegram pide el texto codificado como en una URL
String codificar(const String &txt) {
  String r;
  const char *hex = "0123456789ABCDEF";
  for (size_t i = 0; i < txt.length(); i++) {
    uint8_t c = txt[i];
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
      r += (char)c;
    } else {
      r += '%';
      r += hex[c >> 4];
      r += hex[c & 15];
    }
  }
  return r;
}

bool telegram(const String &mensaje) {
  Serial.println("[Telegram] " + mensaje);
  if (String(TELEGRAM_TOKEN).startsWith("TU_")) return true;  // sin token: sólo al monitor serie
  if (WiFi.status() != WL_CONNECTED) return false;
  WiFiClientSecure cliente;
  cliente.setInsecure();  // sencillo: no revisa el certificado (ver README)
  HTTPClient http;
  String url = String("https://api.telegram.org/bot") + TELEGRAM_TOKEN + "/sendMessage";
  if (!http.begin(cliente, url)) return false;
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  String cuerpo = String("chat_id=") + TELEGRAM_CHAT + "&text=" + codificar(mensaje);
  int codigo = http.POST(cuerpo);
  http.end();
  Serial.printf("Telegram -> %d\n", codigo);
  return codigo == 200;
}

void conectarWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NOMBRE, WIFI_CLAVE, 6);
  Serial.print("Conectando al wifi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.print("\nConectado: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  delay(500);  // el MAX6675 necesita un momento al encender
  conectarWifi();
  telegram(String("Termómetro listo 🔥 Te aviso cuando ") + QUE_COCINAS + " llegue a " + String(META, 0) + " °C.");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) conectarWifi();

  float t = leerTemperatura();

  if (isnan(t)) {
    Serial.println("Sonda desconectada");
    if (!avisoSonda) avisoSonda = telegram("⚠️ Revisa la sonda: parece desconectada.");
    delay(1000);
    return;
  }
  avisoSonda = false;

  lecturas[indice] = t;
  indice = (indice + 1) % N;
  if (llenas < N) llenas++;
  float suma = 0;
  for (int i = 0; i < llenas; i++) suma += lecturas[i];
  float promedio = suma / llenas;

  Serial.printf("Temperatura: %.2f °C (promedio %.1f)\n", t, promedio);

  if (llenas == N) {
    if (!avisoPrevio && promedio >= META - AVISO_ANTES) {
      avisoPrevio = telegram(String("Ya casi: ") + QUE_COCINAS + " va en " + String(promedio, 1) + " °C.");
    }
    if (!avisoListo && promedio >= META) {
      avisoListo = telegram(String("✅ ¡Ya quedó ") + QUE_COCINAS + "! " + String(promedio, 1) +
                            " °C por dentro. Sácala y déjala reposar 3 minutos.");
    }
    // Si vuelve a enfriarse (nueva cocción), se rearman los avisos
    if (promedio < 40) {
      avisoPrevio = false;
      avisoListo = false;
    }
  }

  delay(1000);  // el MAX6675 tarda ~0.22 s por lectura; 1 s sobra
}
