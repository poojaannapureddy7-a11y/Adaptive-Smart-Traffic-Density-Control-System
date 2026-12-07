#ifndef TRAFFIC_STATE_H
#define TRAFFIC_STATE_H

#include <Arduino.h>
#include "traffic_config.h"

// Shared controller state
extern byte traffic[4];
extern byte currentMode;
extern byte currentRoad;

extern bool phaseActive;
extern unsigned long phaseStartTime;
extern unsigned long phaseDuration;

extern bool emergencyActive;
extern byte emergencyRoad;

#endif
