#include "traffic_internal.h"

void startEmergency(byte road) {
  emergencyActive = true;
  emergencyRoad = road;
  phaseActive = false;
  currentMode = EMERGENCY_MODE;
  currentRoad = road;

  displayAllSignals(road, GREEN, RED);

  Serial.print("EMERGENCY STARTED ON: ");
  printRoadName(road);
  Serial.println("; ALL OTHER ROADS RED");
}

void endEmergency() {
  if (!emergencyActive) {
    Serial.println("NO ACTIVE EMERGENCY");
    return;
  }

  emergencyActive = false;
  emergencyRoad = 255;
  phaseActive = false;
  currentMode = EMERGENCY_MODE;

  Serial.println("EMERGENCY ENDED; RECHECKING TRAFFIC");
}

// Serial commands: N, W, S, E start an emergency; X ends it.
void processEmergencyCommands() {
  while (Serial.available() > 0) {
    char command = Serial.read();

    if (command == '\n' || command == '\r' ||
        command == ' ' || command == '\t') continue;

    if (command >= 'a' && command <= 'z') {
      command = command - 'a' + 'A';
    }

    switch (command) {
      case 'N': startEmergency(NORTH); break;
      case 'W': startEmergency(WEST); break;
      case 'S': startEmergency(SOUTH); break;
      case 'E': startEmergency(EAST); break;
      case 'X': endEmergency(); break;
      default: Serial.println("INVALID COMMAND: USE N, W, S, E OR X"); break;
    }
  }
}
