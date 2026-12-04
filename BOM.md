# Bill of Materials

Rule: print everything that can be printed, buy only what can't.

## Buy

Links are amazon.de listings that deliver to Croatia, checked on 4 Dec 2026. Prices are per order (most are multi-packs, so you get spares) and don't include shipping: orders Amazon ships itself are free over €49. The AliExpress column is the cheaper option, delivered to Croatia in 1–3 weeks, and most of those listings ship free. On a listing with options, pick the one named in the link. Taking the cheaper of the two for each part comes to €86.77.

| Need | Part | Why it can't be printed | amazon.de order | AliExpress (cheaper) |
|---|---|---|---|---|
| 1 | **Raspberry Pi Pico 2 W** | Brain: USB MIDI + Bluetooth audio, see [ADR 0001](docs/adr/0001-pico-2-w-single-board.md) | [1 board, no headers, €14.38](https://www.amazon.de/dp/B0DNZKYGWP) · [with headers, €23.63](https://www.amazon.de/dp/B0DP431VXF) | Amazon is cheaper |
| 29 | **MX-compatible mechanical switches**, linear, 3-pin | 25 Keys + 4 Buttons, see [ADR 0002](docs/adr/0002-mx-switches-for-keys.md) | [50 pcs, €9.44](https://www.amazon.de/dp/B0H6Q4XTZJ) | [30 Outemu Linear Red, €7.39](https://www.aliexpress.com/item/1005008431132461.html) |
| 29 | **1N4148 diodes** | Key matrix, stops ghost notes | [100 pcs, €5.24](https://www.amazon.de/dp/B07YZ8G7TG) | [100 pcs, €0.96](https://www.aliexpress.com/item/1005002339916163.html) |
| 8 | **FSR402** force-sensing resistors (round 12.7 mm) | Pad Velocity | [3 pcs, €6.89, **order 3**](https://www.amazon.de/dp/B0HK8Q8MQN): €20.67, +€13.30 shipping, arrives January. Faster from Amazon: [1 pc, €8.10](https://www.amazon.de/dp/B074QNZDPX) | [10 pcs, €16.95](https://www.aliexpress.com/item/1005009392826205.html) |
| 8 | **10 kΩ resistors** | FSR voltage dividers | [100 pcs, €6.68](https://www.amazon.de/dp/B0G8FG4GJ4) | [100 pcs, pick 10K, €0.62](https://www.aliexpress.com/item/1005002489867848.html) |
| 8 | **B10K linear pots, M7 threaded bushing, 6 mm knurled shaft** (WH148, ~15 mm shaft) | Knobs. Must be the 15 mm shaft (L15): the printed Knob Cap grips its 7 mm knurled tip. Tune `shaft_d` if loose | [10 pcs with nuts, €8.39](https://www.amazon.de/dp/B07ZHZ7DYN) | [10 pcs, pick 10K Ohm, €3.76](https://www.aliexpress.com/item/1005006997612306.html) |
| 1 | **40 mm round speaker, 8 Ω, 2–3 W** (frame ≤ 40 mm, ≤ 15 mm deep) | Built-in Speaker. Use 8 Ω, not 4 Ω: a 4 Ω speaker draws enough current to reset the Pico on laptop USB | [2 pcs, 5 mm deep, €9.65](https://www.amazon.de/dp/B0D59V1RZF) | [5 pcs, €5.18](https://www.aliexpress.com/item/1005010551714563.html), check the depth |
| 1 | **MAX98357A I2S amplifier board** | The Amp: turns the Pico's digital audio into speaker power | [2 pcs, €7.76](https://www.amazon.de/dp/B0FQBPG32X) | [1 board, €3.54](https://www.aliexpress.com/item/1005005383121121.html) |
| 1 | **CD74HC4067 16-channel analog mux breakout** | Pico has only 3 analog inputs; this gives 16 | [5 pcs, €6.29](https://www.amazon.de/dp/B07PPKRVGW) | [1 board, €1.95](https://www.aliexpress.com/item/1005012299591030.html) |
| 1 | **KY-023 thumb joystick module** | Joystick | [5 pcs, €8.39](https://www.amazon.de/dp/B077Z8QN3S) | [1 pc, €0.51](https://www.aliexpress.com/item/1005009009852719.html) |
| 4 + 4 | **M3 × 8 mm and M2 × 6 mm self-tapping screws** | Top to Base; Joystick module | [1080-piece M2/M2.5/M3 set, €7.34](https://www.amazon.de/dp/B0CWSST7RH) | Amazon is cheaper |
| ~10 m | **Hookup wire**, 26 AWG, several colours | Wiring | [6 colours × 6 m, €11.55](https://www.amazon.de/dp/B0C9MB4DTY) | [pick 26 AWG, 6 × 3 m, €4.75](https://www.aliexpress.com/item/1005010394567962.html) |
| 1 | **Small perfboard** (~5 × 7 cm) | Mux, resistors, Pico | [kit, €7.30](https://www.amazon.de/dp/B08JCJ4QP7) | [10 boards, €3.23](https://www.aliexpress.com/item/1005010157178337.html) |
| 1 | **LiPo cell 3.7 V, 1000–1250 mAh, with protection board**, at most 6 × 34 × 50 mm (603450) | The Battery, under the Keys | [EFASO 603450 1250 mAh, JST-PH, €13.55](https://www.amazon.de/dp/B0D51MD3FN) + €4.90 delivery | Buy this one from Amazon: the cheap AliExpress cells have few, poor reviews |
| 1 | **TP4056 USB-C charger board with protection** (DW01) | Charges the Battery from the Pico's USB. **Change its charge current first**, see [Battery](README.md#battery) | [6 boards, €6.29](https://www.amazon.de/dp/B0FQBRN394) | [1 board, pick 1PCS, €0.95](https://www.aliexpress.com/item/1005012104722935.html) |
| 1 | **1N5817 Schottky diode** | Lets the Battery and USB share the Pico's power input | [diode kit, 20 × 1N5817, €8.91](https://www.amazon.de/dp/B0C23Z1R4H) | [100 assorted, pick 1N5817, €1.02](https://www.aliexpress.com/item/1005007807556976.html) |
| 1 | **SS12D00G5 slide switch** (5 mm lever, 0.5 A) | Power Switch in the right wall. The 5 mm lever is needed to reach through the wall | [400 pcs, 5 mm, €9.44](https://www.amazon.de/dp/B0G2XMRF2K) | [50 pcs, pick G5, €0.69](https://www.aliexpress.com/item/1005008848888197.html) |
| 1 | **Micro-USB data cable** (you probably have one) | Power, charging + MIDI | — | — |
| | | **Total** | **€161.27** + shipping | **€86.77** taking the cheaper of each |

### Optional

| Qty | Part | When | amazon.de order |
|---|---|---|---|
| 1 | **PCM5102A I2S DAC module with 3.5 mm jack** | Line Out for headphones or a bigger amplifier. Shares the Amp's three audio pins | [3 pcs, €10.39](https://www.amazon.de/dp/B0F7LL4S8Z) · [AliExpress, 1 pc, €3.99](https://www.aliexpress.com/item/1005010706776515.html) |
| 1 | Velostat sheet + copper tape | Cheaper DIY replacement for the 8 FSRs, less consistent | — |

### Filament

About 430 g in six colours. Skip any spool you already have. Checked on 4 Dec 2026, same delivery terms as above. On AliExpress only the TPU is cheaper: its 1 kg PLA spools cost the same as Amazon or more, and its 8-colour packs cost the same or don't say which colours they contain.

| Need | Spool | For | amazon.de order | AliExpress (cheaper) |
|---|---|---|---|---|
| 320 g | **PLA, light grey, matte** | Top, Base | [GEEETECH Matte PLA Light Grey, 1 kg, €14.70](https://www.amazon.de/dp/B09LM2QQZ2) | Amazon is cheaper |
| 70 g | **PLA, small spools: white, black, sky blue, green, orange** | Key Caps (white keys white, black keys black), Button Caps black, Knob Caps two each of sky blue, neon green, white, orange (one AMS load) | [ELEGOO PLA+ 8 × 250 g, €36.75](https://www.amazon.de/dp/B0DZHR8V9V): black, white, red, dark blue, orange, yellow, sky blue, neon green | Amazon is cheaper |
| 40 g | **TPU 95A, black** | Pad Sheet (+ optional feet). The P1S prints TPU from an external spool, **not through the AMS** | [SUNLU TPU 95A black, 1 kg, €21.00](https://www.amazon.de/dp/B0BXNWK6NS) | [250 g, pick Black, €14.54](https://www.aliexpress.com/item/1005006860861474.html). Hardness isn't listed; the Pad Sheet is tuned for 95A |
| | **Total** | | **€72.45** | **€65.99** taking the cheaper of each |

**Everything together:** €233.72 from amazon.de only, or **€152.76** taking the cheaper of each (€86.77 parts + €65.99 filament), before shipping.

### Tools you need
Soldering iron + solder, wire stripper, flush cutters, multimeter, small screwdriver.

## Print

Every STL is in `cad/out/` (rebuild with `cad/build.sh`). Bambu Studio, 0.4 mm nozzle, 0.2 mm layers unless noted.

| Qty | Part | File | Material | Orientation / notes |
|---|---|---|---|---|
| 1 | **Fit Test** (print first) | `fit-test.stl` | same as Top | Flat. Check one Switch clips in firmly and a Pot fits. Adjust `mx_hole` / `knob_hole` in SolidCraft if not |
| 1 | **Top** | `top.stl` | PLA/PETG | **Upside down** (top surface on the bed, textured PEI looks great). No supports. 3 walls, 15 % infill. ~250 × 124 mm, uses nearly the whole bed width |
| 1 | **Base** | `base.stl` | PLA/PETG | Flat, posts up. No supports |
| 1 | **Pad Sheet** | `pad-sheet.stl` | TPU 95A | Web on the bed, pads up. Slow (~3 mm³/s) |
| 15 | **Key Cap White** | `key-cap-white.stl` | white | **Flip so the top face is on the bed**, stem up. 0.12 mm layers make the cross socket fit better |
| 10 | **Key Cap Black** | `key-cap-black.stl` | black | Same as white |
| 4 | **Button Cap** | `button-cap.stl` | black | Same as Key Caps |
| 8 | **Knob Cap** | `knob-cap.stl` | 2 each sky blue, green, white, orange | Flip so the top (with pointer groove) is on the bed |
