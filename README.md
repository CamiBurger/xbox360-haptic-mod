# Xbox 360 LRA Haptic Mod

Replacing the Xbox 360 controller's stock ERM rumble motors with high-G linear resonant actuators (LRAs) driven by a small microcontroller, to trade the mushy "ruuumble" of spinning-weight motors for the crisp, discrete "kick" and fast "brrrt" texture of a modern DualSense-style haptics setup.

> **Status:** design / pre-build. Nothing here has been physically validated yet. Several steps are explicitly gated on bench measurements of *your specific* controller board revision — see [`docs/00-open-questions.md`](docs/00-open-questions.md) before buying parts.

## Why

The stock 360 uses eccentric rotating mass (ERM) motors. A spinning weight has to physically accelerate and decelerate, so it can't start or stop sharply — every effect swells and fades into a continuous shake. LRAs (a magnet on a spring driven by a voice coil, like a tiny speaker) start and stop in well under 60 ms, so they can render a single sharp hit *or* a rapid train of hits that reads as texture. That's the whole point of this mod.

## What makes this non-trivial

The 360's rumble command carries **no frequency information** — it's just two amplitude numbers (low-freq motor, high-freq motor). An LRA needs a real AC waveform at its resonant frequency. So this is not a wire swap: a haptic driver IC *synthesizes* the correct waveform, and a microcontroller *translates* the stock amplitude signal into commands for that driver. That translation layer is where all the interesting work — and all the risk — lives.

## Repo layout

| Path | Contents |
|------|----------|
| [`docs/00-open-questions.md`](docs/00-open-questions.md) | Unresolved risks that must be closed by measurement before committing to the build |
| [`docs/01-architecture.md`](docs/01-architecture.md) | Full signal-chain design and rationale |
| [`docs/02-build-plan.md`](docs/02-build-plan.md) | Phased build plan with a checklist |
| [`docs/03-signal-theory.md`](docs/03-signal-theory.md) | Why ERM ≠ LRA, what the stock signal actually is, how the translation works |
| [`hardware/bom.md`](hardware/bom.md) | Bill of materials with sources |
| [`hardware/wiring.md`](hardware/wiring.md) | Wiring detail, including the two gotchas |
| [`firmware/`](firmware/) | ATtiny85 translation firmware (skeleton) |
| [`research/sources.md`](research/sources.md) | Reference links gathered during design |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | How to help — mostly by closing open questions with measurements |
| [`.github/ISSUE_TEMPLATE/`](.github/ISSUE_TEMPLATE/) | Issue templates, incl. one per open question (Q1–Q6) |

## The short version of the plan

1. Tap the two stock rumble motor signals.
2. **Level-shift / protect** them into a microcontroller-safe form (they are *not* ground-referenced logic — Hole #1).
3. ATtiny85 measures each channel's PWM duty cycle via timer input capture.
4. It applies a per-channel tuning curve (threshold gate + gain, preserving the low/high-motor distinction).
5. It writes amplitude values over I2C to **two** haptic drivers (one per LRA — the common DRV2605L can't be doubled on one bus, Hole #2).
6. Each driver — **auto-calibrated to its specific LRA first** — synthesizes the resonant waveform and drives a high-G LRA.

## License

MIT (see `LICENSE`). This is a hobbyist reference; validate everything against your own hardware.

## Getting this online (first-time setup)

After creating an empty repo on GitHub named `xbox360-haptic-mod`:

```bash
# from inside this folder
git remote add origin https://github.com/your-actual-username/xbox360-haptic-mod.git
git branch -M main
git push -u origin main

# then create the issue labels (needs the gh CLI, authenticated)
./.github/setup-labels.sh
```

Then do a find-and-replace of `your-actual-username` across the repo (it appears in `.github/ISSUE_TEMPLATE/config.yml`) so the links resolve.

