// =============================================================================
// Irrigation.cpp
// Statemachine der Bewässerung.
//
// Verhalten ist identisch zum Original-Code:
//   STANDBY:    Relais aus, auf Auslöser warten
//                 - Automatik:  T <= Schwelle && Boden <= Schwelle
//                 - Manuell:    Tasterflanke ODER bewaesserung==1 (von TB)
//   BEWAESSERN: Relais an, Countdown läuft
//                 - Abbruch bei bew_cnt==0, Tasterflanke oder bewaesserung==0
//
// Geändert ggü. Original (rein kosmetisch, ohne Logikänderung):
//   - enum class IrrigationState statt #define-Konstanten
//   - TICKS_PER_MINUTE statt magischer "100 * 60"
//   - Doppelter Auslöser-Block durch lokale Helper start_irrigation()
//     zusammengeführt
// =============================================================================
#include "Irrigation.h"

#include <Arduino.h>

#include "Config.h"
#include "State.h"
#include "Hardware.h"
#include "TbClient.h"
#include "defines.h"   // ON, OFF

// -----------------------------------------------------------------------------
// Bewässerung starten: setzt Countdown, wechselt in BEWAESSERN, meldet an TB.
// Wird aus beiden Auslöser-Pfaden in STANDBY aufgerufen.
// -----------------------------------------------------------------------------
static void start_irrigation(const char* reason) {
  bew_cnt = bew_time * TICKS_PER_MINUTE;
  currentStatus_bew = IrrigationState::Bewaessern;
  bewaesserung = 1;
  tb.sendTelemetryData("bew_cnt", 0);
  tb.sendAttributeData("Bew_status", bewaesserung);
  Serial.print("Bewaesserung An (");
  Serial.print(reason);
  Serial.println(")");
}

// -----------------------------------------------------------------------------
// Bewässerung beenden: wechselt zurück nach STANDBY, meldet an TB.
// -----------------------------------------------------------------------------
static void stop_irrigation() {
  currentStatus_bew = IrrigationState::Standby;
  bewaesserung = 0;
  tb.sendTelemetryData("bew_cnt", 0);
  tb.sendAttributeData("Bew_status", bewaesserung);
  Serial.println("Bewaesserung Aus");
}

// -----------------------------------------------------------------------------
// Alle drei Bewässerungs-Relais gleichzeitig schalten.
// -----------------------------------------------------------------------------
static void set_all_relays(bool on) {
  Outputs.set_Relay(1, on ? ON : OFF);
  Outputs.set_Relay(2, on ? ON : OFF);
  Outputs.set_Relay(3, on ? ON : OFF);
}

// -----------------------------------------------------------------------------
// Bedingung für Automatikstart
// -----------------------------------------------------------------------------
static bool automatik_ausloeser() {
  return automatik == 1
      && adc.read_temp()         <= schwelle_temp
      && adc.read_bodenfeuchte() <= schwelle_bodenfeuchte;
}

// -----------------------------------------------------------------------------
// Bedingung für manuellen Start: Tasterflanke oder TB-Befehl
// -----------------------------------------------------------------------------
static bool manuell_ausloeser() {
  return Inputs_D.read_posflanke(0) || bewaesserung == 1;
}

// -----------------------------------------------------------------------------
// Bedingung für Abbruch: Zeit abgelaufen, Taster oder TB-Befehl
// -----------------------------------------------------------------------------
static bool abbruch_bedingung() {
  return bew_cnt == 0
      || Inputs_D.read_posflanke(0)
      || bewaesserung == 0;
}

// -----------------------------------------------------------------------------
// Fortschritt alle PROGRESS_REPORT_INTERVAL Ticks senden
// -----------------------------------------------------------------------------
static void report_progress_if_due() {
  if (bew_cnt % PROGRESS_REPORT_INTERVAL != 0) return;

  const long total    = bew_time * TICKS_PER_MINUTE;
  const float progress = 100.0f * (total - bew_cnt) / total;
  tb.sendTelemetryData("bew_cnt", progress);
  tb.sendAttributeData("Bew_status", bewaesserung);
  Serial.print("Fortschritt = "); Serial.print(progress); Serial.println(" %");
  Serial.print("bew_cnt = ");     Serial.println(bew_cnt);
}

// =============================================================================
// Statemachine
// =============================================================================
void steuerung_bew() {
  switch (currentStatus_bew) {

    case IrrigationState::Standby: {
      set_all_relays(false);

      // Counter für die nächste Bewässerung vorbereiten
      bew_cnt = bew_time * TICKS_PER_MINUTE;

      if (automatik_ausloeser()) {
        start_irrigation("Automatik");
      } else if (manuell_ausloeser()) {
        start_irrigation("Manuell/TB");
      }
      break;
    }

    case IrrigationState::Bewaessern: {
      set_all_relays(true);
      bew_cnt--;
      report_progress_if_due();

      if (abbruch_bedingung()) {
        stop_irrigation();
      }
      break;
    }
  }
}