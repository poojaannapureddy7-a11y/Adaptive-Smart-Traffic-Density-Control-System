#include "traffic_internal.h"

// Shift-register output bit maps. Index order: NORTH, SOUTH, EAST, WEST.
static const byte redIC1[4] = {
  0b00000001, 0b00000010, 0b00100000, 0b00000000
};
static const byte yellowIC1[4] = {
  0b00010000, 0b00000100, 0b01000000, 0b00000000
};
static const byte greenIC1[4] = {
  0b00000000, 0b00001000, 0b10000000, 0b00000000
};

static const byte redIC2[4] = {
  0b00000000, 0b00000000, 0b00000000, 0b00000010
};
static const byte yellowIC2[4] = {
  0b00000000, 0b00000000, 0b00000000, 0b00000100
};
static const byte greenIC2[4] = {
  0b00000001, 0b00000000, 0b00000000, 0b00001000
};

static byte getIC1Bits(byte road, byte signal) {
  if (signal == RED) return redIC1[road];
  if (signal == YELLOW) return yellowIC1[road];
  return greenIC1[road];
}

static byte getIC2Bits(byte road, byte signal) {
  if (signal == RED) return redIC2[road];
  if (signal == YELLOW) return yellowIC2[road];
  return greenIC2[road];
}

// Writes IC2 first, then IC1, matching the serial register chain.
static void updateRegisters(byte ic2Data, byte ic1Data) {
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, ic2Data);
  shiftOut(dataPin, clockPin, MSBFIRST, ic1Data);
  digitalWrite(latchPin, HIGH);
}

// Displays one signal on the selected road and another on the remaining roads.
void displayAllSignals(byte selectedRoad, byte selectedSignal, byte otherSignal) {
  byte ic1Data = 0;
  byte ic2Data = 0;

  for (byte road = 0; road < 4; road++) {
    byte signal = (road == selectedRoad) ? selectedSignal : otherSignal;
    ic1Data |= getIC1Bits(road, signal);
    ic2Data |= getIC2Bits(road, signal);
  }

  updateRegisters(ic2Data, ic1Data);
}

void printRoadName(byte road) {
  switch (road) {
    case NORTH: Serial.print("NORTH"); break;
    case WEST:  Serial.print("WEST"); break;
    case SOUTH: Serial.print("SOUTH"); break;
    case EAST:  Serial.print("EAST"); break;
    default:    Serial.print("NONE"); break;
  }
}
