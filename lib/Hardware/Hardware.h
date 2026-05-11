// =============================================================================
// Hardware.h
// Zentrale Hardware-Objekte (Schieberegister, ADC, Buttons). Werden in
// Hardware.cpp instanziiert und überall sonst per extern eingebunden.
// =============================================================================
#pragma once

#include "Outputs_SR.h"
#include "Inputs_SR.h"
#include "Adc.h"
#include "Button.h"

extern Outputs_SR Outputs;
extern Inputs_SR  Inputs_D;
extern Adc        adc;

extern Button Button_0;
extern Button Button_1;
extern Button Button_2;
extern Button Button_3;