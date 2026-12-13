#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p output/fleet build/fleet
make -s "${ENGINE:-build/sudirman}" build/specs
build/specs >data/specs.csv
for id in 0 1 2 3 4 5 6 7 8 9; do
  work="build/fleet/$id"
  mkdir -p "$work"
  export STUDIO="$id"
  "${ENGINE:-build/sudirman}" 1280 1280 0 180 32 4 0 2>"$work/turn.log" | ffmpeg -nostdin -v error -y -f rawvideo -pixel_format rgba -video_size 1280x720 -framerate 30 -i - -c:v h264_videotoolbox -allow_sw 0 -g 60 -b:v 10M -pix_fmt yuv420p -movflags +faststart "output/fleet/$id.mp4"
  ffprobe -v error -show_entries stream=nb_frames,duration -of csv=p=0 "output/fleet/$id.mp4"
  ffmpeg -v error -i "output/fleet/$id.mp4" -vf "select='eq(n,0)+eq(n,45)+eq(n,90)+eq(n,112)+eq(n,158)'" -fps_mode passthrough -start_number 0 -y "$work/%d.png"
done
