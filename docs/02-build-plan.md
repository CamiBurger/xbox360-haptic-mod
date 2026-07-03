# Build plan

Phased so that each stage de-risks the next. **Do not skip Phase 0** — it closes the holes that can waste money or brick the controller.

## Phase 0 — Measure & decide (no soldering to the controller yet)

- [ ] Open a *spare/sacrificial* 360 controller (T8 security Torx). Do not use your good one first.
- [ ] Scope both terminals of each stock motor under a rumble test. Record idle voltage, switched leg, PWM carrier freq, duty range, back-EMF spike. **(Q1)**
- [ ] From that, decide the level-shift/protect topology and finalize those parts.
- [ ] Confirm chosen haptic driver's I2C addressing — can you get two addresses, or do you need a TCA9548A mux? **(Q2)**
- [ ] Measure stock motor pockets + free grip volume. Confirm the high-G LRA fits, or fall back to the 10 mm coin LRA. **(Q5)**
- [ ] Sum the current budget vs. what the rail already tolerated. **(Q4)**

## Phase 1 — Bench prototype (breadboard, bench PSU, NO controller)

- [ ] Wire ATtiny85 + one haptic driver + one LRA on a breadboard at 3–3.3 V.
- [ ] Run the driver's **auto-calibration** with the LRA attached; confirm on a scope that a mid RTP value gives a clean sine near the LRA's resonant frequency. **(Q3)**
- [ ] Feed the ATtiny85 a *synthetic* PWM (from another MCU or a bench generator) mimicking the measured stock signal. Confirm duty-cycle measurement is accurate.
- [ ] Confirm the full measure → curve → RTP → LRA path produces a felt "kick." Tune the threshold gate and gain by feel.
- [ ] Add the second driver + LRA; confirm both are independently addressable and both kick.

## Phase 2 — Signal interface prototype (still off the controller)

- [ ] Build the level-shift/protect stage on the breadboard.
- [ ] Drive it with a signal source configured to match the measured stock characteristics (including a spike, if you can). Confirm the ATtiny85 reads it cleanly and safely.

## Phase 3 — Integrate into the sacrificial controller

- [ ] Tap the real motor signals through the level-shift stage.
- [ ] Tap 3 V / GND from the rail.
- [ ] Run the whole chain in-shell (boards can hang outside the shell for this test).
- [ ] Validate with real games: single gunshot (kick), racing rumble strips (brrrt), general rumble intensity. Iterate on the tuning curves.

## Phase 4 — Fit & finish

- [ ] Mount LRAs where the stock motors were (adhesive/bracket).
- [ ] Perfboard or small custom PCB for the driver(s) + ATtiny85 + level-shift, sized to tuck into the grip.
- [ ] Reassemble; confirm shell closes; retest.
- [ ] (Optional) migrate to your "good" controller now that the process is proven.

## Phase 5 — Document

- [ ] Photograph each step, capture scope traces, record final register/tuning values.
- [ ] Write up results (and failures) in the repo — this specific build (LRA haptics inside a 360) appears undocumented online, so it's worth publishing.

---

### Parallel optional mods (independent of haptics — well-documented already)
- [ ] Clicky face buttons / D-pad (tactile-switch swap)
- [ ] Clicky RB/LB (jellybean 6×6 mm tact switches)
- [ ] Hall-effect thumbsticks (watch for magnet interference near Hall sticks)

See `research/sources.md` for prior art on these three.
