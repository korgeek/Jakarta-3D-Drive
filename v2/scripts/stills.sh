#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
unset STUDIO AUDIT CHECKS
export AFTERNOON=1
mkdir -p output/stills
make -s "${ENGINE:-build/sudirman}"
exec > >(tee reports/stills.log) 2>&1
for t in 2 230 545 775 940 1176 1319 1350 1494 1708; do
    name=$(printf 'output/stills/%04d' "$t")
    caffeinate -i "${ENGINE:-build/sudirman}" 3840 3840 "$t" 1 144 4 3 | ffmpeg -nostdin -v error -y -f rawvideo -pixel_format rgba64le -video_size 3840x2160 -i - -frames:v 1 -pix_fmt rgb48be -compression_level 3 "$name.png"
    ffmpeg -nostdin -v error -y -i "$name.png" -vf scale=1600:900 -q:v 2 "$name.jpg"
done
