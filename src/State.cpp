#include "State.h"

float voltage = 0, current = 0, power = 0, energyWh = 0, temperature = 24.0f;

String bayStatus = "FREE";
String loadDecision = "ALLOW";
int    throttleLevel = 100;
bool   overloadActive = false;
bool   manualOverrideActive = false;

int   lastHourOfDay = 12;
int   lastDayOfWeek = 0;
float recentAvgCurrent = 0;
float sessionElapsedMin = 0;
float predictedArrivalProb = 0;
float predictedDurationMin = 0;

// Defaults used until ThingsBoard sends the shared attributes
float maxStationLoadW = 4000.0f;
float overloadCurrentA = 25.0f;
int   peakTariffStartHr = 18;
int   peakTariffEndHr = 22;
float predictionThreshold = 0.5f;
