#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build.sh build/sudirman
build/sudirman 1536 1536 35 9 8 3 0 99 | ffmpeg -loglevel error -y -f rawvideo -pixel_format rgba -video_size 1536x864 -i - build/test%02d.png
