#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build.sh build/sudirman
caffeinate -i build/sudirman 1280 1280 0 900 "${PREVIEW_SPP:-2}" 2 0 2> >(tee reports/preview.log >&2) |
ffmpeg -nostdin -y -hide_banner -loglevel warning -f rawvideo -pixel_format rgba -video_size 1280x720 -framerate 30 -i - -vf 'scale=out_color_matrix=bt709:out_range=tv,format=yuv420p' -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v h264_videotoolbox -allow_sw 0 -b:v 12M -movflags +faststart build/preview.mp4
mv build/preview.mp4 output/preview.mp4
