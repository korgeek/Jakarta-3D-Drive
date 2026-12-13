#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build.sh build/sound build/audit
build/audit 2>reports/audit.log
build/sound > build/mix.f32 2>reports/mix.txt
ffmpeg -v error -nostdin -y -f f32le -ar 48000 -ac 2 -i build/mix.f32 -c:a aac -b:a 256k build/sound.m4a
