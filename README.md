# 🌱 Garten-Bewässerungssteuerung (ESP32 / ThingsBoard IoT)

Ein ESP32-basiertes Automatisierungssystem zur intelligenten Gartenbewässerung mit IoT-Anbindung via ThingsBoard, MQTT und NTP-Zeitsynchronisation.

---

## 📋 Funktionsübersicht

- **Automatische Bewässerung** basierend auf Bodenfeuchte und Temperatur
- **Manuelle Steuerung** über physische Tasten oder ThingsBoard-Dashboard
- **IoT-Telemetrie** (Bodenfeuchte, Temperatur, Luftdruck, Ölstand, Stromwerte)
- **RPC-Fernsteuerung** über ThingsBoard (Schwellwerte, Bewässerungszeit, Automatik-Modus)
- **7-Segment-Anzeige** für den aktuellen Ölstand
- **NTP-Zeitsynchronisation** (Schweizer NTP-Server)
- **Dual-WiFi-Fallback** (zwei Netzwerke konfigurierbar)

---

## 🛠️ Hardware

| Komponente | Beschreibung |
|---|---|
| Mikrocontroller | ESP32 |
| Ausgänge | Schieberegister (`Outputs_SR`) – steuert Relais (1–3 für Bewässerungsventile) |
| Eingänge | Schieberegister (`Inputs_SR`) – digitale Eingänge |
| ADC | 8-Kanal ADC (`Adc`) – Bodenfeuchte, Druck, Temperatur, Ölstand, Strom, Spannung |
| Tasten | 4× Taster (`Button_0` – `Button_3`) |
| Anzeige | 7-Segment-Anzeige (Ölstand in Liter) |
| LEDs | Power-LED (`PWRLED`), eingebaute LED (`LED_BUILTIN`) |

---

## 📡 Netzwerk & Cloud

| Parameter | Wert |
|---|---|
| IoT-Plattform | [ThingsBoard](https://thingsboard.io) |
| MQTT-Server | `iot.mfsquare.ch` |
| MQTT-Port | `1884` |
| NTP-Server | `ch.pool.ntp.org` |
| Zeitzone | UTC+1 / Sommerzeit UTC+2 |

---

## ⚙️ Konfiguration

Die wichtigsten Parameter können direkt im Code oder via ThingsBoard RPC angepasst werden:

| Variable | Standard | Beschreibung |
|---|---|---|
| `bew_time` | `30` | Bewässerungsdauer in Minuten |
| `schwelle_temp` | `25.0 °C` | Temperatur-Schwellwert für Automatik |
| `schwelle_bodenfeuchte` | `22.5 %` | Bodenfeuchte-Schwellwert für Automatik |
| `automatik` | `0` | Automatik-Modus (0 = aus, 1 = ein) |
| `bewaesserung` | `0` | Bewässerung manuell (0 = aus, 1 = ein) |

### WiFi-Zugangsdaten
```cpp
const char *ssid1     = "SSID_1";
const char *password1 = "PASSWORT_1";
const char *ssid2     = "SSID_2";       // Fallback
const char *password2 = "PASSWORT_2";
```

> ⚠️ **Sicherheitshinweis:** Zugangsdaten nicht im Klartext im Repository speichern. Besser `.env`-Datei oder `secrets.h` verwenden und in `.gitignore` aufnehmen.

---

## 🔁 Bewässerungslogik (Zustandsmaschine)

```
STANDBY ──────────────────────────────────────────► BEWAESSERN
         (Automatik + Temp ≤ Schwelle + Feuchte ≤ Schwelle)
         (Manueller Eingang / RPC bewaesserung=1)

BEWAESSERN ───────────────────────────────────────► STANDBY
            (Timer abgelaufen: bew_cnt == 0)
            (Manueller Stop / RPC bewaesserung=0)
            (Eingangs-Flanke)
```

Im Zustand `BEWAESSERN` werden **Relais 1, 2 und 3** eingeschaltet.  
Der Fortschritt wird als Prozent-Telemetrie (`bew_cnt`) an ThingsBoard gesendet.

---

## 📊 ThingsBoard RPC-Befehle

| RPC-Methode | Beschreibung |
|---|---|
| `getState_bew` / `setState_bew` | Bewässerung lesen / setzen |
| `getState_time` / `setState_time` | Bewässerungsdauer lesen / setzen |
| `getState_temp_schwelle` / `setState_temp_schwelle` | Temperaturschwelle lesen / setzen |
| `getState_bodenf_schwelle` / `setState_bodenf_schwelle` | Feuchteschwelle lesen / setzen |
| `getState_automatik` / `setState_automatik` | Automatik-Modus lesen / setzen |

---

## 🧵 FreeRTOS Tasks

| Task | Priorität | Intervall | Funktion |
|---|---|---|---|
| `task_ADC` | 10 | 2 ms | ADC-Werte einlesen |
| `task_SR_Outputs` | 9 | 1 ms | Schieberegister Ausgänge |
| `task_SR_Inputs_D` | 8 | 100 ms | Schieberegister Eingänge |
| `task_tb_rpc` | 7 | 1000 ms | ThingsBoard RPC loop + Reconnect |
| `task_tb_push` | 6 | 600 s | Telemetrie & Attribute senden |
| `task_Buttons` | 5 | 100 ms | Tasten abfragen |
| `loop()` | – | 10 ms | Bewässerungssteuerung + 7-Seg |

Ein **Mutex** (`tb_mutex`) schützt alle ThingsBoard-Zugriffe vor Race Conditions.

---

## 📦 Abhängigkeiten

- [ThingsBoard Arduino SDK](https://github.com/thingsboard/thingsboard-arduino-sdk)
- [Arduino MQTT Client](https://github.com/arduino-libraries/ArduinoMqttClient)
- [ArduinoJson](https://arduinojson.org/)
- ESP32 Arduino Core
- Eigene Bibliotheken: `Outputs_SR`, `Inputs_SR`, `Adc`, `Button`

---

## 🚀 Getting Started

1. Repository klonen
2. `defines.h` mit Pin-Belegung prüfen/anpassen
3. WiFi-Credentials und ThingsBoard-Token eintragen
4. Projekt mit PlatformIO oder Arduino IDE kompilieren und auf ESP32 flashen
5. ThingsBoard-Dashboard einrichten und RPC-Widgets konfigurieren

---

## 📁 Projektstruktur

```
├── src/
│   └── main.cpp          # Hauptprogramm (dieser Code)
├── include/
│   ├── defines.h         # Pin-Definitionen, Konstanten
│   ├── Outputs_SR.h      # Schieberegister Ausgänge
│   ├── Inputs_SR.h       # Schieberegister Eingänge
│   ├── Adc.h             # ADC-Treiber
│   └── Button.h          # Entprellte Taster
├── platformio.ini        # PlatformIO Konfiguration
└── README.md
```

---

## 📝 Lizenz

MIT License – freie Verwendung, Änderung und Weitergabe.
