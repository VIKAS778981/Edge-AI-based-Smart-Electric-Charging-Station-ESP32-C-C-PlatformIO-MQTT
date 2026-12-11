#ifndef STATE_H
#define STATE_H

#include <Arduino.h>

// ---- live measurements ----
extern float voltage, current, power, energyWh, temperature;

// ---- bay / optimizer state ----
extern String bayStatus;          // "FREE" | "CHARGING"
extern String loadDecision;       // ALLOW, THROTTLE, STANDBY_EXPECTING, LOW_DEMAND, MANUAL_*
extern int    throttleLevel;      // 0..100 %
extern bool   overloadActive;
extern bool   manualOverrideActive;

// ---- AI inputs / outputs ----
extern int   lastHourOfDay;
extern int   lastDayOfWeek;       // 0 = Monday
extern float recentAvgCurrent;
extern float sessionElapsedMin;
extern float predictedArrivalProb;
extern float predictedDurationMin;

// ---- shared attributes (set from ThingsBoard) ----
extern float maxStationLoadW;
extern float overloadCurrentA;
extern int   peakTariffStartHr;
extern int   peakTariffEndHr;
extern float predictionThreshold;

#endif
