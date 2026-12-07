#ifndef TRAFFIC_CONFIG_H
#define TRAFFIC_CONFIG_H

#include <Arduino.h>

// Road identifiers
const byte NORTH = 0;
const byte SOUTH = 1;
const byte EAST  = 2;
const byte WEST  = 3;

// Signal identifiers
const byte RED = 0;
const byte YELLOW = 1;
const byte GREEN = 2;

// Operating modes
const byte NO_MODE = 255;
const byte DEFAULT_MODE = 0;
const byte HEAVY_MODE = 1;
const byte MEDIUM_MODE = 2;
const byte EMERGENCY_MODE = 3;

// Timings
const unsigned long DEFAULT_SIGNAL_TIME = 5000UL;
const unsigned long HEAVY_SIGNAL_TIME = 10000UL;
const unsigned long MEDIUM_SIGNAL_TIME = 5000UL;

// Hardware pins
extern const byte sensorPins[4][2];
extern const byte dataPin;
extern const byte clockPin;
extern const byte latchPin;

// Tie-break priority: NORTH -> WEST -> SOUTH -> EAST
extern const byte priorityOrder[4];

#endif
