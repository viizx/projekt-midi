# Build guide

Everything from an empty desk to a working Instrument, in order. Words like Top, Base, Pad and Knob are defined in [GLOSSARY.md](GLOSSARY.md), parts and links are in [BOM.md](BOM.md), and the reasons behind the design are in [README.md](README.md).

Directions in this guide are as you'd play it: **front** is the Keys, **back** is the Knobs, **left** is the speaker, **right** is the wall with the USB port and the Power Switch.

![Exploded view](cad/out/exploded.png)

## 0. Before you start

**Tools:** soldering iron and solder, flux, wire stripper, flush cutters, multimeter, small Phillips screwdriver, hot-glue gun, tweezers.

**Not in the BOM, and good to have:** double-sided foam tape (2 mm and 1 mm), Kapton or electrical tape, heat-shrink tubing, a few header pins or jumper wires for the bench test.

**Wire colours.** Pick a scheme and keep to it: red for 3V3, black for GND, orange for VSYS/VBUS, and one colour each for the rows, columns and mux signals. It makes every later check much faster.

**Measure your parts** with calipers when they arrive and compare them with the "MEASURE" parameters in SolidCraft: the LiPo (≤ 6 × 34 × 50 mm), the speaker depth (≤ 15 mm), the joystick frame height (≤ 13 mm). If one is bigger, change its parameter and rerun `cad/build.sh` before printing, and the fit check tells you whether it still fits.

## 1. Bench test the Pico (before printing anything)

The riskiest part is the firmware, so prove it before you print.

1. Set up the Arduino IDE as in [README › Firmware](README.md#firmware).
2. Hold BOOTSEL on the Pico, plug it into the computer, and upload the core's **BluetoothAudio › A2DPSource** example. Put a Bluetooth speaker in pairing mode: it should play.
3. Upload `firmware/midisynth/midisynth.ino`. The computer should list a MIDI device called **PROJEKT-MIDI**.
4. Tack temporary wires from the Pico to the Amp (see the Amp table in step 8) and connect the speaker to the Amp's terminal. Briefly touch GP0 to GP5 with a wire: that's the lowest C, and the speaker should play it with no delay.
5. Touch GP4 to GP9 (the Pair Button): it should connect to the Bluetooth speaker.

Remove the temporary wires when done.

## 2. Print

1. **Fit test first** (`fit-test.stl`, about 15 minutes). A Switch should clip in firmly and a Pot should pass through. If not, adjust `mx_hole` / `knob_hole` and print it again.
2. **Print one Key Cap and one Knob Cap.** The Key Cap should grip a Switch stem (tune `cross_l`, `cross_w`), and the Knob Cap should press onto a pot shaft and stay (tune `shaft_d`).
3. **Print everything else** with the settings in [BOM › Print](BOM.md#print): Top (upside down), Base, Pad Sheet (TPU, external spool), 15 white and 10 black Key Caps, 4 Button Caps, 8 Knob Caps.

Clean any stringing out of the Switch, Pot and Pad holes with a craft knife.

## 3. Prepare the parts

**Charger: lower its charge current.** Do this before anything else touches it. Find the small resistor marked `122` next to the TP4056 chip (on pin 2, PROG). Desolder it and solder two 10 kΩ resistors in parallel across its pads (stacked, or one on each side of the pads). This lowers charging from 1 A to about 240 mA, so a laptop USB port can run the Instrument and charge at the same time. Why: [README › Battery](README.md#battery).

**Pots:** snap off the small locating tab beside each bushing with pliers. The Top has no hole for it.

**LiPo:** check which lead is + with the multimeter, because cheap JST leads are not always red = +. If you cut the plug off, cut and insulate **one wire at a time** so the two leads never touch. Never bend, puncture or squeeze the cell.

**Tin** every pad you will solder to (Pico, mux, Amp, charger, switch pins), so each joint later is one quick touch.

## 4. Fit the parts into the Top

![Top from below](cad/out/step-3-top-underside.png)

1. **Switches:** push the 29 Switches in from the top face until they click: 25 Keys along the front, 4 Buttons at the left end of the Pad row. Turn each one so its two metal pins point toward the back.
2. **Pots:** turn the Top over. Push the 8 Pots through the back row of holes from below, terminals facing the front (toward the Pads). Put a nut on each from the top and tighten gently: PLA cracks if you overdo it.
3. **Speaker:** hot-glue it into the round ring under the grille (back left), cone toward the grille. Glue all the way round so it doesn't buzz.
4. **Joystick:** screw the KY-023 board to the four posts beside the Knobs with M2 × 6 screws, so the stick comes up through its hole.
5. **Power Switch:** hot-glue the slide switch into its pocket in the right wall, lever out through the slot. Slide it back and forth before the glue sets to check it moves freely.

## 5. Wire the Switch matrix (on the Top)

All 29 Switches share 11 wires: 5 rows and 6 columns. Each Switch connects one row to one column through a diode, so the Pico can tell every Switch apart even when you hold chords.

**Which Switch goes where.** Keys count up the scale from the lowest C, white and black together:

| | col 0 | col 1 | col 2 | col 3 | col 4 | col 5 |
|---|---|---|---|---|---|---|
| **row 0** | C3 | C♯3 | D3 | D♯3 | E3 | F3 |
| **row 1** | F♯3 | G3 | G♯3 | A3 | A♯3 | B3 |
| **row 2** | C4 | C♯4 | D4 | D♯4 | E4 | F4 |
| **row 3** | F♯4 | G4 | G♯4 | A4 | A♯4 | B4 |
| **row 4** | C5 (top Key) | Octave Down | Octave Up | Sustain | Pair | (empty) |

The four Buttons are, left to right, Octave Down, Octave Up, Sustain, Pair.

**How to wire each Switch:**

1. **Diode:** solder a 1N4148 to the left pin of every Switch, **stripe (cathode) away from the Switch**, toward the row wire. All 29 must face the same way; one backwards diode makes that Switch dead.
2. **Rows:** run each row wire past its Switches and solder it to the free end (stripe end) of each of their diodes.
3. **Columns:** run each column wire to the right pin of its Switches.
4. Leave every row and column wire about **10 cm longer** than it needs to be, so the Top can lie open beside the Base. Label the ends (R0–R4, C0–C5) with tape.

Rows and columns zig-zag between the white and black Keys. That's fine: what matters is that each Switch has one row and one column. Where a row and a column wire cross, they must stay insulated from each other.

**Check:** with the multimeter in diode mode, red probe on a column end and black on a row end, pressing a Switch at that crossing should read about 0.6 V, and releasing it should read nothing.

## 6. Wire the Pots, Joystick and speaker (on the Top)

**Pots.** Looking from above with the terminals toward you, each Pot has a left, middle and right lug.

- Link all the **left lugs** together with one black wire (GND).
- Link all the **right lugs** together with one red wire (3V3).
- Give each **middle lug** its own wire, labelled K1–K8 from left to right. These go to the mux.

If a Knob later turns the wrong way, swap that Pot's left and right lugs.

**Joystick.** Five pins: **GND**, **+5V**, **VRx**, **VRy**, **SW**. Solder wires to GND, +5V, VRx and VRy; leave SW free. The +5V pin gets 3.3 V, not 5 V (see step 8).

**Speaker.** Two wires, long enough to reach the Amp's terminal on the Base (back middle).

**Power Switch.** Two wires: one on the **middle** pin, one on **either outer** pin.

## 7. Build the perfboard

The perfboard sits at the front left of the Base, under the Buttons and the lowest Keys. Lay it out like the CAD model: mux across the back half, the eight 10 kΩ resistors in a row along the front.

1. **Rails.** Run one 3V3 rail and one GND rail along the board as bare wire.
2. **Mux.** Solder the CD74HC4067 breakout on short header pins (it sits about 2.5 mm above the board). Connect **VCC → 3V3 rail**, **GND → GND rail**, **EN → GND rail** (EN must be low or the mux does nothing).
3. **Resistors.** One 10 kΩ from each of mux **C0–C7** to the GND rail. These pull each FSR's channel down, so a Pad reads zero when nobody touches it.
4. **Off-board wires to the Pico:** **SIG**, **S0**, **S1**, **S2**, **S3**, plus a 3V3 and a GND wire to feed the rails.

| Mux channel | Goes to |
|---|---|
| C0 – C7 | FSR 1–8 (Pads left to right: kick, snare, closed hat, open hat, clap, low tom, high tom, cowbell), each also through its 10 kΩ to GND |
| C8 – C15 | Pot middle lugs K1–K8 (Knobs left to right: waveform, cutoff, resonance, attack, decay, sustain, release, volume) |

## 8. Fit the Base

![Electronics on the Base](cad/out/step-1-base.png)

1. **Pico:** stick it down at the back right on **2 mm** foam tape, USB port just inside the slot in the right wall. Thinner tape and the USB plug hits the Base. Solder wires straight to its pads, no header pins.
2. **Perfboard:** front left, on foam tape.
3. **Amp:** back middle, behind where the Pots will hang, on foam tape. Not under the speaker.
4. **FSRs:** one on each of the 8 round posts, held with a small piece of tape, tail bent down beside the post. Solder one leg of each FSR to 3V3 and the other to its mux channel C0–C7. FSR legs melt easily: solder quickly, or use the crimp connectors many FSRs come with.
5. **LiPo:** flat under where the right-hand Keys go, on **1 mm** foam tape. Nothing may press on it.
6. **Charger:** beside the LiPo toward the right wall, on 1 mm foam tape, with Kapton under it.

### Pico connections

Pin numbers count the Pico's edge pads: pin 1 is GP0 next to the USB port, going down that side to pin 20, then back up the other side to pin 40 (VBUS, also next to the USB port).

| Pico pin | Name | Goes to |
|---|---|---|
| 1, 2, 4, 5, 6 | GP0 – GP4 | Matrix rows R0 – R4 |
| 7, 9, 10, 11, 12, 14 | GP5 – GP10 | Matrix columns C0 – C5 |
| 16, 17, 19, 20 | GP12 – GP15 | Mux S0 – S3 |
| 21 | GP16 | Amp BCLK |
| 22 | GP17 | Amp LRC |
| 24 | GP18 | Amp DIN |
| 25 | GP19 | Amp SD |
| 31 | GP26 | Mux SIG |
| 32 | GP27 | Joystick VRx |
| 34 | GP28 | Joystick VRy |
| 36 | 3V3(OUT) | Perfboard 3V3 rail, Pot right-lug wire, Joystick +5V pin |
| 38 | GND | Perfboard GND rail, Pot left-lug wire, Joystick GND, Amp GND, charger IN− and OUT− |
| 39 | VSYS | Amp VIN, and the stripe end of the 1N5817 (step 9) |
| 40 | VBUS | Charger IN+ |

**Amp:** VIN → VSYS, GND → GND, BCLK/LRC/DIN/SD as above, **GAIN left unconnected**. Speaker wires to the Amp's + and − screw terminal.

**Never connect VSYS or VBUS to the Pots, FSRs, mux or Joystick.** The Pico's analog inputs take 3.3 V at most.

## 9. Battery wiring (leave the LiPo unconnected for now)

![Right side](cad/out/right-side.png)

```
LiPo + / −  ── charger B+ / B−
Pico VBUS   ── charger IN+          GND ── charger IN−
charger OUT+ ── Power Switch middle pin
Power Switch outer pin ── 1N5817 ──▶|── Pico VSYS   (stripe toward VSYS)
charger OUT− ── GND
```

1. Solder IN+, IN−, OUT+ and OUT− on the charger now. **Leave B+ and B− empty** until step 11.
2. Solder the 1N5817 between the Power Switch wire and VSYS, stripe toward VSYS, and cover it with heat-shrink.

The charger's own USB-C socket stays unused: it charges through the Pico's USB cable.

## 10. Check, flash, and test everything with the Top open

Lay the Top open beside the Base, wires still connected.

**Before power, with the multimeter (continuity / resistance):**
- 3V3 to GND: not a short.
- VSYS to GND and VBUS to GND: not a short.
- Each row to each column with nothing pressed: open.

**Power up from USB** (LiPo still unconnected), keeping your hands off the Joystick: it learns its centre at power-on.
- VSYS to GND reads about 4.7–5 V, 3V3 to GND about 3.3 V.
- Upload the firmware if you haven't already (hold BOOTSEL while plugging in).

**Test every control** in a MIDI monitor (for example the free *MIDI Monitor* app on a Mac, or any DAW):

| Control | Expect |
|---|---|
| Each Key | Note on/off, channel 1, notes 48 (lowest C) to 72, and sound from the speaker |
| Each Pad | Note on channel 10 (36, 38, 42, 46, 39, 45, 50, 56 left to right), louder when hit harder |
| Each Knob | CC 70–77, left to right; the sound changes |
| Joystick left/right | Pitch bend |
| Joystick up | CC 1 (modulation) |
| Octave Down / Up | Keys play 12 notes lower / higher |
| Sustain | CC 64; notes keep sounding while it's held |
| Pair | Connects to a Bluetooth speaker in pairing mode; the built-in speaker goes quiet |

**If something is wrong:**
- **A whole row or column dead:** that row/column wire or its Pico pin.
- **One Switch dead:** its diode is backwards or a joint is cold.
- **Pressing one Key plays two notes:** a row or column is shorted to its neighbour.
- **A Pad always on:** its 10 kΩ isn't connected to GND.
- **Pads or Knobs swapped:** their mux channels are swapped. Swap the wires, or the order in the firmware.
- **Pitch bend goes the wrong way, or up/down bends:** the joystick is turned; swap VRx and VRy wires or turn the board.

## 11. Connect and test the Battery

1. Unplug USB and slide the Power Switch to off.
2. Solder the LiPo to the charger: **+ to B+, − to B−**, double-checked with the multimeter. Reversed, it destroys the charger.
3. **Switch on, no USB:** the Instrument should start and play.
4. **Plug USB in:** the charger's LED shows charging (usually red; blue or green when full). It plays and charges at once.
5. **Switch off, USB still in:** it keeps running from USB and keeps charging. Unplug: it turns off.

## 12. Close it up

![Pad Sheet in place](cad/out/step-2-pad-sheet.png)

1. **Pad Sheet:** lay it over the posts, each Pad resting on its FSR. Nothing holds it yet.
2. **Tidy the wires:** bundle them with tape so none sit on the FSRs, the LiPo, or under a Switch. Fold the slack toward the back.
3. **Close:** fold the Top onto the Base so the Pads come up through their holes and the USB port lines up with its slot. Press gently; nothing should need force. If something does, open it and find the wire in the way.
4. **Screws:** four M3 × 8 self-tapping screws from below into the corners. Snug, not tight: they cut their own thread in PLA.
5. **Caps:** press on the 15 white and 10 black Key Caps and the 4 Button Caps.
6. **Knob Caps:** turn each Pot fully left first, then press its Cap on with the pointer at about 7 o'clock. Colours left to right: sky blue, green, white, orange, then the same again.

![Finished](cad/out/step-4-assembled.png)

## 13. Tune

Constants at the top of `firmware/midisynth/midisynth.ino`, changed and uploaded again over USB:

| Constant | Change it when |
|---|---|
| `kPadOn` / `kPadOff` | Pads trigger by themselves (raise) or need too much force (lower) |
| `kPadMax` | The hardest hits don't reach full Velocity (lower) |
| `kKnobHysteresis` | A Knob sends CCs while untouched (raise) or feels steppy (lower) |
| `kJoyDeadzone` | Pitch bend drifts when you let go (raise) |
| `kBendRange` | You want a wider or narrower bend (in semitones) |

## Optional: Line Out

For headphones or a bigger amplifier, add a PCM5102A DAC board and hot-glue it inside the right wall so its 3.5 mm jack lines up with the Line Out hole. Wire its BCK, LCK and DIN in parallel with the Amp's BCLK, LRC and DIN (GP16, GP17, GP18), VIN to 3V3, GND to GND, and its SCK pin to GND.
