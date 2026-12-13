#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
dir=$(cat build/current)
scripts/build.sh build/score
build/score > build/score.f32
ffmpeg -nostdin -y -loglevel error -i "$dir/picture.mp4" -f f32le -ar 48000 -ac 2 -i build/score.f32 -map 0:v:0 -map 1:a:0 -c:v copy -bsf:v hevc_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1:sample_aspect_ratio=1/1 -tag:v hvc1 -c:a aac -b:a 256k -movflags +faststart -metadata title='SUDIRMAN — Jakarta, 18:07' -metadata comment='Original Metal short film' output/Sudirman-4K.mp4
ffmpeg -nostdin -y -loglevel error -i output/Sudirman-4K.mp4 -map 0:v -map 0:a -vf 'scale=1920:1080:flags=lanczos,format=yuv420p' -c:v h264_videotoolbox -b:v 19M -allow_sw 0 -prio_speed 0 -g 60 -profile:v high -colorspace bt709 -color_trc bt709 -color_primaries bt709 -bsf:v h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1:sample_aspect_ratio=1/1 -c:a copy -movflags +faststart output/Sudirman-1080p.mp4
scripts/validate_output.sh
