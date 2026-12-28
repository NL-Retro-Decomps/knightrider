#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The knightrider contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Run a reccmp tool on the program that tools/build/build.py built.
# Usage: tools/reccmp.sh [vtable|datacmp|decomplint|stackcmp] [arguments...]
#   tools/reccmp.sh --nolib                 score every function in src/knightrider
#   tools/reccmp.sh --verbose 0x401000      show how one function differs
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export WINEDEBUG=-all
export WINEPREFIX="${WINEPREFIX:-$HOME/.local/share/knightrider/wineprefix}"
TOOL=reccmp
if [[ "${1:-}" =~ ^(vtable|datacmp|decomplint|stackcmp)$ ]]; then TOOL="reccmp-$1"; shift; else TOOL=reccmp-reccmp; fi
cd "$ROOT/build"
exec "${RECCMP_VENV:-$ROOT/.venv}/bin/$TOOL" --target KNIGHTRIDER "$@" 2> >(grep -vE 'winediag|systray|explorer' >&2)
