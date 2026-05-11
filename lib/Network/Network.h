// =============================================================================
// Network.h
// WLAN-Verbindung und NTP-Zeitsynchronisation.
// =============================================================================
#pragma once

// Verbindet sich mit dem primären WLAN und fällt nach
// WIFI_MAX_RETRIES_PER_SSID auf das Fallback-WLAN zurück.
void InitWiFi();

// Holt die aktuelle Zeit vom NTP-Server und schreibt sie in die
// globalen Variablen timeinfo / currentHour / currentMonth.
void LocalTime();

// configTime() einmalig mit den Werten aus Config.h aufrufen
void SetupNtp();