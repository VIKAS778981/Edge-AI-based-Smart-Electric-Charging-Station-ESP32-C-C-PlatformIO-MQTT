#include <ArduinoJson.h>
#include "rpc.h"
#include "network.h"
#include "State.h"
#include "config.h"

// SRS 8.5. Accepts {"params":true} / {"params":{"state":true}} (switch widget / debug terminal)
// and {"params":50} / {"params":{"level":50}} (knob widget / debug terminal).
// "resumeAuto" releases the manual override.
void handleRpc(String requestId, char* payload) {
  StaticJsonDocument<256> doc;
  if (deserializeJson(doc, payload)) return;

  String method = doc["method"] | "";
  JsonVariant params = doc["params"];
  StaticJsonDocument<200> response;

  if (method == "setRelayState") {
    bool state;
    if (params.is<bool>())      state = params.as<bool>();
    else if (params.is<int>())  state = params.as<int>() != 0;
    else                        state = params["state"] | false;

    manualOverrideActive = true;
    throttleLevel = state ? 100 : 0;
    loadDecision = state ? "ALLOW" : "MANUAL_OFF";
    response["success"] = true;
    response["throttleLevel"] = throttleLevel;
    Serial.print(">> RPC setRelayState("); Serial.print(state); Serial.println(") - manual override engaged.");

  } else if (method == "setThrottle") {
    int level = params.is<int>() ? params.as<int>() : (params["level"] | 100);
    level = constrain(level, 0, 100);
    manualOverrideActive = true;
    throttleLevel = level;
    loadDecision = "MANUAL_THROTTLE";
    response["success"] = true;
    response["throttleLevel"] = throttleLevel;
    Serial.print(">> RPC setThrottle("); Serial.print(level); Serial.println(") - manual override engaged.");

  } else if (method == "resumeAuto") {
    manualOverrideActive = false;
    loadDecision = "ALLOW";
    response["success"] = true;
    response["manualOverrideActive"] = false;
    Serial.println(">> RPC resumeAuto - optimizer back in control.");

  } else {
    response["success"] = false;
    response["error"] = "unknown method";
  }

  char buffer[220];
  serializeJson(response, buffer);
  mqtt.publish(("v1/devices/me/rpc/response/" + requestId).c_str(), buffer);
}
