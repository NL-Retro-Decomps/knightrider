#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The knightrider contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# What CI checks without the game or its compiler: no pasted machine code, no game files, no broken links in the docs.
set -u
cd "$(dirname "$0")/.."
fail=0
bad() { echo "$1"; fail=1; }

# The decompilation is C++ only (docs/MATCHING.md).
python3 -I tools/lint_sources.py src/knightrider || fail=1
other=$(find src -mindepth 1 -maxdepth 1 ! -name knightrider)
[ -z "$other" ] || bad "only knightrider may be in src/: $other"

game=$(git ls-files | grep -iE "\.(exe|dll|iso|bin|cue|img|mdf|mds|dat|obj|lib|nif|tga|bmp|wav|ini|opt|vmb|avi|hlp)$")
[ -z "$game" ] || bad "game or compiler files: $game"
big=$(git ls-files -z -- ':!docs/media' | xargs -0 du -k | awk '$1 > 4096 { print $2 }')
[ -z "$big" ] || bad "files over 4 MB: $big"

python3 -I - <<'P' || fail=1
import os, re, subprocess, sys
bad = 0
for f in subprocess.check_output(['git', 'ls-files', '*.md'], text=True).splitlines():
    text = re.sub(r'```.*?```|`[^`\n]*`', '', open(f, encoding='utf-8').read(), flags=re.S)
    for to in re.findall(r'(?<!\w)\[[^\]]*\]\(([^)\s]+)\)|(?:src|href)="([^"]+)"', text):
        to = (to[0] or to[1]).split('#')[0]
        if to and not re.match(r'[a-z]+:', to) and not os.path.exists(os.path.join(os.path.dirname(f), to)):
            print(f'{f}: broken link to {to}')
            bad = 1
sys.exit(bad)
P
[ $fail -eq 0 ] && echo "ok"
exit $fail
