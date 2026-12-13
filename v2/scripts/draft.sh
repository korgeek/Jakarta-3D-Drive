#!/bin/bash
set -eo pipefail
cd "$(dirname "$0")/.."
name=${1:-rough}
w=${2:-960}
spp=${3:-2}
caffeinate -i build/sudirman "$w" "$w" 0 1710 "$spp" 2 0 2>"reports/$name.log" | ffmpeg -v error -y -f rawvideo -pixel_format rgba -video_size "${w}x$((w*9/16))" -framerate 30 -i - -c:v h264_videotoolbox -allow_sw 0 -b:v 12M -pix_fmt yuv420p -movflags +faststart "build/$name.mp4"
ffprobe -v error -select_streams v -show_entries stream=nb_frames,duration,width,height "build/$name.mp4"
