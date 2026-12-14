#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p reports
python3 scripts/validate.py "$@" | tee reports/validation.txt
if [[ "${1:-}" == "--review" ]]; then
 ffmpeg -v error -nostdin -y -i output/Jakarta-review-1080p.mp4 -vf "select='eq(mod(n,30),15)',scale=320:180,tile=6x10" -frames:v 1 -q:v 2 reports/review.jpg
 exit 0
fi
for v in day rain snow; do
 source scripts/variant.sh "$v"
 mkdir -p "reports/$v"
 ffmpeg -hide_banner -nostdin -i "output/$stem.mp4" -vn -af ebur128=peak=true -f null - 2>&1 | tail -n 16 > "reports/$v/audio.txt"
 ffmpeg -v error -nostdin -y -i "output/$stem.mp4" -vf "select='eq(mod(n,30),15)',scale=320:180,tile=6x10" -frames:v 1 -q:v 2 "reports/$v/frames.jpg"
done
ffmpeg -loglevel error -nostdin -y -i output/Jakarta-1080p.mp4 -i output/Jakarta-Rain-1080p.mp4 -i output/Jakarta-Christmas-1080p.mp4 -filter_complex "[0:v]select='eq(mod(n,210),14)',scale=480:270,tile=1x9[a];[1:v]select='eq(mod(n,210),14)',scale=480:270,tile=1x9[b];[2:v]select='eq(mod(n,210),14)',scale=480:270,tile=1x9[c];[a][b][c]hstack=inputs=3" -frames:v 1 -q:v 2 reports/frames.jpg
shasum -a 256 -c reports/SHA256SUMS > reports/integrity.txt
