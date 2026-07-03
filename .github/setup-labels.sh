#!/usr/bin/env bash
#
# Creates all labels used by this repo's issue templates.
# Requires the GitHub CLI (`gh`) to be installed and authenticated:
#   https://cli.github.com/
#
# Usage (run from inside the repo folder, after it's pushed to GitHub):
#   ./.github/setup-labels.sh
#
# Safe to re-run: existing labels are updated, not duplicated.

set -euo pipefail

# label name | color (hex, no #) | description
create() {
  local name="$1" color="$2" desc="$3"
  if gh label create "$name" --color "$color" --description "$desc" 2>/dev/null; then
    echo "created: $name"
  else
    gh label edit "$name" --color "$color" --description "$desc" >/dev/null
    echo "updated: $name"
  fi
}

echo "Creating labels..."

# Category
create "open-question" "d73a4a" "A risk that must be closed before the build is final"
create "measurement"   "0e8a16" "Needs a bench measurement to resolve"
create "calibration"   "1d76db" "Driver/LRA calibration work"
create "hardware"      "5319e7" "Hardware / wiring"
create "power"         "fbca04" "Power and current-budget"
create "mechanical"    "c5def5" "Physical fit / mounting"
create "firmware"      "d4c5f9" "ATtiny85 translation firmware"

# Holes (the two big design gotchas)
create "hole-1" "b60205" "Non-ground-referenced stock rumble signal"
create "hole-2" "b60205" "DRV2605L single-fixed-I2C-address limitation"

# Phases (mirror docs/02-build-plan.md)
create "phase-0" "bfdadc" "Measure & decide"
create "phase-1" "bfdadc" "Bench prototype"
create "phase-2" "bfdadc" "Signal interface prototype"
create "phase-3" "bfdadc" "Integrate into controller"

# General
create "build-log"  "0052cc" "Full or partial build attempt / results"
create "correction" "e99695" "A technical claim is wrong or something doesn't work as written"
create "bom"        "fef2c0" "Bill-of-materials / parts"

echo "Done."
