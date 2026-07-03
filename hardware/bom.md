# Bill of materials

> Quantities assume the full two-channel build. Everything marked **TBD** is gated on a Phase 0 measurement — don't order it until Q1/Q2 are closed.

## Core

| Item | Qty | Notes | Source |
|------|-----|-------|--------|
| High-G LRA — Vybronics VG2230001H | 2 | 22×30 mm, 70 Hz, >3.5 Grms, ~2 Vrms, ~100 mA. The DualSense-class "kick" part. **Confirm fit (Q5).** | DigiKey (industrial part, not Amazon) |
| — *fallback* Vybronics VG1030001XH | (2) | 10 mm coin LRA if the big one won't fit. Less punch. | Vybronics / DigiKey |
| Haptic driver breakout (DA7280 family) | 2 | Chosen over DRV2605L because of the I2C-address problem. Vybronics publishes a DA728x config for the VG2230001H. **Confirm two addresses or add a mux (Q2).** | SparkFun Qwiic Haptic Driver (DA7280) / Renesas |
| — *if using DRV2605L instead* TCA9548A I2C mux | (1) | Only needed to run two fixed-address DRV2605Ls on one bus. | Adafruit / generic |
| ATtiny85 (e.g. Adafruit Trinket 5V, or bare + programmer) | 1 | The translation MCU. Two timers; input-capture capable. | Adafruit / Amazon |

## Signal interface (Hole #1) — **TBD until Q1 measured**

| Item | Qty | Notes |
|------|-----|-------|
| Small-signal NPN/N-FET or opto-isolator | 2 | To re-reference the (likely high-side-switched) motor signal to MCU ground. Exact part depends on measured levels. |
| Clamp/flyback diode (e.g. 1N4148 / BAT85 Schottky) | 2–4 | Catch back-EMF spikes at the tap. |
| Resistors (bias/divider) | assorted | Values set after measurement. |

## Power / passives

| Item | Qty | Notes |
|------|-----|-------|
| 0.1 µF ceramic (driver VDD decoupling) | 2+ | Per driver datasheet. |
| Reservoir cap (10–100 µF) | 1 | Optional, if current budget (Q4) is marginal. |
| Hookup wire, 28–30 AWG silicone | — | Flexible for tight routing. |
| Perfboard / small custom PCB | 1 | Mount driver(s) + MCU + interface. |

## Tools

| Item | Notes |
|------|-------|
| T8 security Torx | Open the 360 controller. |
| Oscilloscope | **Non-negotiable** for Phase 0 (Q1) and calibration check (Q3). |
| Soldering iron, fine tip | Motor pad + fine-wire work. |
| ATtiny85 programmer | USBasp or an Arduino-as-ISP; or use Trinket's bootloader. |
| Multimeter | Current budget, continuity. |
| Bench PSU (3–3.3 V, current-limited) | Prototype without risking the controller. |
| Sacrificial 360 controller | Do the first build on a throwaway. |

## Deliberately NOT in this build
- DRV2605L as the *primary* driver (address limitation) — kept only as a mux-based alternative.
- Any solenoid — wrong tool for the "brrrt" texture.
- Apple Taptic Engine salvage — no drive electronics included, per-unit factory tuning lives on the phone board.
