# 1. One Raspberry Pi Pico 2 W runs everything

Date: 2026-12-04 · Status: accepted

## Context

The Instrument must do three things at once: send USB MIDI to a Host, run a Synth, and stream audio to a Bluetooth Speaker. Bluetooth speakers use **Classic Bluetooth A2DP**, not Bluetooth Low Energy (BLE).

| Board | USB MIDI | A2DP to a Speaker | Notes |
|---|---|---|---|
| ESP32 (original) | ✗ no native USB | ✓ well proven (ESP32-A2DP library) | Would need a second chip for USB MIDI |
| ESP32-S3 | ✓ | ✗ BLE only, no Classic Bluetooth | Can't reach a Speaker |
| Teensy 4.x | ✓ excellent | ✗ no radio | Would need a Bluetooth module |
| **Pico 2 W** | ✓ TinyUSB | ✓ `A2DPSource` in the arduino-pico core | One board, ~€8, FPU for the synth maths |

## Decision

Use a single **Pico 2 W** with the arduino-pico core: TinyUSB for MIDI, `BluetoothAudio`'s `A2DPSource` for the Speaker.

## Consequences

- One board, one firmware, no inter-chip protocol.
- The A2DP source on the Pico is newer and less proven than the ESP32's. **Phase 1 of the roadmap tests it before anything is printed.** If it fails, fall back to Pico 2 W (USB MIDI, controls) + original ESP32 (synth + A2DP), linked over UART.
- Bluetooth A2DP adds roughly 100–250 ms of delay with any board. That is fine for listening and drum loops but noticeable when playing Keys live, which is why the Built-in Speaker (via an I2S Amp) is the default output and Bluetooth is optional.
