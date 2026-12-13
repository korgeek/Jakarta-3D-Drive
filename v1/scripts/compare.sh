#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build.sh build/sudirman
for mode in 1 2 0; do
  w=1920; [[ $mode != 0 ]] || w=3840
  build/sudirman "$w" 3840 215 16 4 2 "$mode" | ffmpeg -v error -y -f rawvideo -pixel_format rgba -video_size 3840x2160 -i - -vf "select=eq(n\,15),crop=1152:504:1580:1220" -frames:v 1 "build/comparison$mode.png"
done
ffmpeg -v error -y -i build/comparison1.png -i build/comparison2.png -i build/comparison0.png -filter_complex "vstack=inputs=3" -frames:v 1 reports/comparison.png
