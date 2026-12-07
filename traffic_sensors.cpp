#include "traffic_internal.h"

// Reads one active-low IR sensor with a short stability check.
bool vehicleDetected(byte pin) {
  if (digitalRead(pin) != LOW) return false;
  delayMicroseconds(500);
  return digitalRead(pin) == LOW;
}

// Updates the detected-object count for all four roads.
void readAllTraffic() {
  for (byte road = 0; road < 4; road++) {
    traffic[road] = 0;

    for (byte sensor = 0; sensor < 2; sensor++) {
      if (vehicleDetected(sensorPins[road][sensor])) {
        traffic[road]++;
      }
    }
  }
}

// Returns the highest sensor count currently detected on any road.
byte findMaximumTraffic() {
  byte maximum = 0;
  for (byte road = 0; road < 4; road++) {
    if (traffic[road] > maximum) maximum = traffic[road];
  }
  return maximum;
}

// Selects the first road in the configured priority order with this count.
byte findPriorityRoad(byte maximum) {
  for (byte i = 0; i < 4; i++) {
    byte road = priorityOrder[i];
    if (traffic[road] == maximum) return road;
  }
  return 255;
}
