#include "traffic_internal.h"

// Shared helper: apply outputs and start the non-blocking phase timer.
static void startTimedPhase(byte mode, byte road, byte selectedSignal,
                            byte otherSignal, unsigned long duration) {
  currentMode = mode;
  currentRoad = road;

  displayAllSignals(road, selectedSignal, otherSignal);

  phaseStartTime = millis();
  phaseDuration = duration;
  phaseActive = true;
}

void startDefaultSignal(byte road) {
  startTimedPhase(DEFAULT_MODE, road, GREEN, RED, DEFAULT_SIGNAL_TIME);
  Serial.print("NO TRAFFIC: ");
  printRoadName(road);
  Serial.println(" GREEN FOR 5 SECONDS; OTHER ROADS RED");
}

void startHeavySignal(byte road) {
  startTimedPhase(HEAVY_MODE, road, GREEN, RED, HEAVY_SIGNAL_TIME);
  Serial.print("HEAVY TRAFFIC: ");
  printRoadName(road);
  Serial.println(" GREEN FOR 10 SECONDS; OTHER ROADS RED");
}

void startMediumSignal(byte road) {
  startTimedPhase(MEDIUM_MODE, road, GREEN, YELLOW, MEDIUM_SIGNAL_TIME);
  Serial.print("MEDIUM TRAFFIC: ");
  printRoadName(road);
  Serial.println(" GREEN FOR 5 SECONDS; OTHER ROADS YELLOW");
}
