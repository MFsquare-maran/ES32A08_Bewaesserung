// =============================================================================
// State.cpp
// Konkrete Definitionen der globalen Variablen. Default-Werte stammen
// aus Config.h, damit Konstanten und Startwerte zentral bleiben.
// =============================================================================
#include "State.h"
#include "Config.h"

IrrigationState currentStatus_bew = IrrigationState::Standby;

int  automatik    = 0;
int  bewaesserung = 0;

long  bew_cnt              = 0;
long  bew_time             = DEFAULT_BEW_TIME_MIN;
float schwelle_temp        = DEFAULT_SCHWELLE_TEMP;
float schwelle_bodenfeuchte= DEFAULT_SCHWELLE_BODENFEUCHTE;

struct tm timeinfo;
int       currentHour  = 0;
int       currentMonth = 0;