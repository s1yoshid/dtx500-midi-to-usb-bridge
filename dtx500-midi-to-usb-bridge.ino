#include <Arduino.h>
#include <MIDI.h>

MIDI_CREATE_INSTANCE(HardwareSerial, Serial3, DIN_MIDI);

// Extra RX buffer for Serial3, handed to the Teensy 4.x core
byte serial3ExtraRxBuffer[256];

// Non-blocking Heartbeat timer
unsigned long lastBlinkTime = 0;
const unsigned long blinkInterval = 500;
bool ledState = LOW;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);

  DIN_MIDI.begin(MIDI_CHANNEL_OMNI);
  DIN_MIDI.turnThruOff();
  
  Serial3.addMemoryForRead(serial3ExtraRxBuffer, sizeof(serial3ExtraRxBuffer));

  DIN_MIDI.setHandleNoteOn(handleNoteOn);
  DIN_MIDI.setHandleNoteOff(handleNoteOff);
  DIN_MIDI.setHandleControlChange(handleControlChange);
  DIN_MIDI.setHandleProgramChange(handleProgramChange);
  DIN_MIDI.setHandleSystemExclusive(handleSystemExclusive);
  DIN_MIDI.setHandleClock(handleClock);
  DIN_MIDI.setHandleStart(handleStart);
  DIN_MIDI.setHandleStop(handleStop);
  DIN_MIDI.setHandleActiveSensing(handleActiveSensing);
}

void loop() {
  // --- Heartbeat LED ---
  unsigned long currentMillis = millis();
  if (currentMillis - lastBlinkTime >= blinkInterval) {
    lastBlinkTime = currentMillis;
    ledState = !ledState;
    digitalWrite(LED_BUILTIN, ledState);
  }

  // --- MIDI processing: drain everything currently available ---
  while (DIN_MIDI.read());

  // Force any queued outgoing USB MIDI packets to transmit now,
  // rather than waiting up to 1ms to batch with more messages.
  usbMIDI.send_now();

  // Flush incoming USB packets from PC (unused for now)
  while (usbMIDI.read()) {}
}

void handleNoteOn(byte channel, byte note, byte velocity) {
  usbMIDI.sendNoteOn(note, velocity, channel);
}
void handleNoteOff(byte channel, byte note, byte velocity) {
  usbMIDI.sendNoteOff(note, velocity, channel);
}
void handleControlChange(byte channel, byte number, byte value) {
  usbMIDI.sendControlChange(number, value, channel);
}
void handleProgramChange(byte channel, byte number) {
  usbMIDI.sendProgramChange(number, channel);
}
void handleSystemExclusive(byte * array, unsigned size) {
  usbMIDI.sendSysEx(size, array, true);
}
void handleClock() {
  usbMIDI.sendClock();
}
void handleStart() {
  usbMIDI.sendStart();
}
void handleStop() {
  usbMIDI.sendStop();
}
void handleActiveSensing() {
  usbMIDI.sendActiveSensing();
}