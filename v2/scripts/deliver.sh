#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
source scripts/variant.sh "${1:-day}"
source scripts/metadata.sh
dir=$(cat "build/current-$VARIANT")
r="reports/$VARIANT"
scripts/mix.sh
cp reports/mix.txt "$r/mix.txt"
ffmpeg -nostdin -y -loglevel error -i "$dir/picture.mp4" -i build/sound.m4a -map 0:v:0 -map 1:a:0 -c copy -bsf:v h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1:sample_aspect_ratio=1/1 "${tags[@]}" -metadata title="$caption" "build/$stem.mp4"
python3 scripts/validate.py --single "build/$stem.mp4" "$r/validation.json" "output/$stem.mp4"
ffmpeg -hide_banner -nostdin -i "build/$stem.mp4" -vn -af ebur128=peak=true -f null - 2>&1 | tail -n 16 > "$r/audio.txt"
ffmpeg -loglevel error -nostdin -y -i "build/$stem.mp4" -vf "select='eq(mod(n,30),15)',scale=320:180,tile=6x10" -frames:v 1 -q:v 2 "$r/frames.jpg"
mv -f "build/$stem.mp4" "output/$stem.mp4"
shasum -a 256 "output/$stem.mp4" > "$r/SHA256SUMS"
shasum -a 256 -c "$r/SHA256SUMS"
if [[ "$VARIANT" == day ]]; then
  cp "output/$stem.mp4" output/Jakarta-review-1080p.mp4
  cp "output/$stem.mp4" build/traffic.mp4
fi
