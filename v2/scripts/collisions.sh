#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
make -s -j2 build/audit build/specs build/measure
mkdir -p reports
build/specs >data/specs.csv
build/measure >reports/measurements.csv
build/audit 2>reports/audit.log
.venv/bin/python scripts/audit.py | tee reports/audit.txt
.venv/bin/python scripts/envelopes.py | tee reports/mirrors.txt
.venv/bin/python scripts/static.py | tee reports/static.txt
