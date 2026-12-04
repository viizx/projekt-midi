# 2. Keys are printed Caps on MX keyboard switches, without Velocity

Date: 2026-12-04 · Status: accepted

## Context

Keys need a press mechanism. Options considered:

1. **Printed flexure keybed + tactile switches**: the most "printed", but PLA/PETG hinges fatigue, feel is clicky with 0.25 mm travel, and tuning is fiddly.
2. **MX-style mechanical keyboard switches**: ~€0.30 each, 4 mm travel, a proven feel, and the Top clips them in directly (14 mm square holes in a 1.5 mm lip). They only report on/off, so there is **no Key Velocity**.
3. **Velocity-sensing keys** (dual-contact or analog): more parts, more wiring, more firmware.

## Decision

Use MX switches with printed Caps. Keys send a fixed Velocity (`kKeyVelocity` in the firmware). Pads keep real Velocity through FSRs.

## Consequences

- 16 mm key pitch is the minimum (MX housings are 15.6 mm wide), so 25 Keys need a 250 mm Enclosure, which just fits the P1S bed.
- **Upgrade path:** magnetic Hall-effect switches (e.g. Gateron KS-20 magnetic) fit the same 14 mm cutout and Caps. They give an analog reading, so Key Velocity becomes a firmware change plus more mux channels, with no new print.
