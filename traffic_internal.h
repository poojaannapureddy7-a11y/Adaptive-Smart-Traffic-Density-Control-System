#ifndef TRAFFIC_INTERNAL_H
#define TRAFFIC_INTERNAL_H

#include <Arduino.h>
#include "traffic_config.h"
#include "traffic_state.h"

// Sensor module
bool vehicleDetected(byte pin);
void readAllTraffic();
byte findMaximumTraffic();
byte findPriorityRoad(byte maximum);

// Signal output module
void displayAllSignals(byte selectedRoad, byte selectedSignal, byte otherSignal);
void printRoadName(byte road);

// Phase module
void startDefaultSignal(byte road);
void startHeavySignal(byte road);
void startMediumSignal(byte road);
void startEmergency(byte road);
void endEmergency();

// Emergency module
void processEmergencyCommands();

#endif
