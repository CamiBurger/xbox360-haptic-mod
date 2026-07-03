# Architecture

## Signal chain (corrected)

```
Stock rumble       Level-shift      ATtiny85                2x haptic         2x high-G
motor pads    -->  + protect   -->  - measure duty     -->  driver IC    -->  LRA
(2 channels,       (Hole #1 fix)    - per-ch curve          (calibrated       (kick + brrrt)
 PWM, NOT                           - I2C RTP writes         to the LRA)
 ground-ref)                        (Hole #2: 2 drivers,
                                     2 addresses or mux)

           Shared 3V rail powers every stage (Q4: verify current budget)
```

## Stage-by-stage rationale

### 1. Tap point
Two stock motor signals carry everything the game sent: an amplitude for the low-frequency (big) motor and one for the high-frequency (small) motor. No waveform, no pitch — just "how hard." We keep them as two separate channels so we can preserve the distinct feel of each.

### 2. Level-shift / protect (Hole #1)
Re-references the motor-pad signal to the MCU's ground and clamps back-EMF spikes, producing a clean logic-level PWM the ATtiny85 can safely input-capture. **Exact topology TBD by measurement (Q1).**

### 3. ATtiny85 — the translation layer
This is the heart of the mod and why it's better than the naive analog-RC approach.

- **Measure:** Timer input capture on a GPIO reads the incoming PWM duty cycle digitally (Atmel AVR135 technique). Two channels — either two capture-capable pins, or one pin time-sliced, or careful pin-change timing.
- **Translate:** Map duty cycle → an 8-bit amplitude value. This is where tuning lives:
  - **Threshold gate:** an LRA gives no useful output below some drive level, and unlike an ERM it won't "faintly buzz" — so gate out very low commands to avoid dead twitching.
  - **Per-channel gain/curve:** apply a heavier, punchier curve to the low-freq channel and a lighter, quicker one to the high-freq channel, re-creating the big/small motor distinction that would otherwise be lost.
  - **Optional re-trigger shaping:** for rapid command streams (rumble strips), let each pulse render discretely instead of smearing.
- **Command:** Write the amplitude to each driver's real-time-playback (RTP) register over I2C. RTP "operates exactly like PWM mode except the value comes over I2C" — so we get precise digital control with no analog filter lag.

### 4. Haptic drivers (Hole #2 + Q3)
One per LRA. Each must be **auto-calibrated to its specific actuator** (rated voltage + resonant frequency) so RTP amplitude writes produce a clean resonant sine, not the wrong-frequency/cancelling output seen when uncalibrated. Two drivers need two I2C addresses or a mux.

### 5. LRAs
High-G linear resonant actuators. The driver synthesizes the AC waveform; the LRA turns it into a sharp mechanical kick. Two of them, mounted where the stock motors were (fit permitting — Q5).

## Why not the simpler paths?

- **Straight motor swap:** LRAs can't run on the ERM drive signal at all (no resonant AC).
- **Analog RC filter into driver PWM pin:** works, but the filter adds lag/ripple and gives you no place to apply per-channel tuning or threshold gating. The digital measure→RTP path is barely more code and far more controllable.
- **Single driver / single channel:** loses the low/high motor distinction.
- **Solenoids:** great single "clack," but too bulky, audibly noisy, and too slow to reset for the "brrrt" texture.
