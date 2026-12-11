#include <ArduinoJson.h>
#include "telemetry.h"
#include "network.h"
#include "State.h"
#include "config.h"

void publishTelemetry() {
  if (!mqtt.connected()) return;

  StaticJsonDocument<512> doc;
  doc["bayId"]                = BAY_ID;
  doc["voltage"]              = round(voltage * 10) / 10.0;
  doc["current"]              = round(current * 10) / 10.0;
  doc["power"]                = round(power * 10) / 10.0;
  doc["energyWh"]             = round(energyWh * 100) / 100.0;
  doc["temperature"]          = round(temperature * 10) / 10.0;
  doc["bayStatus"]            = bayStatus;
  doc["predictedArrivalProb"] = round(predictedArrivalProb * 100) / 100.0;
  doc["predictedDurationMin"] = round(predictedDurationMin);
  doc["loadDecision"]         = loadDecision;
  doc["throttleLevel"]        = throttleLevel;
  doc["overloadActive"]       = overloadActive;
  doc["manualOverrideActive"] = manualOverrideActive;

  char buffer[512];
  size_t len = serializeJson(doc, buffer, sizeof(buffer));
  bool ok = mqtt.publish("v1/devices/me/telemetry", (const uint8_t*)buffer, len);

  Serial.print("[MQTT >> Telemetry] ");
  Serial.print(ok ? "OK " : "PUBLISH FAILED ");
  Serial.println(buffer);
}
