// =============================================================================
// Irrigation.h
// Statemachine der Bewässerungssteuerung. Wird einmal pro loop()-Zyklus
// (~10 ms) aufgerufen.
// =============================================================================
#pragma once

// Statemachine ausführen. Erwartet, dass der Aufrufer den 10-ms-Takt
// einhält (Loop-Ticks-Konstanten in Config.h).
void steuerung_bew();