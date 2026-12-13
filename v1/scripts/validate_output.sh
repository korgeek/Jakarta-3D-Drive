#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p reports
python3 scripts/validate.py
ffmpeg -hide_banner -nostdin -i output/Sudirman-4K.mp4 -vn -af ebur128=peak=true -f null - 2>&1 | tail -n 16 | tee reports/audio.txt
ffmpeg -loglevel error -nostdin -y -i output/Sudirman-1080p.mp4 -vf "select='eq(mod(n,30),12)',scale=400:225,tile=5x6" -frames:v 1 -q:v 2 reports/frames.jpg
ffmpeg -loglevel error -nostdin -y -ss 7.64 -i output/Sudirman-4K.mp4 -vf scale=1920:1080 -frames:v 1 -q:v 2 output/Sudirman.jpg
shasum -a 256 -c reports/SHA256SUMS
