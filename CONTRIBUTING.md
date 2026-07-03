# Contributing

Thanks for looking at this. It's a hobbyist hardware-mod project, still in the design/pre-build phase, so "contributing" mostly means **closing open questions with real measurements** rather than writing polished code.

## The single most important rule

**Measure before you assert.** This project deliberately front-loads its unknowns in [`docs/00-open-questions.md`](docs/00-open-questions.md). Board revisions of the Xbox 360 controller differ, so a value someone measured on their controller is a *data point*, not a fact for all controllers. When you contribute a measurement, always say which controller model/revision you used.

## Ways to help (roughly in order of usefulness)

1. **Close an open question (Q1–Q6).** Each has a matching issue template. Grab one, do the measurement or test, and report back with numbers, scope traces, and your hardware revision. This is the critical path — the build can't be finalized until these close.
2. **Prototype a stage.** Breadboard the driver+LRA or the level-shift interface per the build plan and report what worked / what didn't.
3. **Firmware.** Turn the skeleton in `firmware/` into something that actually measures duty cycle and drives the RTP register. See `firmware/README.md` for what's stub vs. real. Don't claim it works until it's been on a scope.
4. **Improve the docs.** Corrections, clearer wiring, better diagrams. If you correct a technical claim, cite a datasheet or your own measurement.
5. **Report a fit / part-availability update.** BOM parts go out of stock; if you find a better LRA or driver, note it.

## Ground rules for hardware claims

- Cite the source (datasheet page, or "measured on my Rev X board").
- Don't remove a safety caveat without evidence it's unnecessary.
- Prefer adding a data point over overwriting someone else's — hardware varies.
- If something bricked a controller, **say so** — negative results are valuable here.

## Workflow

1. Open (or claim) an issue first, so two people don't scope the same thing twice.
2. Fork, branch, do the work.
3. For docs/firmware: open a PR referencing the issue.
4. For pure measurements: you can just comment the data on the issue with photos/traces; a maintainer will fold it into the docs.

## Style

- Docs are plain Markdown, sentence-case headings, no heavy formatting.
- Keep the "what's verified vs. what's assumed" line bright. This project's whole value is being honest about that boundary.
- Firmware: keep stubs clearly labeled `TODO` / `STUB` with a pointer to the open question they depend on.

## Scope

In scope: the LRA haptic mod and the three well-documented parallel mods (clicky buttons/D-pad, clicky bumpers, Hall sticks) noted in the build plan.

Out of scope: reflashing controller firmware, wireless-protocol reverse engineering, anything that isn't about the physical haptic/feel mods.

## Safety

You're working on a battery-powered device with inductive loads and fine soldering. Do your first build on a **sacrificial controller**. Nobody here is responsible for a dead controller, a burnt driver IC, or a soldering-iron burn. See the license.
