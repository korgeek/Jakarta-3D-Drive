#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p output reports build
make -j3 "$@"
