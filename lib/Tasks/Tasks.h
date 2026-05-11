// =============================================================================
// Tasks.h
// Alle FreeRTOS-Task-Funktionen. Werden in setup() per xTaskCreate gestartet.
// =============================================================================
#pragma once

void task_tb_push(void *parameters);
void task_tb_rpc(void *parameters);
void task_tb_connect(void *parameters);

void task_ADC(void *parameters);
void task_SR_Outputs(void *parameters);
void task_SR_Inputs_D(void *parameters);
void task_Buttons(void *parameters);
void task_serial(void *parameters);