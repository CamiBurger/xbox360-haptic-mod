# Signal theory — why this needs a translation layer

## Three actuator types

| | ERM (stock 360) | LRA (this mod) | Solenoid |
|---|---|---|---|
| Mechanism | Spinning offset weight | Magnet on spring, voice-coil driven | Coil yanks a slug to a hard stop |
| Drive signal | DC level / PWM (speed) | AC at resonant frequency (amplitude) | Current pulse |
| Rise / fall | ~120 / ~180 ms (slow) | <60 / ~100 ms (fast) | Very fast on, spring/slow reset |
| Feel | "Ruuumble" — swells, can't stop sharp | "Kick" + can do fast "brrrt" texture | Hard single "clack" |
| Repeatable fast? | No (inertia) | Yes | Poorly |

The 360 shakes because a spinning mass physically can't start/stop quickly. The LRA is chosen precisely because it can.

## What the stock signal actually carries

Xbox rumble = **two amplitude values only**: a low-frequency (big/left) motor level and a high-frequency (small/right) motor level, each 0–65535 in the API. There is **no frequency, waveform, or pitch** in the signal. The "low/high frequency" naming describes the *physical motors'* character (heavy vs. light eccentric weight), not encoded data. At the wire, each motor just gets a duty-cycle-varying drive.

## What the LRA needs

A real AC waveform, ideally a sine at the actuator's resonant frequency (e.g. 70 Hz for the Vybronics VG2230001H). Feed it the flat ERM-style drive and it barely moves. This mismatch is the entire reason a driver IC exists.

## The translation

The haptic driver in RTP (real-time playback) mode treats an incoming 8-bit value purely as **amplitude** and internally synthesizes the correct resonant sine, with auto overdrive/braking for a snappy start/stop. Per TI: RTP "operates exactly like PWM mode except the user enters a register value over I2C rather than a duty cycle through the input pin."

So the ATtiny85's job:

```
incoming PWM duty cycle  ->  [measure]  ->  raw 0..255
raw  ->  [threshold gate]  ->  drop dead-zone commands (LRA won't buzz faintly like ERM)
      ->  [per-channel curve]  ->  heavy/punchy for low-freq ch, light/quick for high-freq ch
      ->  RTP register write over I2C  ->  driver synthesizes resonant waveform  ->  LRA kicks
```

## Consequences for "feel" (set expectations)

- **Intensity** maps well — that's all the source ever encoded.
- **Timing character changes, often for the better.** Games were tuned by ear against slow ERMs; a rapid command burst that an ERM smears into mush will render as distinct pulses on the fast LRA. Closer to what we want, but not identical to the developer's reference — expect per-game gain tweaking.
- **Low/high distinction must be rebuilt deliberately** via the per-channel curves, or it's lost (both channels are just numbers now).
- **Calibration is mandatory** (Q3): an uncalibrated driver can output the wrong frequency or cancel itself at low amplitude.
