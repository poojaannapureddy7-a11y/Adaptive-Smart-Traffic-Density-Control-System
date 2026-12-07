#include "traffic_internal.h"
#include "traffic_control.h"

void initializeTrafficSystem() {
  Serial.begin(9600);

  for (byte road = 0; road < 4; road++) {
    for (byte sensor = 0; sensor < 2; sensor++) {
      pinMode(sensorPins[road][sensor], INPUT);
    }
  }

  pinMode(dataPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(latchPin, OUTPUT);

  digitalWrite(dataPin, LOW);
  digitalWrite(clockPin, LOW);
  digitalWrite(latchPin, LOW);

  Serial.println("ADAPTIVE SMART TRAFFIC SYSTEM STARTED");
  Serial.println("IR SENSOR LOGIC: LOW = OBJECT DETECTED");
  Serial.println("EMERGENCY COMMANDS: N, W, S, E; X = END EMERGENCY");
  Serial.println("NORMAL SIGNAL PHASES ARE HELD FOR THEIR FULL DURATION");

  startDefaultSignal(NORTH);
}

void runTrafficController() {
  processEmergencyCommands();
  if (emergencyActive) return;

  unsigned long now = millis();
  bool trafficAlreadyRead = false;

  if (phaseActive) {
    if (currentMode == DEFAULT_MODE) {
      // Default phase can be interrupted as soon as any object is detected.
      readAllTraffic();
      trafficAlreadyRead = true;
      byte detectedMaximum = findMaximumTraffic();

      if (detectedMaximum > 0) {
        Serial.println("VEHICLE DETECTED: INTERRUPTING DEFAULT PHASE");
        phaseActive = false;
      } else if (now - phaseStartTime < phaseDuration) {
        return;
      } else {
        phaseActive = false;
      }
    } else {
      // Adaptive phases remain timed; only medium-to-heavy promotion is immediate.
      readAllTraffic();
      byte detectedMaximum = findMaximumTraffic();

      if (currentMode == MEDIUM_MODE && detectedMaximum == 2) {
        Serial.println("HEAVY TRAFFIC DETECTED: INTERRUPTING MEDIUM PHASE");
        phaseActive = false;
      } else if (now - phaseStartTime < phaseDuration) {
        return;
      } else {
        phaseActive = false;
      }
    }
  }

  // Reuse the snapshot that interrupted default mode; otherwise scan now.
  if (!trafficAlreadyRead) readAllTraffic();

  byte maximum = findMaximumTraffic();

  if (maximum == 0) {
    byte nextRoad;

    if (currentMode != DEFAULT_MODE) {
      nextRoad = NORTH;
    } else if (currentRoad == NORTH) {
      nextRoad = WEST;
    } else if (currentRoad == WEST) {
      nextRoad = SOUTH;
    } else if (currentRoad == SOUTH) {
      nextRoad = EAST;
    } else {
      nextRoad = NORTH;
    }

    startDefaultSignal(nextRoad);
    return;
  }

  byte selectedRoad = findPriorityRoad(maximum);

  if (maximum == 2) {
    startHeavySignal(selectedRoad);
  } else {
    startMediumSignal(selectedRoad);
  }
}
