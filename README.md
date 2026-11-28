# RFID Door Lock System — DFA Functional Prototype

An educational Theory of Computation project that demonstrates a Deterministic Finite Automaton through an RFID-controlled miniature door lock.

## Included
- `web/index.html`: interactive browser simulator with card UID input, DFA state monitor, event log, reset, and five-second auto-lock.
- `Arduino/RFID_Door_Lock.ino`: Arduino Uno + MFRC522 + servo firmware.
- `Documentation/PROJECT_DOCUMENTATION.md`: components, wiring, DFA model, setup, and test cases.
- `Diagrams/DFA_State_Diagram.mmd`: Mermaid DFA diagram.
- `Diagrams/WIRING_DIAGRAM.txt`: wiring reference.

## Run the simulator
Open `web/index.html` in Chrome, Edge, or Firefox. Demo authorized UID: `DE AD BE EF`. Try another UID for denied access.

## Hardware
Install the MFRC522 library, upload the Arduino sketch, read your card UID in Serial Monitor at 9600 baud, and replace the sample UID in the sketch.

**Safety:** RC522 uses 3.3V, never 5V. Power the servo from a suitable regulated 5V supply and connect grounds together. UID-only authentication is not suitable for real security.
