#!/usr/bin/env bash
# Build the program, compare it with the original and print the progress.
# Fails when a function listed in data/matched.txt no longer matches.
# Usage: tools/check.sh [--update]     --update: record new matches there and in the README
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
"${PYTHON:-.venv/bin/python}" -I tools/build/build.py
rm -f build/knightrider.json   # never read the report of an earlier run
tools/reccmp.sh --json "$PWD/build/knightrider.json" --silent > /dev/null
"${PYTHON:-.venv/bin/python}" -I tools/progress.py "$@"
