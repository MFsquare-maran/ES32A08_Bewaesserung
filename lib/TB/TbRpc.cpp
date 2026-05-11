// =============================================================================
// TbRpc.cpp
// Alle RPC-Callbacks für ThingsBoard. Die Get/Set-Paare sind hochgradig
// repetitiv, daher per Makro generiert. Die Logik ist 1:1 identisch zur
// ursprünglichen ausgeschriebenen Form:
//   - get  : aktuellen Wert ins response-Objekt schreiben
//   - set  : data nach <Type> casten, in Variable schreiben, response setzen
//   - in beiden Fällen Debug-Ausgabe über Serial
//
// Falls man später eine Variable Spezialbehandlung braucht (Clamping,
// Validierung, ...), kann man die betroffene Funktion einfach von Hand
// ausschreiben und aus dem Makro herausnehmen.
// =============================================================================
#include "TbRpc.h"
#include "State.h"

// -----------------------------------------------------------------------------
// Makro: erzeugt getState_<name> und setState_<name>
// -----------------------------------------------------------------------------
#define DEFINE_RPC_GETSET(name, var, type, label)                              \
  static void getState_##name(const JsonVariantConst &data,                    \
                              JsonDocument &response) {                        \
    (void)data;                                                                \
    response.set(var);                                                         \
    Serial.print(label " = "); Serial.println(var);                            \
  }                                                                            \
  static void setState_##name(const JsonVariantConst &data,                    \
                              JsonDocument &response) {                        \
    var = (type)data;                                                          \
    response.set(var);                                                         \
    Serial.print(label " = "); Serial.println(var);                            \
  }

// -----------------------------------------------------------------------------
// Die 5 Get/Set-Paare (10 Callbacks insgesamt)
// -----------------------------------------------------------------------------
DEFINE_RPC_GETSET(bew,              bewaesserung,          int,   "Bewaesserung")
DEFINE_RPC_GETSET(time,             bew_time,              long,  "BEW_time")
DEFINE_RPC_GETSET(temp_schwelle,    schwelle_temp,         float, "Schwelle_temp")
DEFINE_RPC_GETSET(bodenf_schwelle,  schwelle_bodenfeuchte, float, "Schwelle_bodenfeuchte")
DEFINE_RPC_GETSET(automatik,        automatik,             int,   "Automatik")

// -----------------------------------------------------------------------------
// Subscription-Array (wird vom task_tb_rpc abonniert)
// -----------------------------------------------------------------------------
const std::array<RPC_Callback, RPC_CALLBACK_COUNT> rpc_callbacks = {
  RPC_Callback{"getState_bew",             getState_bew},
  RPC_Callback{"setState_bew",             setState_bew},
  RPC_Callback{"getState_time",            getState_time},
  RPC_Callback{"setState_time",            setState_time},
  RPC_Callback{"getState_temp_schwelle",   getState_temp_schwelle},
  RPC_Callback{"setState_temp_schwelle",   setState_temp_schwelle},
  RPC_Callback{"getState_bodenf_schwelle", getState_bodenf_schwelle},
  RPC_Callback{"setState_bodenf_schwelle", setState_bodenf_schwelle},
  RPC_Callback{"getState_automatik",       getState_automatik},
  RPC_Callback{"setState_automatik",       setState_automatik}
};