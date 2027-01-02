# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The knightrider contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Build the program from src/ with Visual C++ 6.0 SP3 under Wine.

Usage: python3 -I tools/build/build.py
Output: build/knightrider/KnightRider.exe with its PDB, build/reccmp-build.yml

Compiles in parallel (BUILD_JOBS, default: the number of CPUs) and only what changed: a .cpp is
compiled again when it, or a header it includes from its own folder, is newer than its object.
"""
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / 'build'
MSVC = ROOT / 'tools' / 'build' / 'msvc.sh'

# docs/COMPILER.md has the evidence for each option.
CFLAGS = ['/O2', '/Ob2', '/ML', '/W3', '/Zi', '/DWIN32', '/DNDEBUG', '/D_WINDOWS']
LIBS = ['kernel32.lib', 'user32.lib', 'gdi32.lib', 'winmm.lib', 'advapi32.lib',
        'ole32.lib', 'version.lib', 'comctl32.lib', 'ddraw.lib', 'dinput.lib', 'dxguid.lib']
TARGETS = {
    'knightrider': {'exe': 'KnightRider.exe', 'flags': [*CFLAGS, '/GR'], 'libs': LIBS},
}
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)


def winpath(p):
    # Wine maps drive Z: to the Unix root, so this is what `winepath -w` prints.
    return 'Z:' + str(Path(p).resolve()).replace('/', '\\')


def local_includes(path, src, seen):
    """The headers under src that `path` includes, directly or through other headers."""
    for name in INCLUDE_RE.findall(path.read_text(errors='replace')):
        for base in (path.parent, src):
            header = (base / name).resolve()
            if header.is_file():
                if header not in seen:
                    seen.add(header)
                    local_includes(header, src, seen)
                break
    return seen


def compile_one(cpp, src, out, flags):
    """Returns (object or None, message, was it compiled)."""
    rel = cpp.relative_to(src)
    obj = out / 'obj' / rel.with_suffix('.obj')
    obj.parent.mkdir(parents=True, exist_ok=True)
    newest = max(f.stat().st_mtime for f in [cpp, *local_includes(cpp, src, set())])
    if obj.exists() and obj.stat().st_mtime > newest:
        return obj, '', False
    # Each object gets its own program database: VC6 locks a shared one.
    r = subprocess.run([str(MSVC), 'CL', '/c', *flags, '/I' + winpath(src), '/Fd' + winpath(obj.with_suffix('.pdb')),
                        '/Fo' + winpath(obj), winpath(cpp)], capture_output=True, text=True)
    lines = [x for x in (r.stdout + r.stderr).splitlines() if x.strip() and x.strip() != cpp.name]
    msg = f'{rel}:\n' + '\n'.join(lines) if lines else ''
    if r.returncode:
        obj.unlink(missing_ok=True)
        return None, msg or f'{rel}: the compiler failed', True
    return obj, msg, True


def build(name):
    conf, src, out = TARGETS[name], ROOT / 'src' / name, BUILD / name
    if extra := os.environ.get('EXTRA_INCLUDE'):  # for tools/fragile.py --measure
        conf = {**conf, 'flags': [*conf['flags'], '/FI' + winpath(extra), f'/DEXTRA_{Path(extra).stat().st_size}']}
    sources = sorted(src.rglob('*.cpp'))
    if not sources:
        print(f'{name}: no sources yet')
        return True
    # Objects hold absolute paths: start clean when the folder or the options change.
    stamp, want = out / 'obj' / '.stamp', f'{ROOT}\n{conf["flags"]}'
    if not stamp.exists() or stamp.read_text() != want:
        shutil.rmtree(out / 'obj', ignore_errors=True)
        (out / 'obj').mkdir(parents=True)
        stamp.write_text(want)
    # The first compile runs alone: in a new Wine prefix parallel processes race to create it.
    results = [compile_one(sources[0], src, out, conf['flags'])]
    with ThreadPoolExecutor(int(os.environ.get('BUILD_JOBS', 0)) or os.cpu_count() or 1) as pool:
        results += pool.map(lambda c: compile_one(c, src, out, conf['flags']), sources[1:])
    for _, msg, _ in results:
        if msg:
            print(msg)
    if any(obj is None for obj, _, _ in results):
        return False
    exe = out / conf['exe']
    linked, objs = out / 'obj' / '.linked', [obj for obj, _, _ in results]
    listing = '\n'.join(map(str, objs))
    if exe.exists() and linked.exists() and linked.read_text() == listing and not any(c for _, _, c in results):
        print(f'{name}: up to date')
        return True
    linked.unlink(missing_ok=True)
    exe.unlink(missing_ok=True)
    # /FORCE:UNRESOLVED: a partly written program links, so that its functions can be compared.
    # Pass arguments in a response file: hundreds of .obj paths exceed the 32 KB Windows command-line limit.
    rsp = out / 'obj' / 'link.rsp'
    rsp.write_text('\n'.join([
        '/SUBSYSTEM:WINDOWS', '/DEBUG', '/DEBUGTYPE:CV', '/INCREMENTAL:NO', '/FORCE:UNRESOLVED',
        f'/PDB:"{winpath(exe.with_suffix(".pdb"))}"', f'/OUT:"{winpath(exe)}"',
        *(f'"{winpath(obj)}"' for obj in objs), *conf['libs'],
    ]) + '\n')
    r = subprocess.run([str(MSVC), 'LINK', '@' + winpath(rsp)], capture_output=True, text=True)
    lines = [x for x in (r.stdout + r.stderr).splitlines() if x.strip()]
    missing = [x for x in lines if 'LNK2001' in x or 'LNK2019' in x]
    shown = [x for x in lines if x not in missing and 'LNK4088' not in x]
    if shown:
        print('\n'.join(shown))
    if not exe.exists():
        if not shown:
            print(f'{name}: the linker failed (exit {r.returncode})')
        return False
    linked.write_text(listing)
    print(f'{name}: built {exe.relative_to(ROOT)}, {len(missing)} unresolved externals')
    return True


def main():
    names = sys.argv[1:] or list(TARGETS)
    if bad := [n for n in names if n not in TARGETS]:
        sys.exit(f'unknown target {bad[0]}; choose from {", ".join(TARGETS)}')
    ok = all([build(n) for n in names])
    built = [n for n in TARGETS if (BUILD / n / TARGETS[n]['exe']).exists()]
    BUILD.mkdir(exist_ok=True)
    (BUILD / 'reccmp-build.yml').write_text('project: ..\ntargets:\n' + ''.join(
        f'  {n.upper()}:\n    path: {n}/{TARGETS[n]["exe"]}\n'
        f'    pdb: {n}/{Path(TARGETS[n]["exe"]).stem}.pdb\n' for n in built))
    sys.exit(not ok)


if __name__ == '__main__':
    main()
