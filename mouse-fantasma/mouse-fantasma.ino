// Mouse fantasma — broma del Día de los Inocentes — Chispatrónica
// El ESP32 se presenta por Bluetooth (BLE) como un mouse. Cada 20 a 90 segundos, al azar,
// mueve el cursor unos poquitos pixeles; de vez en cuando hace un circulito.
// Úsalo sólo en una compu de la casa, con buena onda, y quítalo al terminar la broma.
// Código: github.com/RicardoGH29/chispatronica/tree/main/mouse-fantasma
//
// Cómo se usa:
// 1) Súbelo a un ESP32 (el clásico DevKit o un C3/S3: cualquiera con Bluetooth LE).
// 2) En la compu de tu víctima: Configuración > Bluetooth > Agregar dispositivo > "Mouse Logi".
// 3) Esconde el ESP32 con su cargador o una power bank (alcance típico: unos metros).
// 4) Para acabar la broma: quita "Mouse Logi" de los dispositivos Bluetooth o desconecta el ESP32.

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEHIDDevice.h>
#include <BLE2902.h>

// ---------- Ajustes ----------
const char *NOMBRE      = "Mouse Logi";  // cómo aparece en la lista de Bluetooth (que suene normal)
const int  ESPERA_MIN_S = 20;            // segundos mínimos entre travesuras
const int  ESPERA_MAX_S = 90;            // segundos máximos entre travesuras
const int  PIXELES      = 3;             // qué tanto se mueve en cada empujoncito
const int  PROB_CIRCULO = 15;            // % de veces que hace un circulito en lugar de un empujón
const bool MODO_PRUEBA  = false;         // true = una travesura cada 3 s (para probar)
// -----------------------------

const int PIN_LED = 2;  // LED de la placa: prende cuando está conectado

// Descriptor HID estándar de un mouse: 3 botones, movimiento X/Y y rueda (ID de reporte 1)
static const uint8_t MAPA_HID[] = {
  0x05, 0x01,  // Usage Page (Generic Desktop)
  0x09, 0x02,  // Usage (Mouse)
  0xA1, 0x01,  // Collection (Application)
  0x85, 0x01,  //   Report ID (1)
  0x09, 0x01,  //   Usage (Pointer)
  0xA1, 0x00,  //   Collection (Physical)
  0x05, 0x09,  //     Usage Page (Buttons)
  0x19, 0x01,  //     Usage Minimum (1)
  0x29, 0x03,  //     Usage Maximum (3)
  0x15, 0x00,  //     Logical Minimum (0)
  0x25, 0x01,  //     Logical Maximum (1)
  0x95, 0x03,  //     Report Count (3)
  0x75, 0x01,  //     Report Size (1)
  0x81, 0x02,  //     Input (Data, Variable, Absolute)
  0x95, 0x01,  //     Report Count (1)
  0x75, 0x05,  //     Report Size (5)
  0x81, 0x03,  //     Input (Constant) — relleno
  0x05, 0x01,  //     Usage Page (Generic Desktop)
  0x09, 0x30,  //     Usage (X)
  0x09, 0x31,  //     Usage (Y)
  0x09, 0x38,  //     Usage (Wheel)
  0x15, 0x81,  //     Logical Minimum (-127)
  0x25, 0x7F,  //     Logical Maximum (127)
  0x75, 0x08,  //     Report Size (8)
  0x95, 0x03,  //     Report Count (3)
  0x81, 0x06,  //     Input (Data, Variable, Relative)
  0xC0,        //   End Collection
  0xC0         // End Collection
};

BLEHIDDevice *hid;
BLECharacteristic *reporte;
bool conectado = false;
unsigned long proxima = 0;

class AlConectar : public BLEServerCallbacks {
  void onConnect(BLEServer *s) override {
    conectado = true;
    digitalWrite(PIN_LED, HIGH);
    Serial.println("Conectado: que empiece la broma");
  }
  void onDisconnect(BLEServer *s) override {
    conectado = false;
    digitalWrite(PIN_LED, LOW);
    Serial.println("Desconectado; vuelvo a anunciarme");
    BLEDevice::startAdvertising();
  }
};

// Manda un movimiento relativo (x, y en pixeles, de -127 a 127)
void mover(int8_t x, int8_t y) {
  uint8_t datos[4] = {0, (uint8_t)x, (uint8_t)y, 0};  // botones, X, Y, rueda
  reporte->setValue(datos, sizeof(datos));
  reporte->notify();
}

void empujoncito() {
  int dir = random(4);
  int8_t x = (dir == 0) ? PIXELES : (dir == 1) ? -PIXELES : 0;
  int8_t y = (dir == 2) ? PIXELES : (dir == 3) ? -PIXELES : 0;
  mover(x, y);
  Serial.printf("Empujoncito (%d, %d)\n", x, y);
}

void circulito() {
  // 24 pasitos alrededor de un círculo de ~25 pixeles de radio
  const int PASOS = 24;
  for (int i = 0; i < PASOS; i++) {
    float a = 2 * PI * i / PASOS;
    mover((int8_t)round(-6.5 * sin(a)), (int8_t)round(6.5 * cos(a)));
    delay(15);
  }
  Serial.println("Circulito");
}

void programarSiguiente() {
  long espera = MODO_PRUEBA ? 3 : random(ESPERA_MIN_S, ESPERA_MAX_S + 1);
  proxima = millis() + espera * 1000UL;
  Serial.printf("Siguiente travesura en %ld s\n", espera);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  randomSeed(esp_random());  // números al azar de verdad (ruido del radio)

  BLEDevice::init(NOMBRE);
  BLEServer *servidor = BLEDevice::createServer();
  servidor->setCallbacks(new AlConectar());

  hid = new BLEHIDDevice(servidor);
  reporte = hid->inputReport(1);  // el mismo ID de reporte que en MAPA_HID
  hid->manufacturer()->setValue("Chispatronica");
  hid->pnp(0x02, 0xe502, 0xa111, 0x0210);
  hid->hidInfo(0x00, 0x02);
  hid->reportMap((uint8_t *)MAPA_HID, sizeof(MAPA_HID));
  hid->startServices();
  hid->setBatteryLevel(87);  // una pila "creíble"

  // Emparejar con "bonding" para que la compu lo recuerde
  BLESecurity *seguridad = new BLESecurity();
  seguridad->setAuthenticationMode(ESP_LE_AUTH_BOND);

  BLEAdvertising *anuncio = servidor->getAdvertising();
  anuncio->setAppearance(0x03C2);  // apariencia: mouse
  anuncio->addServiceUUID(hid->hidService()->getUUID());
  anuncio->start();
  Serial.println("Anunciándome como mouse. Empareja \"Mouse Logi\" en la compu.");

  programarSiguiente();
}

void loop() {
  if (conectado && millis() >= proxima) {
    if (random(100) < PROB_CIRCULO) circulito();
    else empujoncito();
    programarSiguiente();
  }
  delay(20);
}
