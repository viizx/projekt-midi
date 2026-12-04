# PROJEKT-MIDI

A 3D-printed mini MIDI Synth inspired by AKAI's mini controllers. It plays its own sound through its **Built-in Speaker** (or a **Bluetooth Speaker**) and sends **USB MIDI** to a computer at the same time. Words used here are defined in [GLOSSARY.md](GLOSSARY.md).

![Enclosure](cad/out/iso.png)

- **25 Keys** (2 octaves + C) on MX switches, with Octave Shift ±3
- **8 Pads** with Velocity, playing a built-in drum Kit (MIDI channel 10)
- **8 Knobs** shaping the Patch (waveform, cutoff, resonance, attack, decay, sustain, release, volume) and sending CC 70–77
- **Joystick**: pitch bend left/right, modulation up
- **4 Buttons**: Octave Down, Octave Up, Sustain, Pair
- **40 mm Built-in Speaker** under a printed grille, with no delay; it goes quiet while a Bluetooth Speaker is connected
- 250 × 192 × 32 mm, prints on a Bambu Lab P1S, about €81 in bought parts ([BOM.md](BOM.md))

## Repo map

| Path | What |
|---|---|
| [GLOSSARY.md](GLOSSARY.md) | Shared vocabulary |
| [BOM.md](BOM.md) | What to buy and what to print |
| [docs/adr/](docs/adr/) | Why the big choices were made |
| [cad/midi-synth.json](cad/midi-synth.json) | **Source of the CAD**: a SolidCraft script with every dimension as a named User Parameter |
| [cad/build.sh](cad/build.sh) | Rebuilds `cad/out/midi-synth.sc` and one STL per Part |
| [firmware/midisynth/](firmware/midisynth/) | Arduino sketch for the Pico 2 W; `synth.h` is the sound engine |
| [firmware/test/synth_test.cpp](firmware/test/synth_test.cpp) | Runs the sound engine on your Mac and writes a WAV to listen to |

## Roadmap

1. **Prove the board (before printing anything).** Pico 2 W on a breadboard:
   - Flash the core's `BluetoothAudio › A2DPSource` example and hear it on your Speaker.
   - Flash `firmware/midisynth`, press Pair (a jumper from GP4 to GP9 acts as the Pair Button), check the Host sees a "PROJEKT-MIDI" MIDI device.
   - Wire the Amp and speaker on the breadboard and play a Key: it should sound with no delay.
2. **Fit test.** Print `fit-test.stl` (~15 min). A Switch should clip in firmly and a Pot should pass through. Adjust `mx_hole` / `knob_hole` if not, and print Key Caps until the cross socket grips a Switch (`cross_l`, `cross_w`).
3. **Print everything** from the print table in [BOM.md](BOM.md).
4. **Assemble and wire** (below).
5. **Tune.** Calibration constants at the top of `midisynth.ino`: Pad thresholds, Knob hysteresis, Joystick deadzone.
6. **Later ideas, not built yet:** play the Synth from the Host over MIDI, arpeggiator, Patch memory, Key Velocity (see [ADR 0002](docs/adr/0002-mx-switches-for-keys.md)), battery.

## CAD (SolidCraft)

Open `cad/out/midi-synth.sc` in SolidCraft. Every size is a User Parameter (Modify › Change Parameters), and the favourites are listed first. Change one and the whole model updates.

To regenerate from the script, for example after editing it or to try a value without opening the app:

```bash
cad/build.sh
```

```bash
cad/build.sh --param key_pitch=17mm --param case_w=252mm
```

The `.json` script is the source of truth, and edits made only in the app are lost on the next rebuild. To keep them, write the change back into the script, or export the app's history with `solidcraft-cli script out/midi-synth.sc --out midi-synth.json`.

## Wiring

All signals are 3.3 V. **Only the Amp gets 5 V (VBUS). Never connect 5 V to the Pots, FSRs, mux or Joystick**, because the Pico's analog inputs are 3.3 V max.

| Pico pin | Goes to |
|---|---|
| GP0 – GP4 | Matrix rows 0–4 |
| GP5 – GP10 | Matrix columns 0–5 |
| GP12 – GP15 | Mux S0 – S3 |
| GP26 (ADC0) | Mux SIG |
| GP27 (ADC1) | Joystick VRx |
| GP28 (ADC2) | Joystick VRy |
| GP16 / GP17 / GP18 | Amp BCLK / LRC / DIN, and the optional DAC's BCK / LCK / DIN in parallel (tie DAC SCK to GND) |
| GP19 | Amp SD (the firmware pulls it LOW to mute the Built-in Speaker) |
| VBUS (5 V) | Amp VIN; leave the Amp's GAIN pin unconnected. Speaker to the Amp's + and − terminals |
| 3V3(OUT) | Mux VCC, Pot ends, FSRs, Joystick +5V pin (yes, feed it 3.3 V) |
| GND | Mux GND + EN, Pot ends, 10 kΩ resistors, Joystick GND |

**Switch matrix.** Switch number `n` sits at row `n ÷ 6`, column `n mod 6`. Keys are `n = 0…24` from the lowest C upward. Buttons are 25 Octave Down, 26 Octave Up, 27 Sustain, 28 Pair. Each switch goes column wire → switch → diode → row wire, **with the diode's stripe (cathode) toward the row**.

**Mux channels.** 0–7 are the Pads (left to right, front row then back row). 8–15 are the Knobs (left column bottom to top, then right column).

- **FSR:** one leg to 3V3, the other to its mux channel *and* through 10 kΩ to GND.
- **Pot:** outer legs to 3V3 and GND, middle leg to its mux channel. Swap the outer legs if a Knob turns the wrong way.

The Pico sits on the Base under the Knobs, with its USB port at the slot in the right wall; fix it with double-sided foam tape. The FSRs sit on the round posts of the Base, under the Pad Sheet. The speaker is hot-glued face-up into the ring under the grille behind the Pads; the Amp can go on the Base anywhere near it.

## Firmware

**Arduino IDE setup**

1. Add this URL to Preferences › Additional boards manager URLs: `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json`
2. Install **Raspberry Pi Pico/RP2040/RP2350** in the Boards Manager.
3. Install **MIDI Library** (Francois Best) in the Library Manager.
4. In the Tools menu, set Board to *Raspberry Pi Pico 2 W*, USB Stack to *Adafruit TinyUSB*, and IP/Bluetooth Stack to *IPv4 + Bluetooth*.
5. Open `firmware/midisynth/midisynth.ino` and upload. To flash, hold BOOTSEL while plugging in.

**Try the sound engine on the Mac** (no hardware needed). This runs the checks and writes `demo.wav`:

```bash
clang++ -std=c++17 -O2 -I firmware/midisynth firmware/test/synth_test.cpp -o /tmp/synth_test && /tmp/synth_test demo.wav && afplay demo.wav
```

**Using it:** plug in USB power and play, and the sound comes from the Built-in Speaker. For a bigger sound, put a Bluetooth Speaker in pairing mode and press **Pair**. The Instrument connects to the first one it finds and the Built-in Speaker goes quiet. On a computer, any DAW sees "PROJEKT-MIDI" as a MIDI input.

## Known limits

- **Bluetooth delay** of ~100–250 ms is a property of A2DP. The Built-in Speaker and Line Out have none.
- **The Built-in Speaker is small.** In a 30 mm case, bass is weak; it's for practice. Use Bluetooth or Line Out for a full sound.
- **Keys have no Velocity** ([ADR 0002](docs/adr/0002-mx-switches-for-keys.md)).
- **Unverified on hardware.** The firmware hasn't been compiled for or run on a Pico yet. Two things to check first: that the A2DP sample rate is 44.1 kHz, and whether it reconnects to a known Speaker on its own (until then, press Pair after power-on).
- **CAD dimensions marked "MEASURE"** in the parameters (joystick holes, pot D-shaft) are typical values. Check them against your actual parts.
