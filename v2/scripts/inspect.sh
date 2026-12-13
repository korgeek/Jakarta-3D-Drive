#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
w=${1:-960}
n=${2:-10}
first=${3:-0}
step=${4:-165}
samples=${5:-2}
dest=${6:-build/test}
mkdir -p "$dest"
"${ENGINE:-build/sudirman}" "$w" "$w" "$first" "$n" "$samples" "${QUALITY:-2}" 0 "$step" | ffmpeg -loglevel error -y -f rawvideo -pixel_format rgba -video_size "${w}x$((w*9/16))" -i - -start_number 0 -q:v 2 "$dest/%03d.jpg"
