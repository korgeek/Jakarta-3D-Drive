#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
[[ "$(uname -m)" == arm64 && "$(uname -s)" == Darwin ]] || { echo 'Native Apple Silicon macOS required'; exit 2; }
mkdir -p vendor build output reports
if ! xcrun --find clang++ >/dev/null 2>&1; then
  xcode-select --install
  echo 'Run this script again after Apple Command Line Tools installation.'
  exit 2
fi
if [[ ! -e vendor/metal-cpp-main/MetalFX/MetalFX.hpp ]]; then
  ref=8cdde68ae36a636c84cbb48ebcbc8f3b60251ea0
  curl --fail --location --retry 3 "https://codeload.github.com/apple/metal-cpp/zip/$ref" -o build/metal-cpp.zip
  unzip -oq build/metal-cpp.zip -d vendor
  mv "vendor/metal-cpp-$ref" vendor/metal-cpp-main
fi
if ! command -v ffmpeg >/dev/null || ! command -v ffprobe >/dev/null; then
  command -v brew >/dev/null || { echo 'Install native Homebrew at https://brew.sh and rerun.'; exit 2; }
  brew install ffmpeg
fi
# CLT-only installations can compile MSL from source through MTLDevice.
if ! xcrun --find metal >/dev/null 2>&1 && xcodebuild -version >/dev/null 2>&1; then
  xcodebuild -downloadComponent MetalToolchain || echo 'Using runtime Metal compiler'
fi
scripts/check_environment.sh
