// =============================================================================
// Config.h
// Zentrale Konstanten: Server, NTP, MQTT, Loop-Timing, Default-Schwellen.
// Hier landen Werte, die zur Compile-Zeit feststehen. Laufzeit-Zustand
// gehört nach State.h.
// =============================================================================
#pragma once

#include <Arduino.h>
#include "Secrets.h"

// -----------------------------------------------------------------------------
// WLAN / ThingsBoard (Werte stammen aus Secrets.h)
// -----------------------------------------------------------------------------
inline constexpr const char* SSID_PRIMARY        = SSID1;
inline constexpr const char* PASSWORD_PRIMARY    = PW1;
inline constexpr const char* SSID_FALLBACK       = SSID2;
inline constexpr const char* PASSWORD_FALLBACK   = PW2;
inline constexpr const char* THINGSBOARD_SERVER  = TBSERVER;
inline constexpr const char* THINGSBOARD_TOKEN   = TBACCESSTOKEN;

inline constexpr uint16_t THINGSBOARD_PORT       = 1884U;
inline constexpr uint32_t MAX_MESSAGE_SIZE       = 1024U;

// -----------------------------------------------------------------------------
// NTP (Schweiz, UTC+1, +1 h Sommerzeit)
// -----------------------------------------------------------------------------
inline constexpr const char* NTP_SERVER          = "ch.pool.ntp.org";
inline constexpr long  GMT_OFFSET_SEC            = 3600;
inline constexpr int   DAYLIGHT_OFFSET_SEC       = 3600;

// -----------------------------------------------------------------------------
// Loop-Timing
// loop() läuft mit vTaskDelay(10 ms) -> 100 Ticks pro Sekunde.
// Daraus leiten sich alle Countdown-Werte der Bewässerungs-Statemachine ab.
// -----------------------------------------------------------------------------
inline constexpr int LOOP_TICKS_PER_SECOND       = 100;
inline constexpr int SECONDS_PER_MINUTE          = 60;
inline constexpr int TICKS_PER_MINUTE            = LOOP_TICKS_PER_SECOND
                                                 * SECONDS_PER_MINUTE;

// Alle 1000 Ticks (~10 s) wird der Fortschritt während Bewässerung gesendet
inline constexpr int PROGRESS_REPORT_INTERVAL    = 1000;

// -----------------------------------------------------------------------------
// Task-Intervalle (in Millisekunden)
// -----------------------------------------------------------------------------
inline constexpr uint32_t TB_PUSH_INTERVAL_MS    = 600UL * 1000UL; // 10 min
inline constexpr uint32_t TB_CONNECT_INTERVAL_MS = 60UL  * 1000UL; // 1 min
inline constexpr uint32_t TB_RPC_LOOP_MS         = 100;
inline constexpr uint32_t SERIAL_DEBUG_MS        = 5000;

// -----------------------------------------------------------------------------
// Default-Schwellen (per RPC zur Laufzeit überschreibbar)
// -----------------------------------------------------------------------------
inline constexpr float DEFAULT_SCHWELLE_TEMP         = 25.0f;
inline constexpr float DEFAULT_SCHWELLE_BODENFEUCHTE = 22.5f;
inline constexpr long  DEFAULT_BEW_TIME_MIN          = 30;

// -----------------------------------------------------------------------------
// WLAN-Reconnect-Verhalten
// -----------------------------------------------------------------------------
inline constexpr int WIFI_MAX_RETRIES_PER_SSID   = 20;   // ~10 s pro SSID
inline constexpr int WIFI_RETRY_DELAY_MS         = 500;