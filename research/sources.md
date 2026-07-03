# Research sources

Links gathered during design. Grouped by topic.

## Actuators & the LRA/ERM distinction
- Vybronics VG2230001H (high-G LRA, DualSense-class) — https://www.vybronics.com/coin-vibration-motors/lra/v-g2230001h
- Vybronics VG1030001XH (10 mm coin LRA fallback) — https://www.vybronics.com/coin-vibration-motors/lra/v-g1030001xh
- PS5 DualSense teardown (LRAs by Foster, voice-coil, AC drive) — https://www.microcontrollertips.com/tear-down-playstation-5-dualsense-controller-faq/
- ERM vs LRA explainer (rise/fall times, AC requirement) — https://www.ineedmotors.com/news/what-s-the-difference-between-erm-coin-vibrati-48827428.html
- Precision Microdrives LRA overview — https://www.precisionmicrodrives.com/lra-linear-resonant-actuator-vibration-motors

## Haptic drivers
- TI DRV2605L datasheet (RTP mode, auto-resonance, single fixed address) — https://www.ti.com/lit/ds/symlink/drv2605l.pdf
- Adafruit DRV2605L guide — https://learn.adafruit.com/adafruit-drv2605-haptic-controller-breakout/overview
- SparkFun DA7280 Qwiic haptic driver (LRA, selectable interfaces) — https://www.amazon.com/SparkFun-Qwiic-Haptic-Driver-Built/dp/B096YHK485
- TI E2E — RTP wrong-frequency / cancellation without proper LRA calibration (Q3 evidence) — https://e2e.ti.com/support/motor-drivers-group/motor-drivers/f/motor-drivers-forum/1074814/drv2605-realtime-playback-rtp-mode-not-working-as-expected-with-lras

## Stock 360 rumble signal
- XINPUT_VIBRATION (two amplitude values; left=low-freq, right=high-freq motor) — https://learn.microsoft.com/en-us/windows/win32/api/xinput/ns-xinput-xinput_vibration
- iFixit 360 vibration motor replacement (heavy vs light counterweight) — https://www.ifixit.com/Guide/Xbox+360+Wireless+Controller+Vibration+Motors+Replacement/3292
- Precision Microdrives AB-021 (back-EMF spikes on PWM'd brushed motors; Q1 evidence) — https://www.precisionmicrodrives.com/ab-021

## Firmware technique
- Atmel AVR135 — timer capture to measure PWM duty cycle — http://ww1.microchip.com/downloads/en/AppNotes/Atmel-8014-Using-Timer-Capture-to-Measure-PWM-Duty-Cycle_ApplicationNote_AVR135.pdf
- ATtiny85 hardware PWM/timer notes — https://leap.tardate.com/playground/avrhardwarepwm/attiny/

## Prior art for the parallel (non-haptic) mods
- Clicky button/D-pad tactile-switch swap (deskthority) — https://deskthority.net/viewtopic.php?t=2393
- Single-button D-pad replacement (Thingiverse) — https://www.thingiverse.com/thing:3905354
- RB/LB bumpers are jellybean 6×6 mm tact switches (iFixit) — https://www.ifixit.com/Answers/View/28571/How+to+fix+the+left+bumper
- Hall-effect stick interference caveat (iFixit) — https://www.ifixit.com/Answers/View/867374/hall+effect+analogs+issue!

## Note on novelty
General DRV2605L/LRA project docs are plentiful, but no prior example of an LRA haptic retrofit *inside an Xbox 360 controller* was found during research. If completed, worth publishing.
