#include <Arduino.h>
#include "optimization.h"
#include "config.h"
#include "State.h"

// SRS 8.7. main.cpp skips this while manualOverrideActive.
void runOptimization() {
  float totalStationPower = power;   // Phase 5 aggregates the real total on ThingsBoard
  overloadActive = false;

  if (bayStatus != "CHARGING") {
    throttleLevel = 100;
    loadDecision = "ALLOW";
    bool peakHour = (lastHourOfDay >= peakTariffStartHr && lastHourOfDay <= peakTariffEndHr);
    if (peakHour && predictedArrivalProb >= predictionThreshold) loadDecision = "STANDBY_EXPECTING";
    else if (peakHour)                                           loadDecision = "LOW_DEMAND";
    return;
  }

  if (current > overloadCurrentA) {
    loadDecision = "THROTTLE";
    throttleLevel = 50;
    overloadActive = true;
    Serial.println("!! Overcurrent -> THROTTLE @ 50%.");
  } else if (totalStationPower > maxStationLoadW) {
    if (predictedDurationMin > 10) {   // sessions near completion keep full power
      loadDecision = "THROTTLE";
      throttleLevel = 70;
      Serial.println("!! Station power cap exceeded -> THROTTLE @ 70%.");
    } else {
      loadDecision = "ALLOW";
      throttleLevel = 100;
    }
  } else {
    loadDecision = "ALLOW";
    throttleLevel = 100;
  }
}

// FR-6: throttle via relay duty-cycling.
void applyRelayDutyCycle() {
  if (bayStatus != "CHARGING") { digitalWrite(RELAY_PIN, LOW);  return; }
  if (throttleLevel >= 100)    { digitalWrite(RELAY_PIN, HIGH); return; }
  if (throttleLevel <= 0)      { digitalWrite(RELAY_PIN, LOW);  return; }
  unsigned long phase  = millis() % DUTY_CYCLE_WINDOW_MS;
  unsigned long onTime = (DUTY_CYCLE_WINDOW_MS * throttleLevel) / 100;
  digitalWrite(RELAY_PIN, phase < onTime ? HIGH : LOW);
}

void updateLeds() {
  digitalWrite(LED_RED,    overloadActive ? HIGH : LOW);
  digitalWrite(LED_GREEN,  (bayStatus == "FREE"     && !overloadActive) ? HIGH : LOW);
  digitalWrite(LED_YELLOW, (bayStatus == "CHARGING" && !overloadActive) ? HIGH : LOW);
}
