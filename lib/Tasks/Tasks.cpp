// =============================================================================
// Tasks.cpp
// Implementation aller FreeRTOS-Tasks. Inhaltlich identisch zum Original,
// nur sauber gruppiert. Alle Konstanten kommen aus Config.h.
// =============================================================================
#include "Tasks.h"

#include <Arduino.h>
#include <WiFi.h>

#include "Config.h"
#include "State.h"
#include "Hardware.h"
#include "TbClient.h"
#include "TbRpc.h"
#include "defines.h"   // FW_VERSION, LED_BUILTIN, ON, OFF

// =============================================================================
// TB-Push: Telemetrie und Attribute alle 10 Minuten senden
// =============================================================================
void task_tb_push(void *parameters) {
  (void)parameters;
  while (true) {
    if (xSemaphoreTake(tb_mutex, portMAX_DELAY) == pdTRUE) {
      reconnect();
      updater.checkAndUpdate(THINGSBOARD_SERVER, THINGSBOARD_TOKEN,
                             FW_VERSION, false);

      digitalWrite(LED_BUILTIN, ON);

      // Attribute (statische/seltene Werte)
      tb.sendAttributeData("fwversion",  FW_VERSION);
      tb.sendAttributeData("rssi",       WiFi.RSSI());
      tb.sendAttributeData("channel",    WiFi.channel());
      tb.sendAttributeData("bssid",      WiFi.BSSIDstr().c_str());
      tb.sendAttributeData("localIp",    WiFi.localIP().toString().c_str());
      tb.sendAttributeData("ssid",       WiFi.SSID().c_str());
      tb.sendAttributeData("Bew_status", bewaesserung);

      // Telemetrie (Messwerte)
      tb.sendTelemetryData("BODENFEUCHTE", adc.read_bodenfeuchte());
      tb.sendTelemetryData("LUFTDRUCK",    adc.read_pressure());
      tb.sendTelemetryData("TEMP",         adc.read_temp());
      tb.sendTelemetryData("OELSTAND",     adc.read_OEL());

      Serial.println("TB Push ###############################################");
      digitalWrite(LED_BUILTIN, OFF);
      xSemaphoreGive(tb_mutex);
    }
    vTaskDelay(TB_PUSH_INTERVAL_MS / portTICK_PERIOD_MS);
  }
}

// =============================================================================
// TB-RPC: MQTT-Loop bedienen, bei Reconnect neu abonnieren
//
// Bei jedem Reconnect muss neu abonniert werden, sonst gehen RPC-Aufrufe
// verloren. Vor erneutem Subscribe alle alten Subscriptions entfernen,
// damit der serverseitige Subscription-Puffer nicht überläuft
// ("Too many subscriptions").
// =============================================================================
void task_tb_rpc(void *parameters) {
  (void)parameters;
  static bool rpc_subscribed = false;

  while (true) {
    if (xSemaphoreTake(tb_mutex, portMAX_DELAY) == pdTRUE) {

      if (!tb.connected()) {
        rpc_subscribed = false;
        reconnect();
      }

      if (tb.connected() && !rpc_subscribed) {
        tb.RPC_Unsubscribe();
        if (tb.RPC_Subscribe(rpc_callbacks.cbegin(), rpc_callbacks.cend())) {
          Serial.println("RPC abonniert");
          rpc_subscribed = true;
        } else {
          Serial.println("RPC-Subscription fehlgeschlagen");
        }
      }

      tb.loop();   // MQTT-Loop muss innerhalb des Mutex laufen
      xSemaphoreGive(tb_mutex);
    }
    vTaskDelay(TB_RPC_LOOP_MS / portTICK_PERIOD_MS);
  }
}

// =============================================================================
// TB-Connect: minütlich Verbindung prüfen, Zeit als Telemetrie senden.
// (Im setup auskommentiert, bleibt als Option vorhanden.)
// =============================================================================
void task_tb_connect(void *parameters) {
  (void)parameters;
  while (true) {
    if (xSemaphoreTake(tb_mutex, portMAX_DELAY) == pdTRUE) {
      reconnect();
      Serial.println("TB Connect #########");
      Serial.print("Zeit = ");
      Serial.println(&timeinfo, "%A, %d %B %Y %H:%M:%S");
      tb.sendTelemetryData("Time_min", timeinfo.tm_min);
      xSemaphoreGive(tb_mutex);
    }
    vTaskDelay(TB_CONNECT_INTERVAL_MS / portTICK_PERIOD_MS);
  }
}

// =============================================================================
// Hardware-Tasks
// =============================================================================
void task_ADC(void *parameters)         { (void)parameters; while (true) { adc.task();      vTaskDelay(2   / portTICK_PERIOD_MS); } }
void task_SR_Outputs(void *parameters)  { (void)parameters; while (true) { Outputs.task();  vTaskDelay(1   / portTICK_PERIOD_MS); } }
void task_SR_Inputs_D(void *parameters) { (void)parameters; while (true) { Inputs_D.task(); vTaskDelay(100 / portTICK_PERIOD_MS); } }

void task_Buttons(void *parameters) {
  (void)parameters;
  while (true) {
    Button_0.task();
    Button_1.task();
    Button_2.task();
    Button_3.task();
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// =============================================================================
// Debug-Ausgabe (optional, alle 5 s) - im setup auskommentiert
// =============================================================================
void task_serial(void *parameters) {
  (void)parameters;
  while (true) {
    Serial.print("I1 = "); Serial.println(adc.read_I(0));
    Serial.print("I2 = "); Serial.println(adc.read_I(1));
    Serial.println("##################################");

    Serial.print("V1 = "); Serial.println(adc.read_V(0));
    Serial.print("V2 = "); Serial.println(adc.read_V(1));
    Serial.println("##################################");

    Serial.print("OEL-Stand = ");    Serial.print(adc.read_OEL());          Serial.println(" l");
    Serial.println("##################################");
    Serial.print("Druck = ");        Serial.print(adc.read_pressure());     Serial.println(" bar");
    Serial.println("##################################");
    Serial.print("Bodenfeuchte = "); Serial.print(adc.read_bodenfeuchte()); Serial.println(" %");
    Serial.println("##################################");
    Serial.print("Temperatur = ");   Serial.print(adc.read_temp());         Serial.println(" C");
    Serial.println("##################################");

    Serial.print("Zeit = ");
    Serial.println(&timeinfo, "%A, %d %B %Y %H:%M:%S");
    Serial.println(currentHour);
    Serial.println(currentMonth);

    Serial.print("BEW_cnt = ");               Serial.println(bew_cnt);
    Serial.println("##################################");
    Serial.print("Automatik = ");             Serial.println(automatik);
    Serial.println("##################################");
    Serial.print("Bewaesserung = ");          Serial.println(bewaesserung);
    Serial.println("##################################");
    Serial.print("Schwelle_temp = ");         Serial.println(schwelle_temp);
    Serial.println("##################################");
    Serial.print("Schwelle_bodenfeuchte = "); Serial.println(schwelle_bodenfeuchte);

    vTaskDelay(SERIAL_DEBUG_MS / portTICK_PERIOD_MS);
  }
}