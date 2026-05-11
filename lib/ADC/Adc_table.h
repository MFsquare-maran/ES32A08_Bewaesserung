#include <Arduino.h>

#ifndef ADC_TABLE_H
#define ADC_TABLE_H

// I Eingänge ######################################################
// AI_0_table
extern const float AI_0_table[][2];
extern const float (*AI_0_tablePtr)[2];
extern const uint8_t AI_0_table_size;

// AI_1_table
extern const float AI_1_table[][2];
extern const float (*AI_1_tablePtr)[2];
extern const uint8_t AI_1_table_size;

// AI_2_table
extern const float AI_2_table[][2];
extern const float (*AI_2_tablePtr)[2];
extern const uint8_t AI_2_table_size;
// AI_3_table
extern const float AI_3_table[][2];
extern const float (*AI_3_tablePtr)[2];
extern const uint8_t AI_3_table_size;

// V Eingänge ######################################################
// AV_0_table
extern const float AV_0_table[][2];
extern const float (*AV_0_tablePtr)[2];
extern const uint8_t AV_0_table_size;

// AV_1_table
extern const float AV_1_table[][2];
extern const float (*AV_1_tablePtr)[2];
extern const uint8_t AV_1_table_size;

// AV_2_table
extern const float AV_2_table[][2];
extern const float (*AV_2_tablePtr)[2];
extern const uint8_t AV_2_table_size;

// AV_3_table
extern const float AV_3_table[][2];
extern const float (*AV_3_tablePtr)[2];
extern const uint8_t AV_3_table_size;

#endif