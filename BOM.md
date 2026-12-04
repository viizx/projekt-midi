# Bill of Materials

Rule: print everything that can be printed, buy only what can't. Prices are rough AliExpress/Amazon figures in EUR (Dec 2026); check before ordering.

## Buy

| Qty | Part | Why it can't be printed | ≈ € |
|---|---|---|---|
| 1 | **Raspberry Pi Pico 2 W** (get the **WH** version with headers if you prefer not to solder them) | Brain: USB MIDI + Bluetooth audio, see [ADR 0001](docs/adr/0001-pico-2-w-single-board.md) | 8 |
| 29 (+6 spare) | **MX-compatible mechanical switches**, linear (e.g. Gateron/Outemu Red, 3-pin or 5-pin) | 25 Keys + 4 Buttons, see [ADR 0002](docs/adr/0002-mx-switches-for-keys.md) | 10 |
| 29 | **1N4148 diodes** (a pack of 100) | Key matrix, stops ghost notes | 2 |
| 8 | **FSR402** force-sensing resistors (round 12.7 mm) | Pad Velocity | 35 |
| 8 | **10 kΩ resistors** | FSR voltage dividers | 1 |
| 8 | **B10K linear pots, M7 threaded bushing, 6 mm D shaft** (e.g. WH148 or RV16, ~15 mm shaft) | Knobs | 6 |
| 1 | **40 mm round speaker, 8 Ω, 2–3 W** (frame ≤ 40 mm, ≤ 15 mm deep) | Built-in Speaker. Use 8 Ω, not 4 Ω: a 4 Ω speaker draws enough current to reset the Pico on laptop USB | 2 |
| 1 | **MAX98357A I2S amplifier board** | The Amp: turns the Pico's digital audio into speaker power | 4 |
| 1 | **CD74HC4067 16-channel analog mux breakout** | Pico has only 3 analog inputs; this gives 16 | 2 |
| 1 | **KY-023 thumb joystick module** | Joystick | 1 |
| 4 | **M3 × 8 mm screws**, self-tapping or machine | Top to Base | 1 |
| 4 | **M2 × 6 mm self-tapping screws** | Joystick module | 1 |
| 1 | **Hookup wire**, 26 AWG, several colours (+ solid-core for the matrix if you like) | Wiring | 5 |
| 1 | **Small perfboard** (~5 × 7 cm) | Mux, resistors, Pico | 2 |
| 1 | **Micro-USB data cable** (you probably have one) | Power + MIDI | — |
| | | **Total** | **≈ 81** |

### Optional

| Qty | Part | When | ≈ € |
|---|---|---|---|
| 1 | **PCM5102A I2S DAC module with 3.5 mm jack** | Line Out for headphones or a bigger amplifier. Shares the Amp's three audio pins | 4 |
| 1 | Velostat sheet + copper tape | Cheaper DIY replacement for the 8 FSRs, less consistent | 8 |

### Filament

| Material | For | ≈ amount |
|---|---|---|
| PLA or PETG, main colour | Top, Base, Knob Caps, Button Caps | 450 g |
| PLA/PETG white + black | Key Caps | 60 g |
| **TPU 95A** | Pad Sheet (+ optional feet). The P1S prints TPU from an external spool, **not through the AMS** | 40 g |

### Tools you need
Soldering iron + solder, wire stripper, flush cutters, multimeter, small screwdriver.

## Print

Every STL is in `cad/out/` (rebuild with `cad/build.sh`). Bambu Studio, 0.4 mm nozzle, 0.2 mm layers unless noted.

| Qty | Part | File | Material | Orientation / notes |
|---|---|---|---|---|
| 1 | **Fit Test** (print first) | `fit-test.stl` | same as Top | Flat. Check one Switch clips in firmly and a Pot fits. Adjust `mx_hole` / `knob_hole` in SolidCraft if not |
| 1 | **Top** | `top.stl` | PLA/PETG | **Upside down** (top surface on the bed, textured PEI looks great). No supports. 3 walls, 15 % infill. ~250 × 192 mm, uses nearly the whole bed width |
| 1 | **Base** | `base.stl` | PLA/PETG | Flat, posts up. No supports |
| 1 | **Pad Sheet** | `pad-sheet.stl` | TPU 95A | Web on the bed, pads up. Slow (~3 mm³/s) |
| 15 | **Key Cap White** | `key-cap-white.stl` | white | **Flip so the top face is on the bed**, stem up. 0.12 mm layers make the cross socket fit better |
| 10 | **Key Cap Black** | `key-cap-black.stl` | black | Same as white |
| 4 | **Button Cap** | `button-cap.stl` | any | Same as Key Caps |
| 8 | **Knob Cap** | `knob-cap.stl` | any | Flip so the top (with pointer groove) is on the bed |
