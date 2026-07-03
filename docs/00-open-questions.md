# Open questions — close these BEFORE buying parts or cutting anything

These are the unresolved risks. Each one can invalidate part of the plan. Do not treat the build plan as final until these are answered with a meter/scope on **your** controller, since board revisions differ.

---

## Q1 — What does the stock rumble signal actually look like at the tap point? (Hole #1)

**Why it matters:** The whole translation plan assumes the ATtiny85 can read a clean, ground-referenced PWM. Motor drivers frequently switch the motor **high-side or low-side relative to the battery rail**, not as logic. If so, the motor pad:

- may sit near the +3V rail and be chopped on the *other* leg,
- may float during the off phase,
- will show **back-EMF spikes** when the drive transistor opens (well-documented for PWM'd brushed motors).

Wiring that straight to a GPIO can read backwards, over-range the pin, or damage it.

**How to close it:**
- Scope both terminals of each stock motor while running a rumble test (e.g. gamepad-tester.com or a game with strong rumble) with the controller ground as scope ground.
- Record: idle voltage of each terminal, which leg is switched, PWM carrier frequency, duty range, and spike amplitude at switch-off.
- Decide the level-shift/protect topology from what you see (transistor re-reference, opto-isolator, or if it turns out to already be a low-side ground-referenced PWM, a simple divider + clamp).

**Until answered:** the level-shift stage in the BOM is a *placeholder*; exact parts depend on the measurement.

---

## Q2 — Can two haptic drivers share the ATtiny85's one I2C bus? (Hole #2)

**Why it matters:** The popular DRV2605L has a **single fixed I2C address (0x5A)** with no address pins. Two on one bus collide. We need independent control of two LRAs to keep the low-freq/high-freq motor distinction.

**Options, in order of preference:**
1. Use a driver with selectable addresses (verify the DA7280/DA728x variant and its address options against the datasheet).
2. Use two DRV2605Ls behind a **TCA9548A I2C multiplexer**.
3. Use one driver and accept a single combined channel (loses the low/high distinction — not preferred).

**How to close it:** confirm the exact driver breakout's addressing from its datasheet before ordering two.

---

## Q3 — Will RTP amplitude writes actually drive the LRA at the right frequency?

**Why it matters:** A TI E2E report shows RTP mode on an LRA producing the *wrong* frequency (470 Hz instead of 235 Hz) and the two outputs cancelling at low amplitudes — because the driver wasn't correctly configured/calibrated for that specific actuator. RTP sends *amplitude*; the driver must already know the actuator's rated voltage and resonant frequency.

**How to close it:**
- Run the driver's **auto-calibration** routine with the actual LRA attached, or load the manufacturer's config (Vybronics publishes a DA728x config file for the VG2230001H).
- Verify on a scope that a mid RTP value produces a clean sine near the LRA's rated resonant frequency before trusting the mapping.

---

## Q4 — Can the controller's 3V rail source the LRA + driver + MCU current?

**Why it matters:** The high-G LRA draws up to ~100 mA rated; two of them plus two drivers plus the MCU is a meaningful load added to a battery-powered device. The stock motors also drew current, so there's headroom, but this is unverified.

**How to close it:**
- Sum worst-case currents (2× LRA rated + 2× driver quiescent + MCU active).
- Compare against the stock dual-ERM stall/run current the rail already tolerated.
- If marginal, consider driving only one LRA at full tilt at a time, or a small local reservoir capacitor.

---

## Q5 — Physical fit

**Why it matters:** The recommended high-G LRA (VG2230001H) is 22 mm × 30 mm — bigger than a stock coin ERM. It may not drop into the stock motor cavity.

**How to close it:** measure the stock motor pockets and the free volume in each grip before ordering. Fallback is a 10 mm coin LRA (less punch).

---

## Q6 — Latency

**Why it matters:** measure-duty-cycle → compute → I2C-write adds delay vs. a game's intended feedback timing. Probably imperceptible, but unverified. LRAs are *faster* to respond than ERMs, which helps.

**How to close it:** once built, A/B a sharp in-game event (single gunshot) against a reference and judge felt latency.
