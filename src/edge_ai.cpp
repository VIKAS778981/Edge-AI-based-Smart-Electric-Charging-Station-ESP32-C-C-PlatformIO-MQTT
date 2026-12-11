#include <Arduino.h>
#include <math.h>
#include "edge_ai.h"
#include "State.h"
#include "models.h"    // <- your auto-generated model header (predictArrival / predictDuration)

// PLACEHOLDER table: replace with the per-hour arrival rates used in train_models.py.
static const float HOURLY_ARRIVAL_RATE[24] = {
  0.005f, 0.003f, 0.002f, 0.002f, 0.004f, 0.010f,   // 00-05
  0.025f, 0.050f, 0.070f, 0.060f, 0.045f, 0.045f,   // 06-11
  0.050f, 0.045f, 0.040f, 0.045f, 0.055f, 0.075f,   // 12-17
  0.090f, 0.085f, 0.070f, 0.050f, 0.025f, 0.010f    // 18-23
};

float historicalArrivalRate(int hour) {
  if (hour < 0 || hour > 23) hour = 0;
  return HOURLY_ARRIVAL_RATE[hour];
}

void runEdgeAIInference() {
  float occupied = (bayStatus == "CHARGING") ? 1.0f : 0.0f;
  float rate = historicalArrivalRate(lastHourOfDay);

  predictedArrivalProb = predictArrival((float)lastHourOfDay, (float)lastDayOfWeek, occupied,
                                        recentAvgCurrent, sessionElapsedMin, rate);

  if (bayStatus == "CHARGING") {
    float d = predictDuration((float)lastHourOfDay, (float)lastDayOfWeek, occupied,
                              recentAvgCurrent, sessionElapsedMin, rate);
    predictedDurationMin = fmaxf(0.0f, d);
  } else {
    predictedDurationMin = 0;
  }

  Serial.print("                                          [EDGE AI PREDICTIONS] ArrProb: ");
  Serial.print(predictedArrivalProb, 2);
  Serial.print(" | EstDur: ");
  Serial.print((int)predictedDurationMin);
  Serial.println(" min");
}
