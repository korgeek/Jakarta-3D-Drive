#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build.sh build/sudirman
log=reports/benchmark.log
exec > >(tee "$log") 2>&1
date -u
run_sample(){
    local w=$1 out=$2 spp=$3 q=$4 fx=$5 frames=$6
    caffeinate -i build/sudirman "$w" "$out" 216 "$frames" "$spp" "$q" "$fx" 1 discard
}
run_sample 1920 3840 2 2 1 90
run_sample 1920 3840 2 2 2 90
run_sample 1920 1920 1 0 0 45
run_sample 1920 3840 1 1 1 45
run_sample 2560 3840 3 2 2 60
run_sample 3840 3840 2 2 0 90
run_sample 3840 3840 6 2 0 120
run_sample 3840 3840 16 3 0 60
date -u
