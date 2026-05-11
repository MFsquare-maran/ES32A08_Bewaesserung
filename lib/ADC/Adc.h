#ifndef Adc_h
#define Adc_h

#include <Arduino.h>
#include "Adc_table.h"
#include <stdio.h>
#include <math.h>

#define Mean_Array_Size 100

#define Mean_Array_Size_oel 6



class Adc
{
private:
    uint8_t Pin_AI[4];
    uint8_t Pin_AV[4];

    uint16_t ADC_roh_V[4];
    uint16_t ADC_roh_I[4];

    uint16_t ADC_roh_V_array[4][100];
    uint16_t ADC_roh_I_array[4][100];

    float calculateMean(uint16_t arr[], int size);
    float linearInterpolation(float input, const float (*table)[2], uint8_t tableSize);

public:
    Adc(uint8_t Pin_AI0, uint8_t Pin_AI1, uint8_t Pin_AI2, uint8_t Pin_AI3, uint8_t Pin_AV0, uint8_t Pin_AV1, uint8_t Pin_AV2, uint8_t Pin_AV3);
    float read_I(uint8_t num);
    float read_V(uint8_t num);
    uint32_t read_OEL(void);
    float read_pressure(void);
    float read_bodenfeuchte(void);
    float read_temp(void);

    void task();
};

#endif
