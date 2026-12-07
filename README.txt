ADAPTIVE SMART TRAFFIC DENSITY CONTROL SYSTEM
More Modular Arduino UNO Version

FOLDER STRUCTURE
Keep every file below together in the same sketch folder. Do not place the
.cpp or .h files in subfolders.

Adaptive_Smart_Traffic_Density_Control_System/
  Adaptive_Smart_Traffic_Density_Control_System.ino
  traffic_control.h
  traffic_config.h
  traffic_state.h
  traffic_internal.h
  traffic_state.cpp
  traffic_sensors.cpp
  traffic_signals.cpp
  traffic_phases.cpp
  traffic_emergency.cpp
  traffic_controller.cpp
  README.txt

MODULE RESPONSIBILITIES
1. Adaptive_Smart_Traffic_Density_Control_System.ino
   Arduino entry point only: setup() and loop().

2. traffic_control.h
   Public interface called by the .ino file.

3. traffic_config.h
   Road IDs, signal IDs, modes, timings and hardware configuration declarations.

4. traffic_state.h / traffic_state.cpp
   Shared controller state and the hardware pin/priority definitions.

5. traffic_sensors.cpp
   Reads the eight active-low IR sensors, counts objects per road, finds the
   maximum traffic count and applies the road priority order.

6. traffic_signals.cpp
   Converts road/signal choices into shift-register bit patterns and updates
   the two cascaded shift registers.

7. traffic_phases.cpp
   Starts default, medium and heavy traffic phases and their timers.

8. traffic_emergency.cpp
   Handles serial emergency commands N/W/S/E and X.

9. traffic_controller.cpp
   Initializes the system and coordinates phase timing, preemption and traffic
   decisions. This is the controller/orchestrator module.

ARDUINO IDE
1. Extract the ZIP.
2. Open the folder and double-click the .ino file.
3. Select Arduino Uno and the correct COM port.
4. Verify/Compile, then Upload.
5. Open Serial Monitor at 9600 baud.

HARDWARE PIN MAPPING
IR sensors (LOW = object detected):
- North: D2 and D3
- South: D4 and D5
- East: D6 and D7
- West: D8 and D9

Shift-register control:
- DATA: A0 -> IC1 pin 14
- CLOCK: A1 -> IC1 pin 11 and IC2 pin 11
- LATCH: A2 -> IC1 pin 12 and IC2 pin 12
- IC1 pin 9 -> IC2 pin 14
- Both IC pin 16 and pin 10 -> 5V
- Both IC pin 8 and pin 13 -> GND

LED OUTPUT MAPPING
IC1:
- Q0 / pin 15: North Red
- Q1 / pin 1: South Red
- Q2 / pin 2: South Yellow
- Q3 / pin 3: South Green
- Q4 / pin 4: North Yellow
- Q5 / pin 5: East Red
- Q6 / pin 6: East Yellow
- Q7 / pin 7: East Green

IC2:
- Q0 / pin 15: North Green
- Q1 / pin 1: West Red
- Q2 / pin 2: West Yellow
- Q3 / pin 3: West Green

TRAFFIC RULES
1. Heavy traffic: 2/2 sensors detected -> selected road GREEN for 10 seconds;
   all other roads RED.
2. Medium traffic: no heavy road, but 1/2 detected -> selected road GREEN for
   5 seconds; all other roads YELLOW.
3. No traffic: default GREEN rotation NORTH -> WEST -> SOUTH -> EAST, 5 seconds
   per road; all other roads RED.
4. Ties use priority NORTH -> WEST -> SOUTH -> EAST.
5. Default phase is interrupted immediately when any object is detected.
6. Medium/heavy phases are timed locks. The current readings are refreshed while
   the phase runs; a medium phase is promoted immediately if a road reaches 2/2.
7. Emergency serial commands override normal operation immediately.

SERIAL COMMANDS (9600 baud)
- N: emergency on North
- W: emergency on West
- S: emergency on South
- E: emergency on East
- X: end emergency and immediately re-evaluate normal traffic

NOTES
- Sensor stability check uses two readings 500 microseconds apart.
- No external Arduino library is required.
- Arduino sketches are compiled as C++ by the Arduino framework.
- This is a classroom/cardboard prototype, not a certified real-road controller.
