#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
osm() {
  [ -s "cache/osm$1.json" ] || curl -fSL --retry 1 -A "Dukuh-Atas-3D-local/2.0" --max-time 80 "https://api.openstreetmap.org/api/0.6/map.json?bbox=$2" -o "cache/osm$1.json"
}
osm 1 '106.8202,-6.2028,106.8256,-6.1930'
osm 2 '106.8180,-6.1930,106.8276,-6.1885'
osm 3 '106.8180,-6.2053,106.8276,-6.2028'
osm 4 '106.8170,-6.2028,106.8202,-6.1930'
osm 5 '106.8256,-6.2028,106.8285,-6.1930'
