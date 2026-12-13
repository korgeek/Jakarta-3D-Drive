#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build output reports
make -s -j3 "$@"
