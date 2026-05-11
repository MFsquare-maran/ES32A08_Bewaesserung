// =============================================================================
// TbClient.cpp
// Definitionen für tb-Objekt, MQTT-Client, Mutex, Updater.
// =============================================================================
#include "TbClient.h"
#include "Network.h"

WiFiClient           wifiClient;
Arduino_MQTT_Client  mqttClient(wifiClient);
TbType               tb(mqttClient, MAX_MESSAGE_SIZE);
FirmwareUpdater      updater;
SemaphoreHandle_t    tb_mutex = nullptr;

void InitTB() {
  Serial.print("Verbinde mit: ");
  Serial.print(THINGSBOARD_SERVER);
  Serial.print(" mit Token ");
  Serial.println(THINGSBOARD_TOKEN);

  if (!tb.connect(THINGSBOARD_SERVER, THINGSBOARD_TOKEN, THINGSBOARD_PORT)) {
    Serial.println("Verbindung zu ThingsBoard fehlgeschlagen");
  }
}

void reconnect() {
  if (WiFi.status() != WL_CONNECTED) InitWiFi();
  if (!tb.connected())               InitTB();
}