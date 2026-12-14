#!/bin/bash
# Run from this build of V2. Compare serialized transforms at each frame midpoint.
set -euo pipefail
cd "$(dirname "$0")/.."
unset CHECKS STUDIO
scripts/build.sh build/audit
mkdir -p reports/snow
for mode in day rain snow; do
  VARIANT="$mode" AFTERNOON=1 build/audit 2>"build/$mode-traffic.log"
  cp build/vehicles.csv "build/$mode-traffic.csv"
done
cmp build/day-traffic.csv build/rain-traffic.csv
cmp build/day-traffic.csv build/snow-traffic.csv
{
  shasum -a 256 build/{day,rain,snow}-traffic.csv
  awk -F, '{seen[$1]=1; model[$4]=1}
    END {print NR, "records covering", length(seen),"times and",length(model),"models"
         if(length(seen)!=1710 || length(model)!=10) exit 1}' build/day-traffic.csv
  shasum -a 256 src/{path.hpp,traffic.hpp,atlas.hpp} data/{road0.txt,road1.txt,road2.txt,road3.txt,footprints.txt,timing.txt,track.csv}
} | tee reports/snow/continuity.txt
