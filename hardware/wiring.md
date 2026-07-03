# Wiring

> All pin choices are provisional until Phase 0. This documents intent, not a validated schematic.

## Nets

- **VDD (3–3.3 V):** tapped from the controller battery rail → ATtiny85 VCC, both driver VDD (each with 0.1 µF decoupling), interface stage.
- **GND:** common controller ground → everything. Critical that the level-shift stage re-references the motor signal to *this* ground.
- **I2C:** ATtiny85 SDA/SCL → both drivers (or → TCA9548A mux → both drivers). Pull-ups (typically 4.7 kΩ) on SDA/SCL — check whether the breakouts already include them (many do).
- **LRA out:** each driver OUT± → its LRA (LRAs are AC / non-polarized).

## The two gotchas, wired

### Hole #1 — level-shift / protect (per channel)
```
Stock motor pad ──[series R]──┬──[clamp diode to VDD]
                              ├──[clamp diode to GND]
                              └──> transistor/opto ──> ATtiny85 capture pin
```
Purpose: keep the ATtiny85 pin inside 0–VDD, re-reference to MCU ground, and absorb switch-off spikes. **Exact topology finalized after scoping the pad (Q1).** If Q1 reveals the pad is already a clean low-side ground-referenced PWM, this collapses to just a divider + clamp.

### Hole #2 — two drivers on one bus
Option A (preferred): two DA7280-family drivers at two different I2C addresses, both on the ATtiny85 bus.
Option B: two DRV2605Ls (each 0x5A) each on a downstream channel of a TCA9548A mux; ATtiny85 talks to the mux.

## ATtiny85 pin budget (8 pins total)
- VCC, GND — power (2)
- SDA, SCL — I2C to driver(s) (2, these are PB0/PB2 on ATtiny85)
- Capture input(s) — the measured PWM (1–2)

That's tight (6–7 of 8 used, and I2C shares pins with some timer functions). If two independent hardware captures + I2C won't fit, options:
- time-slice one capture pin between the two channels,
- or step up to an ATtiny with more pins / an ATmega328 if space allows.

**This pin-count squeeze is a real constraint — evaluate in Phase 1.**

## Grounding note
Because the motor drive is switched and inductive, star-ground the interface stage back to the controller ground near the battery terminals, not through a long shared trace, to keep spike noise out of the ATtiny85's reference.
