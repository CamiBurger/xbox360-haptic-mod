# Firmware

`haptic_translate.ino` — ATtiny85 skeleton for the translation layer. **Not runnable as-is.**

## What's real vs. stub
- **Real (conceptually):** control flow — measure duty → curve → RTP write; two independent channels with different curves; dead-zone gate.
- **Stub / TBD:**
  - `measureDutyLow/High()` — needs a real duty-cycle measurement (timer input capture per Atmel AVR135, or pin-change timing). Pin budget is tight (see `../hardware/wiring.md`).
  - Register addresses / mode values — placeholders; use the actual driver's datasheet map.
  - I2C addresses — depend on Q2 (two addresses vs. mux).
  - **Driver calibration** — the single most important missing piece (Q3). Without calibrating each driver to its LRA, RTP amplitude writes can produce the wrong frequency or self-cancel.

## Toolchain
- Arduino IDE with ATtiny85 core (e.g. ATTinyCore or Adafruit's for Trinket).
- `TinyWireM` for I2C master, or a bit-banged I2C if pins/timers conflict.
- Program via USBasp / Arduino-as-ISP, or Trinket bootloader.

## Order of bring-up
1. Get one driver + LRA kicking from hardcoded RTP values (proves calibration).
2. Add duty-cycle measurement from a synthetic PWM source.
3. Add the second channel.
4. Only then wire to the real controller signal (through the level-shift stage).
