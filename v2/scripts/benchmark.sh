#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build.sh build/sudirman
unset CHECKS STUDIO
export AFTERNOON=1
exec > >(tee reports/benchmark.log) 2>&1
date -u
for cfg in "1920 1920 2 0" "1920 3840 4 1" "1920 3840 4 2" "3840 3840 4 3" "2560 2560 4 3"; do
 read -r w out q mode <<<"$cfg"
 build/sudirman "$w" "$out" 354 3 12 "$q" "$mode" 472 discard
done
# Sample the entire corridor in one process, using the production bit depth.
caffeinate -i build/sudirman 2560 2560 7 28 80 4 3 63 | scripts/encode.sh build/test10.mp4
ffprobe -v error -show_entries stream=codec_name,pix_fmt,profile,width,height,r_frame_rate,nb_frames -of default=nw=1 build/test10.mp4
ffmpeg -v error -xerror -i build/test10.mp4 -f null -
date -u
