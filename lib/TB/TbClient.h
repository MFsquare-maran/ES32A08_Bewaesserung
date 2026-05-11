// =============================================================================
// TbClient.h
// Kapselt das ThingsBoard-Client-Objekt, den zugehörigen Mutex und den
// OTA-Updater. Alle Module, die auf tb zugreifen, ziehen sich dieses
// Header rein und nutzen den Mutex.
// =============================================================================
#pragma once

#include <Arduino_MQTT_Client.h>
#include <ThingsBoard.h>
#include <WiFi.h>

#include "FirmwareUpdater.h"
#include "Config.h"

// Template-Parameter <MaxFieldsAmount, MaxAttributes, MaxRPC, MaxSharedAttr>
// MaxRPC = 12 (10 Callbacks + Reserve nach Reconnects)
using TbType = ThingsBoardSized<32, 10, 12, 8>;

extern WiFiClient           wifiClient;
extern Arduino_MQTT_Client  mqttClient;
extern TbType               tb;
extern FirmwareUpdater      updater;
extern SemaphoreHandle_t    tb_mutex;

// Verbindung zu ThingsBoard aufbauen (blockierend, blockierfrei retry'bar)
void InitTB();

// Stellt sicher, dass WLAN und tb verbunden sind. Wird von den Tasks
// vor jedem Zugriff aufgerufen.
void reconnect();