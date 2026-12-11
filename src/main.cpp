#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "State.h"
#include "Peripherals.h"
#include "network.h"
#include "telemetry.h"
#include "edge_ai.h"
#include "optimization.h"

static unsigned long lastControlMs = 0, lastTelemetryMs = 0, lastWifiTry = 0, lastMqttTry = 0;

static void printStatus() {
  Serial.print("[BAY "); Serial.print(BAY_ID); Serial.print(" STATUS] "); Serial.print(bayStatus);
  Serial.print(" | V: "); Serial.print(voltage, 1);
  Serial.print("V | I: "); Serial.print(current, 1);
  Serial.print("A | P: "); Serial.print(power, 1);
  Serial.print("W | E: "); Serial.print(energyWh, 2);
  Serial.print("Wh | T: "); Serial.print(temperature, 1);
  Serial.print("C | Hour: "); Serial.println(lastHourOfDay);
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n=== Edge AI Smart Charging Station - BAY1 ===");
  initPeripherals();
  connectWiFi();
  initClock();
  setupMQTT();
}

void loop() {
  unsigned long now = millis();

  // ---- network (non-blocking retries) ----
  if (WiFi.status() != WL_CONNECTED) {
    if (now - lastWifiTry > 10000) { lastWifiTry = now; connectWiFi(); }
  } else if (!mqtt.connected()) {
    if (now - lastMqttTry > 5000) { lastMqttTry = now; connectMQTT(); }
  }
  mqtt.loop();

  handleButtons();

  // ---- control cycle: 1 s ----
  if (now - lastControlMs >= CONTROL_INTERVAL_MS) {
    lastControlMs = now;
    updateClock();
    readSensors();
    runEdgeAIInference();

    if (!manualOverrideActive) {
      runOptimization();
    } else {
      // manual override: keep operator's throttle, but still raise the overload alarm
      overloadActive = (bayStatus == "CHARGING" && current > overloadCurrentA);
    }

    printStatus();
    Serial.print("                                          [OPTIMIZER DECISION] ");
    Serial.print(loadDecision);
    Serial.print(" | Throttle: "); Serial.print(throttleLevel);
    Serial.print("% | Overload: "); Serial.print(overloadActive ? "YES" : "NO");
    Serial.print(" | ManualOverride: "); Serial.println(manualOverrideActive ? "YES" : "NO");
    Serial.println("----------------------------------------------------------");
  }

  applyRelayDutyCycle();
  updateLeds();

  // ---- telemetry: 5 s ----
  if (now - lastTelemetryMs >= TELEMETRY_INTERVAL_MS) {
    lastTelemetryMs = now;
    publishTelemetry();
  }

  delay(5);
}


