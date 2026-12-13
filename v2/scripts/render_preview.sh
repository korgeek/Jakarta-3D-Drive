#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
source scripts/metadata.sh
unset STUDIO CHECKS
if [[ "${1:-}" != '--mux-only' ]]; then
 scripts/build.sh build/sudirman
 AFTERNOON=1 scripts/draft.sh cut57 1920 6
fi
scripts/mix.sh
ffmpeg -v error -nostdin -y -i build/cut57.mp4 -i build/sound.m4a -map 0:v:0 -map 1:a:0 -c copy "${tags[@]}" build/review.mp4
ffmpeg -v error -xerror -i build/review.mp4 -f null -
ffprobe -v error -show_entries stream=codec_name,width,height,r_frame_rate,duration,nb_frames -of csv build/review.mp4
cp build/review.mp4 output/Jakarta-review-1080p.mp4
cp build/review.mp4 build/traffic.mp4
