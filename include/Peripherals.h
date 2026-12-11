#ifndef PERIPHERALS_H
#define PERIPHERALS_H

float mapFloat(long x, long inMin, long inMax, float outMin, float outMax);

void initPeripherals();   // pins, DHT
void initClock();         // NTP
void updateClock();       // lastHourOfDay / lastDayOfWeek
void handleButtons();     // plug in / plug out
void readSensors();       // V, I, P, energy, temperature, session timer

#endif
