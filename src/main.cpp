// =============================================================================
// main.cpp
// Einstiegspunkt der Bewässerungssteuerung. Hier passiert nur noch:
//   - Mutex anlegen
//   - Hardware initialisieren
//   - Netz / NTP / ThingsBoard hochfahren
//   - Alle Tasks starten
//   - In loop() die Bewässerungs-Statemachine + 7-Segment-Anzeige bedienen
//
// Sämtliche Logik liegt in den Modulen:
//   Config.h     - Konstanten
//   State.*      - globale Variablen
//   Hardware.*   - HW-Objekte (SR, ADC, Buttons)
//   Network.*    - WLAN + NTP
//   TbClient.*   - ThingsBoard-Verbindung + Mutex
//   TbRpc.*      - RPC-Callbacks
//   Irrigation.* - Statemachine
//   Tasks.*      - alle FreeRTOS-Tasks
// =============================================================================
#include <Arduino.h>

#include "Config.h"
#include "State.h"
#include "Hardware.h"
#include "Network.h"
#include "TbClient.h"
#include "Irrigation.h"
#include "Tasks.h"
#include "defines.h"   // PWRLED, LED_BUILTIN, ON, OFF

void setup() {
  tb_mutex = xSemaphoreCreateMutex();

  Serial.begin(9600);


    Serial.println("╔══════════════════════════════╗");
    Serial.println("║   CAI_Bewaeserung            ║");
    Serial.println("╚══════════════════════════════╝");
    Serial.print("Firmware Version: ");
    Serial.println(FW_VERSION);

  pinMode(PWRLED,      OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, OFF);

  InitWiFi();
  Serial.println("WLAN verbunden");

  InitTB();
  Serial.println("ThingsBoard verbunden");

  SetupNtp();
  LocalTime();
  Serial.println("NTP synchronisiert");

  // -------------------------------------------------------------------------
  // RPC-Subscription erfolgt im task_tb_rpc (mit Unsubscribe vor jedem
  // Subscribe). Hier in setup() bewusst kein Subscribe-Aufruf.
  // -------------------------------------------------------------------------

  // Hardware-Tasks (laufen unabhängig von tb)
  xTaskCreate(task_ADC,         "Task ADC",        5000, NULL, 10, NULL);
  xTaskCreate(task_SR_Outputs,  "Task SR Outputs", 1000, NULL,  9, NULL);
  xTaskCreate(task_SR_Inputs_D, "Task SR Inputs",  1000, NULL,  8, NULL);
  xTaskCreate(task_Buttons,     "Task Buttons",    1000, NULL,  5, NULL);
  //xTaskCreate(task_tb_connect, "Task tb connect", 6000, NULL, 7, NULL);
  //xTaskCreate(task_serial,     "Task Serial",     5000, NULL, 1, NULL);

  // Relais zur Sicherheit aus
  for (int i = 0; i < 8; ++i) Outputs.set_Relay(i, OFF);
  currentStatus_bew = IrrigationState::Standby;

  // Hardware-Tasks erst starten lassen, bevor tb-Tasks aktiv werden
  vTaskDelay(15000 / portTICK_PERIOD_MS);

  // ThingsBoard-Tasks
  xTaskCreate(task_tb_push, "Task TB push", 6000, NULL, 6, NULL);
  xTaskCreate(task_tb_rpc,  "Task TB rpc",  6000, NULL, 7, NULL);
}

void loop() {
  //LocalTime();   // Zeit-Update optional
  steuerung_bew();

  // Ölstand (in Litern) auf 7-Segment-Anzeige
  Outputs.Print_7seg_Zahl(float(adc.read_OEL() / 1000), 2);

  vTaskDelay(10 / portTICK_PERIOD_MS);
}