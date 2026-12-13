#!/bin/bash
# Native 16-bit/channel SDR readback. Use the fixed-function hardware encoder.
set -euo pipefail
ffmpeg -hide_banner -nostdin -loglevel error -y -f rawvideo -pixel_format rgba64le -video_size 1920x1080 -framerate 30 -i - -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=yuv420p' -c:v h264_videotoolbox -profile:v high -allow_sw 0 -prio_speed 0 -b:v 29M -g 30 -color_range tv -colorspace bt709 -color_primaries bt709 -color_trc bt709 -video_track_timescale 90000 -an "$1"
