// =============================================================================
// Network.cpp
// Implementation von WLAN-Verbindungsaufbau und NTP-Synchronisation.
// =============================================================================
#include "Network.h"

#include <Arduino.h>
#include <WiFi.h>
#include <time.h>

#include "Config.h"
#include "State.h"
#include "defines.h"   // PWRLED, ON, OFF

// -----------------------------------------------------------------------------
// Versucht, eine Verbindung mit einer bestimmten SSID aufzubauen.
// Bricht nach WIFI_MAX_RETRIES_PER_SSID Versuchen ab.
// Gibt true zurück, wenn die Verbindung steht.
// -----------------------------------------------------------------------------
static bool tryConnect(const char* ssid, const char* password) {
  Serial.println();
  Serial.print("Verbinde mit "); Serial.println(ssid);
  WiFi.begin(ssid, password);

  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < WIFI_MAX_RETRIES_PER_SSID) {
    retries++;
    delay(WIFI_RETRY_DELAY_MS);
    Serial.print(".");
    digitalWrite(PWRLED, !digitalRead(PWRLED));   // LED blinkt
  }
  return WiFi.status() == WL_CONNECTED;
}

void InitWiFi() {
  // Erst primär, dann Fallback
  if (!tryConnect(SSID_PRIMARY, PASSWORD_PRIMARY)) {
    tryConnect(SSID_FALLBACK, PASSWORD_FALLBACK);
  }

  // Power-LED je nach Verbindungsstatus (LED ist invertiert)
  digitalWrite(PWRLED, WiFi.status() == WL_CONNECTED ? !ON : !OFF);

  Serial.println("\nWLAN verbunden");
  Serial.println("IP-Adresse: ");
  Serial.println(WiFi.localIP());
}

void SetupNtp() {
  configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER);
}

void LocalTime() {
  while (!getLocalTime(&timeinfo)) {
    Serial.println("Warte auf NTP...");
    delay(500);
  }
  currentHour  = timeinfo.tm_hour;
  currentMonth = timeinfo.tm_mon + 1;   // tm_mon ist 0-basiert
}