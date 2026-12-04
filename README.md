# PROJEKT-MIDI

A 3D-printed mini MIDI Synth styled after the Teenage Engineering OP-1: a thin, light-grey slab with rounded corners, one row of Pads and one row of colourful Knobs above the Keys, and no screen. It plays its own sound through its **Built-in Speaker** (or a **Bluetooth Speaker**) and sends **USB MIDI** to a computer at the same time. Words used here are defined in [GLOSSARY.md](GLOSSARY.md).

![Enclosure](cad/out/iso.png)

- **25 Keys** (2 octaves + C) on MX switches, with Octave Shift ±3
- **8 Pads** with Velocity, playing a built-in drum Kit (MIDI channel 10)
- **8 Knobs** shaping the Patch (waveform, cutoff, resonance, attack, decay, sustain, release, volume) and sending CC 70–77
- **Joystick**: pitch bend left/right, modulation up
- **4 Buttons**: Octave Down, Octave Up, Sustain, Pair
- **40 mm Built-in Speaker** under a printed grille, with no delay; it goes quiet while a Bluetooth Speaker is connected
- **Built-in Battery**: roughly 6–10 hours of playing (estimate), charges over the same USB cable, with a Power Switch on the right side
- 250 × 124 mm and 22.5 mm thick (the Caps stand on top), prints on a Bambu Lab P1S, about €87 in parts mixing AliExpress and amazon.de (€161 from amazon.de alone), plus about €66 of filament if you have none, with links in [BOM.md](BOM.md)

## Repo map

| Path | What |
|---|---|
| [GLOSSARY.md](GLOSSARY.md) | Shared vocabulary |
| [BOM.md](BOM.md) | What to buy and what to print |
| [docs/adr/](docs/adr/) | Why the big choices were made |
| [cad/midi-synth.json](cad/midi-synth.json) | **Source of the CAD**: a SolidCraft script with every dimension as a named User Parameter |
| [cad/assembly.py](cad/assembly.py) | Writes `cad/assembly.json`: every Part in place plus the bought parts at datasheet size, each size a User Parameter with its source |
| [cad/build.sh](cad/build.sh) | Rebuilds `cad/out/midi-synth.sc`, one STL per Part, the assembly, a fit check and the assembly pictures |
| [firmware/midisynth/](firmware/midisynth/) | Arduino sketch for the Pico 2 W; `synth.h` is the sound engine |
| [firmware/test/synth_test.cpp](firmware/test/synth_test.cpp) | Runs the sound engine on your Mac and writes a WAV to listen to |

## Roadmap

1. **Prove the board (before printing anything).** Pico 2 W on a breadboard:
   - Flash the core's `BluetoothAudio › A2DPSource` example and hear it on your Speaker.
   - Flash `firmware/midisynth`, press Pair (a jumper from GP4 to GP9 acts as the Pair Button), check the Host sees a "PROJEKT-MIDI" MIDI device.
   - Wire the Amp and speaker on the breadboard and play a Key: it should sound with no delay.
2. **Fit test.** Print `fit-test.stl` (~15 min). A Switch should clip in firmly and a Pot should pass through. Adjust `mx_hole` / `knob_hole` if not, and print Key Caps until the cross socket grips a Switch (`cross_l`, `cross_w`), and a Knob Cap until it grips a pot shaft (`shaft_d`).
3. **Print everything** from the print table in [BOM.md](BOM.md).
4. **Assemble and wire** ([Assembly](#assembly) and [Wiring](#wiring) below).
5. **Tune.** Calibration constants at the top of `midisynth.ino`: Pad thresholds, Knob hysteresis, Joystick deadzone.
6. **Later ideas, not built yet:** play the Synth from the Host over MIDI, arpeggiator, Patch memory, Key Velocity (see [ADR 0002](docs/adr/0002-mx-switches-for-keys.md)), a battery gauge.

## CAD (SolidCraft)

Open `cad/out/midi-synth.sc` in SolidCraft. Every size is a User Parameter (Modify › Change Parameters), and the favourites are listed first. Change one and the whole model updates.

To regenerate from the script, for example after editing it or to try a value without opening the app:

```bash
cad/build.sh
```

```bash
cad/build.sh --param key_pitch=17mm --param case_w=252mm
```

`cad/out/assembly.sc` is the whole Instrument put together. Set its `explode` parameter to 1 to pull the layers apart, or `press` to 1 to hold every Key down.

The `.json` script is the source of truth, and edits made only in the app are lost on the next rebuild. To keep them, write the change back into the script, or export the app's history with `solidcraft-cli script out/midi-synth.sc --out midi-synth.json`.

## Assembly

![Exploded view](cad/out/exploded.png)

Four layers, held by four screws from below, so it opens again for repairs. Bought parts are modelled at their datasheet size (sources in [cad/assembly.py](cad/assembly.py)); wires aren't drawn.

**Fit check.** `cad/build.sh` runs SolidCraft's interference check on the assembly twice, Keys up and Keys held down, and fails if any two parts overlap. The only overlaps it allows are the self-tapping screws in their pilot holes and the Knob Caps' press fit on the knurl. It currently passes. The tightest gaps are 0.37 mm between neighbouring Switches, 0.65 mm between the USB plug and the Base, and 0.85 mm between a Key Cap and its Switch.

![Cut through the Buttons and Pads](cad/out/section.png)

| | |
|---|---|
| ![Step 1](cad/out/step-1-base.png) | **1. Electronics on the Base.** Stick the Pico down with 2 mm double-sided foam tape (thinner and the USB plug hits the Base), its USB port just inside the slot in the right wall. Solder wires straight to its pads, no header pins. The perfboard with the mux and the eight 10 kΩ resistors goes at the front left, under the Buttons and the lowest Keys, and the Amp at the back, in the middle, where the Knobs will be (not under the speaker, so a speaker up to 15 mm deep fits). Put one FSR on each round post with a small piece of tape. Tape the LiPo flat under where the right-hand Keys go and the charger board beside it, toward the right wall (both on 1 mm foam tape, nothing pressing on the cell). |
| ![Step 2](cad/out/step-2-pad-sheet.png) | **2. Pad Sheet on the FSRs.** Lay the Pad Sheet over the posts so each Pad sits on its FSR. Nothing holds it yet: closing the Top clamps its edges. |
| ![Step 3](cad/out/step-3-top-underside.png) | **3. Parts into the Top, then wire.** Clip the 29 Switches in from the top face. Turn the Top over: snap the small locating tab off each Pot, push the 8 Pots through from below with the terminals facing the front, toward the Pads and tighten their nuts on top, hot-glue the speaker into its ring under the grille, cone toward the grille, screw the Joystick to its four posts with M2 screws, and hot-glue the Power Switch into its pocket in the right wall with the lever through the slot. Then solder the matrix and wire everything as in [Wiring](#wiring), leaving about 10 cm of slack so the Top can lie open next to the Base. |
| ![Step 4](cad/out/step-4-assembled.png) | **4. Close and put the Caps on.** Fold the Top onto the Base so the Pads come up through their holes, and fix it with four M3 × 8 screws from below. Press on the Key Caps, Button Caps and Knob Caps. Turn each Pot fully left before its Knob Cap goes on, with the pointer at about 7 o'clock. |

## Wiring

All signals are 3.3 V. **Only the Amp and the charger get the raw supply (VSYS, VBUS). Never connect them to the Pots, FSRs, mux or Joystick**, because the Pico's analog inputs are 3.3 V max.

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
| VSYS | Amp VIN (so it also plays on the Battery); leave the Amp's GAIN pin unconnected. Speaker to the Amp's + and − terminals. Also the 1N5817's stripe end, see [Battery](#battery) |
| VBUS (5 V) | Charger IN+ |
| 3V3(OUT) | Mux VCC, Pot ends, FSRs, Joystick +5V pin (yes, feed it 3.3 V) |
| GND | Mux GND + EN, Pot ends, 10 kΩ resistors, Joystick GND, charger IN− and OUT− |

**Switch matrix.** Switch number `n` sits at row `n ÷ 6`, column `n mod 6`. Keys are `n = 0…24` from the lowest C upward. Buttons are 25 Octave Down, 26 Octave Up, 27 Sustain, 28 Pair. Each switch goes column wire → switch → diode → row wire, **with the diode's stripe (cathode) toward the row**.

**Mux channels.** 0–7 are the Pads, left to right. 8–15 are the Knobs, left to right.

- **FSR:** one leg to 3V3, the other to its mux channel *and* through 10 kΩ to GND.
- **Pot:** outer legs to 3V3 and GND, middle leg to its mux channel. Swap the outer legs if a Knob turns the wrong way.

## Battery

![Right side: Power Switch, Line Out hole, USB](cad/out/right-side.png)

This is the second-power-source wiring from Raspberry Pi's Pico 2 W datasheet (section 3.5): the Battery feeds VSYS through a Schottky diode, so USB and Battery never feed each other and the higher one powers the Instrument.

```
LiPo ── charger B+ / B−
charger IN+ ── Pico VBUS        charger IN− ── GND
charger OUT+ ── Power Switch (middle pin) ── outer pin ── 1N5817 ──▶|── Pico VSYS (stripe toward VSYS)
charger OUT− ── GND
```

| Power Switch | USB plugged in | What happens |
|---|---|---|
| either | yes | Runs from USB and charges the Battery |
| on | no | Runs from the Battery |
| off | no | Off |

The charger's own USB-C socket stays unused: it charges through the Pico's USB, so one cable does everything.

**Lower the charge current before you fit the charger.** The board charges at 1 A, set by the small resistor wired to pin 2 (PROG) of the TP4056 chip, marked `122` (1.2 kΩ). A laptop USB port gives only 500 mA in total, so the Pico would brown out while charging. Desolder that resistor and put two of your 10 kΩ resistors in parallel across its pads (5 kΩ). The TP4056 datasheet's formula, 1200 V ÷ R, gives about 240 mA: a full charge then takes about 6 hours.

On the Battery the Amp runs at 3.4–3.9 V instead of 5 V, so the Built-in Speaker's loudest setting is a little quieter.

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

**Using it:** slide the Power Switch on, or plug in USB, and play, and the sound comes from the Built-in Speaker. For a bigger sound, put a Bluetooth Speaker in pairing mode and press **Pair**. The Instrument connects to the first one it finds and the Built-in Speaker goes quiet. On a computer, any DAW sees "PROJEKT-MIDI" as a MIDI input.

## Known limits

- **Bluetooth delay** of ~100–250 ms is a property of A2DP. The Built-in Speaker and Line Out have none.
- **The Built-in Speaker is small.** In a 22 mm case, bass is weak; it's for practice. Use Bluetooth or Line Out for a full sound.
- **Keys have no Velocity** ([ADR 0002](docs/adr/0002-mx-switches-for-keys.md)).
- **Unverified on hardware.** The firmware hasn't been compiled for or run on a Pico yet. Two things to check first: that the A2DP sample rate is 44.1 kHz, and whether it reconnects to a known Speaker on its own (until then, press Pair after power-on).
- **The joystick fit is an estimate.** No KY-023 drawing exists; sellers quote 26–32 mm tall. The model assumes an 11 mm gimbal frame and a 24 mm cap, and the Top's posts are 12 mm to clear it. Measure yours and set `joy_body_h`, `joy_total`, `joy_cap_d` (assembly) and `joy_post_l` (design), then rerun `cad/build.sh`. The thin case allows a frame up to 13 mm (`joy_post_l` 14 mm); a taller one puts the board's solder joints on the Base. Its tilt isn't checked.
- **Battery life is an estimate** (about 100–150 mA average, not measured), and there's no battery gauge yet. The Pico 2 W can read VSYS on ADC 3 between wireless transfers, which would make one possible.
- **The Power Switch is a 0.5 A part.** The Instrument averages well under that; the loudest notes peak near it.
- **Other values marked "MEASURE"** in the parameters (joystick holes, speaker depth, USB plug size, LiPo size) are typical values. Check them against your actual parts.
