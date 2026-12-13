#!/bin/bash
set -euo pipefail
ffmpeg -hide_banner -nostdin -loglevel error -y -f rawvideo -pixel_format rgba64le -video_size 2560x1440 -framerate 30 -i - -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,format=p010le' -c:v hevc_videotoolbox -profile:v main10 -allow_sw 0 -prio_speed 0 -spatial_aq 1 -b:v 44M -g 60 -tag:v hvc1 -color_range tv -colorspace bt709 -color_primaries bt709 -color_trc bt709 -video_track_timescale 90000 -an "$1"
