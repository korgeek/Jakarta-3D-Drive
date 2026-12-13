# Shared names in render, validation and audio mix scripts.
case "$1" in
 day) stem=Jakarta-1080p; caption='Dukuh Atas to Bundaran HI | Daylight';;
 rain) stem=Jakarta-Rain-1080p; caption='Dukuh Atas to Bundaran HI | Rain at night';;
 *) echo 'Expected day or rain' >&2; exit 2;;
esac
export VARIANT="$1"
