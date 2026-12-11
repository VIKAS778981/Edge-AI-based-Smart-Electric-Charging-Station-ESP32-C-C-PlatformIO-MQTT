#include <Arduino.h>
#include <DHT.h>
#include <time.h>
#include "Peripherals.h"
#include "config.h"
#include "State.h"

static DHT dht(DHT_PIN, DHT22);
static unsigned long lastSensorMs = 0;
static unsigned long lastDhtMs = 0;
static unsigned long sessionStartMs = 0;

float mapFloat(long x, long inMin, long inMax, float outMin, float outMax) {
  return (x - inMin) * (outMax - outMin) / (float)(inMax - inMin) + outMin;
}

void initPeripherals() {
  pinMode(RELAY_PIN, OUTPUT);   digitalWrite(RELAY_PIN, LOW);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BTN_IN_PIN, INPUT_PULLUP);
  pinMode(BTN_OUT_PIN, INPUT_PULLUP);
  analogReadResolution(12);
  dht.begin();
  lastSensorMs = millis();
}

// ---------------- clock ----------------
void initClock() {
  configTime(TZ_OFFSET_SEC, 0, "pool.ntp.org", "time.nist.gov");
}

void updateClock() {
  if (DEMO_HOUR_OVERRIDE >= 0) {
    lastHourOfDay = DEMO_HOUR_OVERRIDE;
    lastDayOfWeek = 0;
    return;
  }
  struct tm t;
  if (getLocalTime(&t, 0)) {
    lastHourOfDay = t.tm_hour;
    lastDayOfWeek = (t.tm_wday + 6) % 7;      // tm_wday: 0=Sunday -> 0=Monday
  } else {                                     // no NTP yet: simulated clock, 1 real min = 1 hour
    unsigned long m = millis() / 60000UL;
    lastHourOfDay = (17 + m) % 24;
    lastDayOfWeek = 0;
  }
}

// ---------------- buttons ----------------
static void plugIn() {
  if (bayStatus == "CHARGING") return;
  bayStatus = "CHARGING";
  sessionStartMs = millis();
  sessionElapsedMin = 0;
  energyWh = 0;
  recentAvgCurrent = 0;
  throttleLevel = 100;
  Serial.println("\n>> PLUG IN: session started.");
}

static void plugOut() {
  if (bayStatus == "FREE") return;
  bayStatus = "FREE";
  manualOverrideActive = false;               // operator override ends with the session
  overloadActive = false;
  throttleLevel = 100;
  loadDecision = "ALLOW";
  voltage = current = power = 0;
  recentAvgCurrent = 0;
  sessionElapsedMin = 0;
  predictedDurationMin = 0;
  Serial.println("\n>> PLUG OUT: session ended.");
}

void handleButtons() {
  static bool lastIn = HIGH, lastOut = HIGH;
  static unsigned long tIn = 0, tOut = 0;
  bool in = digitalRead(BTN_IN_PIN);
  bool out = digitalRead(BTN_OUT_PIN);
  unsigned long now = millis();

  if (in == LOW && lastIn == HIGH && now - tIn > 200)   { tIn = now;  plugIn(); }
  if (out == LOW && lastOut == HIGH && now - tOut > 200) { tOut = now; plugOut(); }
  lastIn = in;
  lastOut = out;
}

// ---------------- sensors ----------------
void readSensors() {
  unsigned long now = millis();
  float dtHours = (now - lastSensorMs) / 3600000.0f;
  lastSensorMs = now;

  if (bayStatus == "CHARGING") {
    voltage = mapFloat(analogRead(VOLTAGE_PIN), 0, 4095, 0, VOLTAGE_MAX_V);
    current = mapFloat(analogRead(CURRENT_PIN), 0, 4095, 0, CURRENT_MAX_A);
    power = voltage * current;
    energyWh += power * (throttleLevel / 100.0f) * dtHours;   // only the "on" share delivers energy
    recentAvgCurrent = 0.8f * recentAvgCurrent + 0.2f * current;
    sessionElapsedMin = (now - sessionStartMs) / 60000.0f * SIM_MIN_PER_REAL_MIN;
  } else {
    voltage = current = power = 0;
  }

  if (now - lastDhtMs >= 2000) {
    lastDhtMs = now;
    float t = dht.readTemperature();
    if (!isnan(t)) temperature = t;
  }
}
