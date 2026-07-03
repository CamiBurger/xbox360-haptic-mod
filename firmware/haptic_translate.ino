/*
 * Xbox 360 LRA Haptic Mod — ATtiny85 translation firmware (SKELETON)
 *
 * NOT VALIDATED. This is a design skeleton to make the control flow concrete.
 * It will not run correctly as-is: register maps, I2C addresses, calibration
 * values, and the capture method all depend on Phase 0/1 measurements.
 *
 * Flow:
 *   stock PWM in -> measure duty cycle -> per-channel tuning curve ->
 *   write amplitude to each haptic driver's RTP register over I2C
 *
 * Depends on:
 *   - TinyWireM (I2C master on ATtiny85), or bit-banged I2C
 *   - A duty-cycle measurement method (timer input capture / pin-change timing)
 *
 * See docs/00-open-questions.md — especially Q2 (addresses) and Q3 (calibration).
 */

#include <TinyWireM.h>

// ---- CONFIG (all placeholders — set from datasheet + calibration) ----
static const uint8_t DRV_ADDR_LOW  = 0x5A;   // low-freq-channel driver  (TBD / mux)
static const uint8_t DRV_ADDR_HIGH = 0x5B;   // high-freq-channel driver (TBD / mux)

static const uint8_t REG_MODE = 0x01;        // example; use real driver map
static const uint8_t REG_RTP  = 0x02;        // real-time playback amplitude
static const uint8_t MODE_RTP = 0x05;        // RTP mode select value

// Threshold below which we send nothing (LRA dead-zone gate).
static const uint8_t GATE = 12;

// ---- I2C helpers ----
void drvWrite(uint8_t addr, uint8_t reg, uint8_t val) {
  TinyWireM.beginTransmission(addr);
  TinyWireM.send(reg);
  TinyWireM.send(val);
  TinyWireM.endTransmission();
}

// ---- Per-channel tuning curves ----
// Low-freq (big motor): heavier, punchier — bias toward strong hits.
uint8_t curveLow(uint8_t raw) {
  if (raw < GATE) return 0;
  uint16_t v = (uint16_t)raw * raw / 255;   // gamma-ish emphasis on strong end
  if (v > 255) v = 255;
  return (uint8_t)v;
}

// High-freq (small motor): lighter, quicker — let fast bursts read as texture.
uint8_t curveHigh(uint8_t raw) {
  if (raw < GATE) return 0;
  uint16_t v = (uint16_t)raw * 200 / 255 + 20; // gentler, slightly compressed
  if (v > 255) v = 255;
  return (uint8_t)v;
}

// ---- Duty-cycle measurement (STUB) ----
// Replace with real timer input-capture (Atmel AVR135) or pin-change timing.
// Returns 0..255 for each channel. See hardware/wiring.md re: pin squeeze.
uint8_t measureDutyLow()  { /* TODO */ return 0; }
uint8_t measureDutyHigh() { /* TODO */ return 0; }

void driverInit(uint8_t addr) {
  // TODO (Q3): run/apply auto-calibration for the specific LRA BEFORE this,
  // or load the manufacturer config (e.g. Vybronics DA728x config for VG2230001H).
  drvWrite(addr, REG_MODE, MODE_RTP);   // enter real-time playback
}

void setup() {
  TinyWireM.begin();
  driverInit(DRV_ADDR_LOW);
  driverInit(DRV_ADDR_HIGH);
}

void loop() {
  uint8_t lo = curveLow(measureDutyLow());
  uint8_t hi = curveHigh(measureDutyHigh());

  drvWrite(DRV_ADDR_LOW,  REG_RTP, lo);
  drvWrite(DRV_ADDR_HIGH, REG_RTP, hi);

  // Loop cadence must beat the rumble update rate but not saturate the I2C bus.
  // Tune in Phase 1/3.
}
