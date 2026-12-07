#include "traffic_state.h"

// Hardware configuration
const byte sensorPins[4][2] = {
  {2, 3},  // NORTH
  {4, 5},  // SOUTH
  {6, 7},  // EAST
  {8, 9}   // WEST
};

const byte dataPin = A0;
const byte clockPin = A1;
const byte latchPin = A2;

const byte priorityOrder[4] = { NORTH, WEST, SOUTH, EAST };

// Shared runtime state
byte traffic[4] = {0, 0, 0, 0};
byte currentMode = NO_MODE;
byte currentRoad = NORTH;

bool phaseActive = false;
unsigned long phaseStartTime = 0;
unsigned long phaseDuration = 0;

bool emergencyActive = false;
byte emergencyRoad = 255;
