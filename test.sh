#!/bin/bash
# Build both renderers and decode the resulting images. No downloads.
set -euo pipefail
cd "$(dirname "$0")"
if [[ "$(uname -s)" != Darwin || "$(uname -m)" != arm64 ]]; then
  echo "Run in a native arm64 terminal on an Apple silicon Mac." >&2
  exit 2
fi
for tool in make xcrun ffmpeg ffprobe; do
  command -v "$tool" >/dev/null || { echo "Missing $tool. See README.md." >&2; exit 2; }
done
xcrun --find clang++ >/dev/null
unset STUDIO CHECKS AUDIT ENGINE AFTERNOON VARIANT
render() {
  local name="$1" frame="$2" quality="$3"
  local dest="build/samples/$name.png"
  build/sudirman 960 960 "$frame" 1 12 "$quality" 0 |
    ffmpeg -nostdin -loglevel error -y -f rawvideo -pixel_format rgba -video_size 960x540 -i - -frames:v 1 -update 1 "$dest"
  [[ "$(ffprobe -v error -select_streams v:0 -show_entries stream=width,height -of csv=p=0 "$dest")" == "960,540" ]]
  ffmpeg -nostdin -v error -xerror -i "$dest" -frames:v 1 -f null -
  echo "OK  $version/$dest"
}
for version in v1 v2; do
  (
    cd "$version"
    scripts/build.sh build/sudirman
    mkdir -p build/samples
    if [[ "$version" == v1 ]]; then
      render sudirman 229 3
    else
      export AFTERNOON=1 VARIANT=day
      render day 1155 4
      export VARIANT=rain
      render rain 1155 4
      if cmp -s build/samples/day.png build/samples/rain.png; then
        echo "Day and rain images are identical" >&2
        exit 1
      fi
    fi
  )
done
