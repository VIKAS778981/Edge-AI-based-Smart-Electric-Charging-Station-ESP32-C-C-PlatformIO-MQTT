#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------------- WiFi (Wokwi virtual network) ----------------
static const char* const WIFI_SSID = "Wokwi-GUEST";
static const char* const WIFI_PASS = "";
#define WIFI_CHANNEL 6            // faster connect in Wokwi

// ---------------- ThingsBoard ----------------
static const char* const MQTT_SERVER = "eu.thingsboard.cloud";
#define MQTT_PORT 1883
static const char* const TB_TOKEN = "5aI9oej8q2GP19VIpCeH";
static const char* const BAY_ID   = "a7e7c220-d821-11f1-abc4-373280129aee";

// ---------------- Pins (match diagram.json) ----------------
#define CURRENT_PIN  34   // pot2 (ADC1)
#define VOLTAGE_PIN  35   // pot1 (ADC1)
#define DHT_PIN      15
#define BTN_IN_PIN   32   // green  "Plug In"
#define BTN_OUT_PIN  33   // red    "Plug Out"
#define RELAY_PIN    4
#define LED_RED      21   // fault / overload
#define LED_YELLOW   19   // charging
#define LED_GREEN    18   // free

// ---------------- Timing ----------------
#define DUTY_CYCLE_WINDOW_MS   2000UL   // relay duty-cycle window for throttling
#define CONTROL_INTERVAL_MS    1000UL   // sensors + AI + optimizer
#define TELEMETRY_INTERVAL_MS  5000UL

// ---------------- Simulation helpers ----------------
#define SIM_MIN_PER_REAL_MIN   6.0f     // 1 real minute = 6 "session" minutes (demo speed)
#define DEMO_HOUR_OVERRIDE     -1       // set 0..23 to force the hour (e.g. 19 to test peak tariff)
#define TZ_OFFSET_SEC          19800    // IST (UTC+5:30)

// ---------------- Scaling of the pots ----------------
#define VOLTAGE_MAX_V  250.0f
#define CURRENT_MAX_A  32.0f

#endif
