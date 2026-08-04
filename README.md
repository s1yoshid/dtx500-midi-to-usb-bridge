# DTX500 MIDI-to-USB Bridge

Opto-isolated DIN MIDI to USB bridge for a Yamaha DTX500 drum module, built around a Teensy 4.0. Built to replace a noisy, unreliable off-the-shelf MIDI-to-USB cable.

Full write-up, including the circuit design reasoning and a debugging story involving a buffer bug: *(blog post link coming soon)*

## Hardware

| Part | Value / Part # | Notes |
|---|---|---|
| Microcontroller | Teensy 4.0 | Native USB MIDI via Teensyduino |
| Optocoupler | Isocom H11L1 | Native 3–15V operation, integrated Schmitt trigger output |
| Input resistor | 220Ω | Sets LED loop current (~7.5mA) against the DTX500's own internal 220Ω + 5V rail |
| Protection diode | 1N4148 | Anti-parallel across the H11L1's LED, reverse-voltage protection |
| Output pull-up | 1kΩ | To 3.3V, on the H11L1's open-collector output |
| MIDI jack | 5-pin DIN, breadboard-friendly (e.g. Adafruit 1134) | |

### Wiring

- DTX500 MIDI OUT pin 4 → 220Ω → H11L1 pin 1 (anode)
- DTX500 MIDI OUT pin 5 → H11L1 pin 2 (cathode)
- 1N4148 anti-parallel across H11L1 pins 1–2 (banded end toward pin 1)
- H11L1 pin 6 (VCC) → Teensy 3.3V
- H11L1 pin 5 (GND) → Teensy GND
- H11L1 pin 4 (VO) → 1kΩ pull-up to 3.3V, and → Teensy pin 15 (RX3)

DTX500 MIDI OUT pin 2 (shield/ground) is intentionally left unconnected — the point of the optocoupler is to avoid a direct ground path between the DTX500 and the laptop.

**Teensy 4.0 I/O is 3.3V only** — do not power the H11L1 or its pull-up from 5V/VIN.

## Firmware

Built on the [Arduino MIDI Library](https://github.com/FortySevenEffects/arduino_midi_library) for DIN MIDI input (`Serial3`, 31,250 baud) and Teensyduino's `usbMIDI` for USB MIDI output. Each incoming message type is routed to its own handler and sent through the matching `usbMIDI` function (`sendNoteOn`, `sendControlChange`, `sendClock`, `sendSysEx`, etc.) rather than forced through one generic call — see the blog post for why that distinction matters for messages like MIDI Clock, which don't carry a channel.

The DIN MIDI RX buffer is expanded past the Teensy 4 core's 64-byte default via `Serial3.addMemoryForRead()`, called after `Serial3.begin()`. This exists to fix a real, previously-confirmed bug where fast bursts of playing could overflow the default buffer and cause duplicated messages — see the write-up for how that was diagnosed.

### Build

1. Install [Teensyduino](https://www.pjrc.com/teensy/teensyduino.html)
2. Open `dtx500-midi-to-usb-bridge.ino` in the Arduino IDE
3. **Tools > Board**: Teensy 4.0
4. **Tools > USB Type**: MIDI (or "Serial + MIDI" if you want raw-byte debug logging over the Serial Monitor — plain MIDI-only will silently discard any `Serial.print()` output)
5. Upload

## License

*(Add a license here — MIT is a common permissive choice for hobby/portfolio projects like this one.)*
