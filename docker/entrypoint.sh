#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The knightrider contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Container entry: checks what is mounted and runs the command (default: tools/check.sh).
set -euo pipefail
cd /work
[ -f "$MSVC6_ROOT/VC98/BIN/CL.EXE" ] || { echo "Visual C++ 6.0 SP3 is not mounted at $MSVC6_ROOT" >&2; exit 2; }
sha256sum -c --quiet data/original.sha256

# Wine only accepts a prefix that belongs to the current user, so copy the prepared one.
if [ "$(stat -c %u "$WINEPREFIX")" != "$(id -u)" ]; then
    cp -r "$WINEPREFIX" /tmp/wineprefix
    export WINEPREFIX=/tmp/wineprefix
fi

# reccmp-user.yml is different for everyone and not in git.
[ -f reccmp-user.yml ] || printf 'targets:\n  KNIGHTRIDER:\n    path: orig/Knight Rider.exe\n' > reccmp-user.yml
exec "$@"
