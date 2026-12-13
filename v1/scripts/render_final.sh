#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build.sh build/sudirman
spp=16
# Keep only encoded shots. Never mix segments from different visual revisions.
rev=$(shasum -a 256 src/{geometry.hpp,traffic.hpp,city.hpp,atlas.hpp,sudirman.cpp,metal.hpp,city.metal} scripts/encode.sh | shasum | cut -c1-12)
dir="build/shots-$rev-$spp"
mkdir -p "$dir"
log=reports/render.log
exec > >(tee -a "$log") 2>&1
printf 'run=%s UTC=%s epoch=%s\n' "$dir" "$(date -u +%FT%TZ)" "$(date +%s)"
build/sudirman 3840 3840 431 5 4 3 3 | scripts/encode.sh "$dir/trial.mp4"
probe(){
    ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$1"
}
[[ "$(probe "$dir/trial.mp4")" == 5 ]]
ffprobe -v error -show_entries stream=codec_name,profile,pix_fmt,nb_frames -of default=nw=1 "$dir/trial.mp4"
ffmpeg -v error -xerror -i "$dir/trial.mp4" -frames:v 1 -vf scale=1280:-2 -y reports/trial.png
: > "$dir/concat.txt"
start=0
t0=$(date +%s)
rendered=0
for end in 180 360 510 660 900; do
    total=$((end-start))
    name=$(printf 'shot_%03d.mp4' "$start")
    if [[ -f "$dir/$name" && "$(probe "$dir/$name")" == "$total" ]]; then
        echo "recover $name"
    else
        echo "begin $name $(date -u +%FT%TZ)"
        memory_pressure -Q
        df -h .
        [[ $(df -k . | awk 'NR==2 {print $4}') -gt 2097152 ]] || { echo 'Under 2 GiB remaining'; exit 1; }
        caffeinate -i build/sudirman 3840 3840 "$start" "$total" "$spp" 3 3 | scripts/encode.sh "$dir/partial.mp4"
        [[ "$(probe "$dir/partial.mp4")" == "$total" ]]
        ffmpeg -v error -xerror -i "$dir/partial.mp4" -f null -
        mv "$dir/partial.mp4" "$dir/$name"
        rendered=$((rendered+total))
        duration=$(($(date +%s)-t0))
        printf 'checkpoint=%d/900 elapsed=%ds remaining_estimate=%ds\n' "$end" "$duration" "$((duration*(900-end)/rendered))"
    fi
    printf "file '%s'\n" "$name" >> "$dir/concat.txt"
    start=$end
done
ffmpeg -v error -nostdin -y -f concat -safe 0 -i "$dir/concat.txt" -c copy -video_track_timescale 90000 -tag:v hvc1 "$dir/picture.mp4"
[[ "$(probe "$dir/picture.mp4")" == 900 ]]
echo "finished $(date -u +%FT%TZ) epoch=$(date +%s)"
printf '%s\n' "$dir" > build/current
scripts/deliver.sh
