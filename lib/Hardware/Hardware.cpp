// =============================================================================
// Hardware.cpp
// Hier werden die Hardware-Objekte tatsächlich angelegt. Die Pin-Belegung
// kommt nach wie vor aus defines.h.
// =============================================================================
#include "Hardware.h"
#include "defines.h"

Outputs_SR Outputs(Outputs_DATA, Outputs_CLK, Outputs_LATCH, Outputs_OE);
Inputs_SR  Inputs_D(Inputs_DATA, Inputs_CLK, Inputs_LOAD);
Adc        adc(ADC_0, ADC_1, ADC_2, ADC_3, ADC_4, ADC_5, ADC_6, ADC_7);

Button Button_0(Button0);
Button Button_1(Button1);
Button Button_2(Button2);
Button Button_3(Button3);