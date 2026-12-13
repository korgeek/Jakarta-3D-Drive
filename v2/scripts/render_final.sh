#!/bin/bash
# No persistent power settings. Sleep assertion ends when this process exits.
set -euo pipefail
cd "$(dirname "$0")/.."
unset STUDIO CHECKS AUDIT
source scripts/variant.sh "${1:-day}"
export AFTERNOON=1
r="reports/$VARIANT"
mkdir -p "$r"

scripts/build.sh build/sudirman
base=${SPP:-160}
target=${TARGET_END:-0}
frames=1710
rev=$(shasum -a 256 src/*.hpp src/*.inc src/city.metal src/sudirman.cpp data/{checks,road0,road1,road2,road3,timing,footprints}.txt scripts/encode1080.sh | shasum -a 256 | cut -c1-14)
dir=build/render-$VARIANT-$rev-$base
mkdir -p "$dir"
printf '%s\n' "$dir" > build/active
exec > >(tee -a $r/render.log) 2>&1
echo "run=$dir start=$(date +%s) $(date -u +%FT%TZ) base=$base target=$target"
probe(){
    ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$1"
}
: > "$dir/concat.txt"
printf 'first,count,spp,elapsed_seconds\n' >$r/segments.csv
spp=$base
for ((start=0; start<frames; start+=30)); do
  name=$(printf 's%04d' "$start")
  end=$((start+30))
  if [[ -s "$dir/$name.csv" && -s "$dir/$name.mp4" && "$(probe "$dir/$name.mp4")" == 30 ]]; then
     echo "recover $name"
  else
     # Explicit run budgets use measured rate in the last 5 segments.
     # Fixed offline replays can use the included production schedule.
     if [[ -n "${SCHEDULE:-}" ]]; then
        spp=$(awk -F, -v n="$start" 'NR>1 && $1==n {print $3}' "$SCHEDULE")
        [[ "$spp" =~ ^[0-9]+$ && "$spp" -gt 0 ]]
     elif (( target>0 && start>0 )); then
        spp=$(tail -5 $r/segments.csv | awk -F, -v left="$((target-$(date +%s)))" -v count="$((frames-start))" '
          $2+0>0 {secs+=$4; samples+=$3*$2; last=$3}
          END{ideal=(left-count*.07)*samples/(secs*count)
              v=.4*last+.6*ideal
              if (v>last+16) v=last+16
              if (v<last-24 && count>120) v=last-24
              v=4*int(v/4+.5)
              print (v<24?24:v>352?352:v)}')
     fi
     memory_pressure -Q
     avail=$(df -k . | awk 'NR==2 {print $4}')
     [[ "$avail" -gt 2097152 ]] || { echo "Under 2 GiB remaining"; exit 1; }
     t0=$(date +%s)
     echo "start=$start spp=$spp epoch=$t0 availKB=$avail $(date -u +%FT%TZ)"
     caffeinate -i build/sudirman 1920 1920 "$start" 30 "$spp" 4 3 | scripts/encode1080.sh "$dir/partial.mp4"
     [[ "$(probe "$dir/partial.mp4")" == 30 ]]
     ffmpeg -v error -nostdin -xerror -i "$dir/partial.mp4" -f null -
     ffmpeg -v error -nostdin -y -i "$dir/partial.mp4" -vf 'select=eq(n\,15),scale=960:540' -frames:v 1 -q:v 2 "$dir/$name.jpg"
     mv "$dir/partial.mp4" "$dir/$name.mp4"
     dt=$(($(date +%s)-t0))
     echo "$start,30,$spp,$dt" > "$dir/$name.csv"
     echo "checkpoint=$end/$frames elapsed=$dt est_remaining=$((dt*(frames-end)/30)) epoch=$(date +%s)"
  fi
  printf "file '%s.mp4'\n" "$name" >> "$dir/concat.txt"
  cat "$dir/$name.csv" >>$r/segments.csv
done
ffmpeg -v error -nostdin -y -f concat -safe 0 -i "$dir/concat.txt" -c copy -video_track_timescale 90000 -tag:v avc1 "$dir/picture.mp4"
[[ "$(probe "$dir/picture.mp4")" == "$frames" ]]
echo "assembled $(date -u +%FT%TZ) epoch=$(date +%s)"
printf '%s\n' "$dir" > "build/current-$VARIANT"
scripts/deliver.sh "$VARIANT"
echo "delivered $(date -u +%FT%TZ) epoch=$(date +%s)"
