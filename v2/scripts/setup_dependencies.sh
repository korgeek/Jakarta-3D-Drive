#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
[[ "$(uname -m)" == arm64 && "$(uname -s)" == Darwin ]] || { echo 'Use native Apple Silicon macOS'; exit 2; }
mkdir -p vendor build output reports cache
if ! xcrun --find clang++ >/dev/null 2>&1; then
  xcode-select --install
  echo 'Run again when Command Line Tools installation finishes.'
  exit 2
fi
if [[ ! -e vendor/metal-cpp-main/MetalFX/MetalFX.hpp ]]; then
  ref=8cdde68ae36a636c84cbb48ebcbc8f3b60251ea0
  curl --fail --location --retry 3 "https://codeload.github.com/apple/metal-cpp/zip/$ref" -o build/metal-cpp.zip
  unzip -oq build/metal-cpp.zip -d vendor
  mv "vendor/metal-cpp-$ref" vendor/metal-cpp-main
fi
if ! command -v ffmpeg >/dev/null || ! command -v ffprobe >/dev/null; then
  brew install ffmpeg
fi
if [[ "${1:-}" == "analysis" ]]; then
 command -v uv >/dev/null || brew install uv
 uv venv --allow-existing --python 3.12 .venv
 uv pip install --python .venv/bin/python -r requirements.txt
fi
scripts/check_environment.sh
