// =============================================================================
// State.h
// Globale Laufzeit-Zustände der Anwendung. Definitionen liegen in State.cpp,
// hier nur extern-Deklarationen. So weiß jedes Modul, woher die Variablen
// kommen, und sie existieren genau einmal im Programm.
// =============================================================================
#pragma once

#include <Arduino.h>
#include <time.h>

// -----------------------------------------------------------------------------
// Bewässerungs-Statemachine
// -----------------------------------------------------------------------------
enum class IrrigationState : uint8_t {
  Standby,
  Bewaessern
};

extern IrrigationState currentStatus_bew;

// -----------------------------------------------------------------------------
// Steuerungs-Flags (per RPC oder Taster setzbar)
// -----------------------------------------------------------------------------
extern int  automatik;       // 0 = manuell, 1 = Automatik
extern int  bewaesserung;    // 0 = aus,     1 = ein

// -----------------------------------------------------------------------------
// Countdown und Konfigurationswerte
// -----------------------------------------------------------------------------
extern long  bew_cnt;                 // Countdown in Loop-Ticks
extern long  bew_time;                // Bewässerungsdauer [min]
extern float schwelle_temp;           // Schwelle Temperatur [°C]
extern float schwelle_bodenfeuchte;   // Schwelle Bodenfeuchte [%]

// -----------------------------------------------------------------------------
// Zeit (von NTP gefüllt)
// -----------------------------------------------------------------------------
extern struct tm timeinfo;
extern int       currentHour;
extern int       currentMonth;