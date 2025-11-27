/*
 * Proyecto: Escáner de equipos electrónicos con ESP32 usando BLE
 *
 * Funciones:
 *  - Escanea dispositivos BLE cercanos.
 *  - Extrae nombre, MAC, RSSI y otros datos básicos.
 *  - Clasifica el tipo de equipo según el nombre (heurística).
 *  - Muestra todos los resultados en el Monitor Serie del Arduino IDE.
 *  - Presenta un resumen final con conteo por tipo de dispositivo.
 */

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

// Tiempo de escaneo en segundos
const int SCAN_TIME = 5;

// Objeto global de escaneo BLE
BLEScan *pBLEScan;

// Contadores de tipos de dispositivos
int countSmartphone       = 0;
int countHeadphones       = 0;
int countWatch            = 0;
int countSpeaker          = 0;
int countEmbedded         = 0;
int countGeneric          = 0;
int countNoName           = 0;

/**
 * @brief Clasifica el tipo de dispositivo según el nombre (heurística simple).
 */
String classifyDeviceType(const String &name) {
  if (name.length() == 0 || name == "(sin nombre)") {
    countNoName++;
    return "Sin nombre / desconocido";
  }

  String lower = name;
  lower.toLowerCase();

  if (lower.indexOf("iphone") >= 0 || lower.indexOf("galaxy") >= 0 ||
      lower.indexOf("phone") >= 0 || lower.indexOf("redmi") >= 0 ||
      lower.indexOf("xiaomi") >= 0 || lower.indexOf("huawei") >= 0) {
    countSmartphone++;
    return "Smartphone";
  }

  if (lower.indexOf("buds") >= 0 || lower.indexOf("headset") >= 0 ||
      lower.indexOf("earbud") >= 0 || lower.indexOf("ear") >= 0 ||
      lower.indexOf("headphone") >= 0) {
    countHeadphones++;
    return "Auriculares / Audífonos";
  }

  if (lower.indexOf("watch") >= 0 || lower.indexOf("band") >= 0 ||
      lower.indexOf("fit") >= 0) {
    countWatch++;
    return "Reloj / Banda inteligente";
  }

  if (lower.indexOf("speaker") >= 0 || lower.indexOf("parlante") >= 0 ||
      lower.indexOf("sound") >= 0) {
    countSpeaker++;
    return "Parlante Bluetooth";
  }

  if (lower.indexOf("esp32") >= 0 || lower.indexOf("esp-") >= 0 ||
      lower.indexOf("arduino") >= 0) {
    countEmbedded++;
    return "Módulo embebido (ESP32/Arduino)";
  }

  countGeneric++;
  return "Dispositivo genérico / tipo desconocido";
}

void printTableHeader() {
  Serial.println(F("================================================================================================================"));
  Serial.println(F(" # |           NOMBRE            |       MAC        |  RSSI (dBm) | TIPO ESTIMADO"));
  Serial.println(F("----------------------------------------------------------------------------------------------------------------"));
}

void printTableSeparator() {
  Serial.println(F("----------------------------------------------------------------------------------------------------------------"));
}

/**
 * Detecta fabricante y tipo probable basado en MAC OUI.
 */
String classifyByMAC(const String &mac) {
  String macUpper = mac;
  macUpper.toUpperCase();

  // OUI conocidos (primeros 3 bytes)
  if (macUpper.startsWith("DC:0B:34") || macUpper.startsWith("D4:63:C6") || macUpper.startsWith("00:16:6C")) {
    return "Samsung / Smartphone probable";
  }

  if (macUpper.startsWith("24:0A:C4") || macUpper.startsWith("AC:87:A3") || macUpper.startsWith("F4:F9:F3")) {
    return "Apple / iPhone probable";
  }

  if (macUpper.startsWith("64:CC:2E") || macUpper.startsWith("40:31:3C") || macUpper.startsWith("3C:2E:FF")) {
    return "Xiaomi / Smartphone probable";
  }

  if (macUpper.startsWith("AC:9B:0A") || macUpper.startsWith("00:1A:7D")) {
    return "JBL / Parlante Bluetooth";
  }

  if (macUpper.startsWith("70:EE:50") || macUpper.startsWith("24:6F:28")) {
    return "ESP32 / Módulo IoT";
  }

  if (macUpper.startsWith("00:1B:66") || macUpper.startsWith("54:46:6B")) {
    return "Sony / Audífonos o Parlante";
  }

  if (macUpper.startsWith("C0:EE:FB") || macUpper.startsWith("74:C6:3B")) {
    return "Huawei / Smartphone probable";
  }

  return "Fabricante desconocido / tipo no identificado";
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}

  Serial.println();
  Serial.println(F("===== ESCÁNER DE EQUIPOS ELECTRÓNICOS CON ESP32 (BLE) ====="));
  Serial.println(F("Inicializando BLE..."));

  BLEDevice::init("ESP32_BLE_Scanner");

  pBLEScan = BLEDevice::getScan();
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(80);

  Serial.println(F("BLE inicializado correctamente."));
}

void loop() {
  Serial.println();
  Serial.print(F("Iniciando escaneo BLE por "));
  Serial.print(SCAN_TIME);
  Serial.println(F(" segundos..."));

  // Reiniciar contadores
  countSmartphone = countHeadphones = countWatch = 0;
  countSpeaker = countEmbedded = countGeneric = countNoName = 0;

  // Realizar escaneo → devuelve un puntero
  BLEScanResults *foundDevices = pBLEScan->start(SCAN_TIME, false);
  int deviceCount = foundDevices->getCount();

  Serial.print(F("Dispositivos encontrados: "));
  Serial.println(deviceCount);
  Serial.println();

  if (deviceCount == 0) {
    Serial.println(F("No se encontraron dispositivos BLE. Intente acercar más dispositivos o activar Bluetooth en el celular."));
    pBLEScan->clearResults();
    delay(5000);
    return;
  }

  printTableHeader();

  for (int i = 0; i < deviceCount; i++) {
    BLEAdvertisedDevice device = foundDevices->getDevice(i);

    // Obtener nombre y MAC como String (NO std::string)
    String name = device.getName().c_str();
    if (name.length() == 0) name = "(sin nombre)";

    String addr = device.getAddress().toString().c_str();
    int rssi    = device.getRSSI();

    String tipo;

      if (name == "(sin nombre)") {
        // Clasificación alternativa por MAC
        tipo = classifyByMAC(addr);
      } else {
        // Clasificación normal por nombre
        tipo = classifyDeviceType(name);
      }


    // Imprimir fila
    Serial.print(" ");
    Serial.print(i + 1);
    Serial.print(" | ");

    String namePadded = name;
    if (namePadded.length() > 25) namePadded = namePadded.substring(0, 25);
    while (namePadded.length() < 25) namePadded += " ";
    Serial.print(namePadded);
    Serial.print(" | ");

    Serial.print(addr);
    Serial.print(" | ");

    Serial.print(rssi);
    Serial.print("        | ");

    Serial.println(tipo);

    if (device.haveServiceUUID()) {
      Serial.print(F("    UUID de servicio principal: "));
      Serial.println(device.getServiceUUID().toString().c_str());
    }
    if (device.haveTXPower()) {
      Serial.print(F("    TX Power: "));
      Serial.print(device.getTXPower());
      Serial.println(F(" dBm"));
    }

    printTableSeparator();
  }

  // Resumen
  Serial.println();
  Serial.println(F("RESUMEN DE DISPOSITIVOS DETECTADOS POR TIPO:"));
  Serial.print(F("  Smartphones:                ")); Serial.println(countSmartphone);
  Serial.print(F("  Auriculares / Audífonos:    ")); Serial.println(countHeadphones);
  Serial.print(F("  Relojes / Bandas:           ")); Serial.println(countWatch);
  Serial.print(F("  Parlantes Bluetooth:        ")); Serial.println(countSpeaker);
  Serial.print(F("  Módulos embebidos:          ")); Serial.println(countEmbedded);
  Serial.print(F("  Genéricos / desconocidos:   ")); Serial.println(countGeneric);
  Serial.print(F("  Sin nombre (no advertising):")); Serial.println(countNoName);

  Serial.println();
  Serial.println(F("Escaneo terminado. Esperando 5 segundos para el siguiente barrido..."));

  pBLEScan->clearResults();
  delay(5000);
}
