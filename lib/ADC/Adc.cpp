#include "Adc.h"




Adc::Adc(uint8_t Pin_AI0, uint8_t Pin_AI1, uint8_t Pin_AI2, uint8_t Pin_AI3, uint8_t Pin_AV0, uint8_t Pin_AV1, uint8_t Pin_AV2, uint8_t Pin_AV3)
{
    Pin_AI[0] = Pin_AI0;
    Pin_AI[1] = Pin_AI1;
    Pin_AI[2] = Pin_AI2;
    Pin_AI[3] = Pin_AI3;

    Pin_AV[0] = Pin_AV0;
    Pin_AV[1] = Pin_AV1;
    Pin_AV[2] = Pin_AV2;
    Pin_AV[3] = Pin_AV3;

    analogReadResolution(12);
}

void Adc::task()
{
    for (uint8_t i = 0; i < 4; ++i)
    {
        for (uint8_t k = Mean_Array_Size - 1; k > 0; --k)
        {
            ADC_roh_I_array[i][k] = ADC_roh_I_array[i][k - 1];
        }

        ADC_roh_I_array[i][0] = analogRead(Pin_AI[i]);

        ADC_roh_I[i] = calculateMean(ADC_roh_I_array[i], Mean_Array_Size);
    }

    for (uint8_t i = 0; i < 2; ++i)
    {
        for (uint8_t k = Mean_Array_Size - 1; k > 0; --k)
        {
            ADC_roh_V_array[i][k] = ADC_roh_V_array[i][k - 1];
        }

        ADC_roh_V_array[i][0] = analogRead(Pin_AV[i]);

        ADC_roh_V[i] = calculateMean(ADC_roh_V_array[i], Mean_Array_Size);
    }
}

float Adc::read_I(uint8_t num) // zu float machen`!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
{
    float Adc_value = 0;

    Adc_value = static_cast<float>(ADC_roh_I[num]);

    if (num == 0)
    {
        return linearInterpolation(Adc_value, AI_0_tablePtr, AI_0_table_size);
    }

    if (num == 1)
    {
        return linearInterpolation(Adc_value, AI_1_tablePtr, AI_1_table_size);
    }

    if (num == 2)
    {
        return linearInterpolation(Adc_value, AI_2_tablePtr, AI_3_table_size);
    }

    if (num == 3)
    {
        return linearInterpolation(Adc_value, AI_3_tablePtr, AI_3_table_size);
    }

    return 0;
}

float Adc::read_V(uint8_t num) // zu float machen!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
{
    float Adc_value = 0;

    Adc_value = static_cast<float>(ADC_roh_V[num]);

    if (num == 0)
    {
        return linearInterpolation(Adc_value, AV_0_tablePtr, AV_0_table_size);
    }

    if (num == 1)
    {
        return linearInterpolation(Adc_value, AV_1_tablePtr, AV_1_table_size);
    }



    return 0;
}

float Adc::calculateMean(uint16_t arr[], int size)
{
    uint64_t sum = 0;

    // Calculate the sum of all elements in the array
    for (int i = 0; i < size; i++)
    {
        sum += arr[i];
    }

    // Calculate the mean
    uint16_t mean = sum / size;

    return mean;
}

float Adc::linearInterpolation(float input, const float (*table)[2], uint8_t tableSize)
{
    for (size_t i = 0; i < tableSize - 1; ++i)
    {
        if (input >= table[i][0] && input <= table[i + 1][0])
        {
            float x0 = table[i][0];
            float y0 = table[i][1];
            float x1 = table[i + 1][0];
            float y1 = table[i + 1][1];
            // Lineare Interpolationsformel
            return y0 + (y1 - y0) * (input - x0) / (x1 - x0);
        }
    }
    // Falls der Eingabewert außerhalb des Bereichs der Tabelle liegt, gib den letzten Wert zurück
    return table[tableSize - 1][1];
}

uint32_t Adc::read_OEL(void)
{
    constexpr float range = 2.0f;   // m
    constexpr float Imin  = 4.0f;   // mA
    constexpr float L     = 8.0f;   // Tanklänge
    constexpr float D     = 2.0f;   // Durchmesser
    constexpr float r     = D / 2.0f;

    static uint8_t pointer = 0;
    static bool initialized = false;

    static float current_Messungen[Mean_Array_Size_oel] = {0};

    float current;
    double sum = 0.0;

    // Strom messen und runden
    current = roundf(read_I(1) * 100.0f) / 100.0f;

    // Messwert speichern
    current_Messungen[pointer] = current;

    pointer++;

    if (pointer >= Mean_Array_Size_oel)
    {
        pointer = 0;
        initialized = true;
    }

    // Mittelwert berechnen
    uint8_t count = initialized ? Mean_Array_Size_oel : pointer;

    if (count == 0)
    {
        return 0;
    }

    for (uint8_t i = 0; i < count; i++)
    {
        sum += current_Messungen[i];
    }

    current = (float)(sum / count);

    // NaN prüfen
    if (isnan(current))
    {
        return 0;
    }

    // Höhe berechnen
    float h = (range / 16.0f) * (current - Imin) - 0.01f;

    // Begrenzen für acos() und sqrt()
    if (h < 0.0f)
    {
        h = 0.0f;
    }

    if (h > D)
    {
        h = D;
    }

    // Kreisabschnittsfläche berechnen
    float area =
        (r * r * acosf(1.0f - h / r)) -
        ((r - h) * sqrtf(D * h - h * h));

    // Volumen berechnen
    float volume = L * area * 1000.0f;

    // Sicherheitscheck
    if (volume < 0.0f || isnan(volume))
    {
        return 0;
    }

    return (uint32_t)volume;
}

float Adc::read_pressure(void)
{
    
    float range = 2.0; // m
    float Imin = 4.0;

    float current = read_I(0);

    // Check if current is NaN
    if (isnan(current))
    {
        return 0;
    }

    return ((range / 16 * (current - Imin)*1000));
}

float Adc::read_bodenfeuchte(void)
{

    float range = 100.0; // %
    float Umin = 0.0;

    float current = read_V(0);

    // Check if current is NaN
    if (isnan(current))
    {
        return 0;
    }

    return range / 10 * (current - Umin);
}

float Adc::read_temp(void)
{
    float T_min = -50.0;
    float T_max = 47.4;
    float range = abs(T_min-T_max); // %
    float Umin = 0.0;
    float offset = 1.9;

    float current = read_V(1);

    // Check if current is NaN
    if (isnan(current))
    {
        return 0;
    }

    return (range / 10 * (current - Umin) + T_min + offset);
}