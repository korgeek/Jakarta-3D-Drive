#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p reports build
exec > >(tee reports/hardware.txt) 2>&1
date -u
uname -m
sw_vers
system_profiler SPHardwareDataType SPDisplaysDataType | grep -E 'Model Name|Model Identifier|Chip:|Cores:|Memory:|Metal:|Chipset Model:'
sysctl hw.activecpu hw.memsize vm.swapusage
memory_pressure -Q
df -h .
pmset -g therm || true
xcode-select -p
xcodebuild -version || true
xcrun --show-sdk-version
xcrun metal --version || true
pkgutil --pkg-info com.apple.pkg.CLTools_Executables
clang++ --version
for tool in brew python3 cmake ninja ffmpeg ffprobe caffeinate; do command -v "$tool" || echo "$tool unavailable"; done
file "$(command -v ffmpeg)" "$(command -v ffprobe)"
ffmpeg -version | sed -n '1,2p'
ffmpeg -hide_banner -encoders 2>/dev/null | grep videotoolbox
make build/probe
file build/probe
build/probe
for codec in h264_videotoolbox hevc_videotoolbox prores_videotoolbox; do
  if ffmpeg -hide_banner -v error -nostdin -f lavfi -i testsrc2=size=3840x2160:rate=30 -t 1 -c:v "$codec" -allow_sw 0 -b:v 65M -f null -; then
      echo "$codec 4K hardware-only test passed"
  else
      echo "$codec test failed"
      [[ "$codec" != hevc_videotoolbox ]] || exit 1
  fi
done
