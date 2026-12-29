# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The knightrider contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Write data/knightrider.csv: every function of Knight Rider.exe, and data/classes.tsv: its classes.

Usage: .venv/bin/python -I tools/inventory.py

Columns: address|size|region|hint|symbol|type|near|calls|twin|suggested|purpose
  region   whose code it is, by the borders in REGIONS. Only "game" (Davilex) counts
  hint     the class, for a virtual function. Empty when unrelated classes share it: the linker
           merged functions with the same code
  symbol, type   the name of a function of Microsoft's runtime, found by tools/analysis/libmatch.py
           or written in data/runtime_names.txt
  near     without a hint: the classes of the virtual functions before and after it
  calls    how many different functions of the game it calls
  twin     the first function with the same code, apart from the addresses in it
  suggested, purpose   from data/knightrider_names.txt
The scrambled pages are one line of their own, with region "scrambled" and no count.
Needs orig/ and toolchain/vs6sp3.
"""
import re
import sys
from bisect import bisect_right
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools' / 'analysis'))
import libmatch  # noqa: E402
import rtti  # noqa: E402
from functions import Analyzer  # noqa: E402

IMAGE = str(ROOT / 'orig' / 'Knight Rider.exe')
LIB = ROOT / 'toolchain' / 'vs6sp3' / 'VC98' / 'LIB'
# The linker kept the libraries together. docs/research/discoveries.md has the evidence for each border.
REGIONS = [
    (0x401000, 'game'),
    (0x43ffa0, 'ipion'),
    (0x469e90, 'netimmerse'),
    (0x47fa10, 'game'),
    (0x556000, 'scrambled'),
    (0x55b000, 'microsoft'),
    (0x568a50, 'netimmerse'),
    (0x5cdd20, 'ipion'),
    (0x5fed70, 'game'),
    (0x60ad90, 'microsoft'),
    (0x60bac0, 'funclets'),
]
SCRAMBLED = (0x556000, 0x55b000)


def region_of(address):
    return REGIONS[bisect_right(REGIONS, (address, '~')) - 1][1]


def known_names():
    path = ROOT / 'data' / 'knightrider_names.txt'
    lines = path.read_text().splitlines() if path.exists() else []
    return {int(address, 16): (suggested, purpose)
            for address, suggested, _, purpose in (line.split('|') for line in lines if line[:1] not in ('', '#'))}


def runtime_names():
    """[(address, size, symbol)] from data/runtime_names.txt"""
    lines = (ROOT / 'data' / 'runtime_names.txt').read_text().splitlines()
    return [(int(a, 16), int(size), symbol) for a, size, symbol, _ in (x.split('|') for x in lines if x[:1] != '#')]


def shape(analyzer, start, size):
    """(the code of a function with its addresses left out, the functions it calls)."""
    out, calls, at = [], set(), start
    while at < start + size and (ins := analyzer.insn(at)) is not None:
        text = f'{ins.mnemonic} {ins.op_str}'
        if ins.mnemonic == 'call' or ins.mnemonic[0] == 'j':
            if m := re.fullmatch(r'0x([0-9a-f]+)', ins.op_str):
                target = int(m[1], 16)
                inside = start <= target < start + size
                text = f'{ins.mnemonic} {target - start if inside else "function"}'
                if not inside:
                    calls.add(target)
        out.append(re.sub(r'0x[4-9a-f][0-9a-f]{5}\b', 'address', text))
        at += ins.size
    return '\n'.join(out), calls


def owners(tables):
    """{virtual function: the class that introduced it, or '' when unrelated classes share it}"""
    bases, users = {}, {}
    for _, _, name, base, functions in tables:
        bases.setdefault(name, set()).update(base)
        for f in functions:
            users.setdefault(f, set()).add(name)
    out = {}
    for f, names in users.items():
        top = [n for n in names if not bases[n] & (names - {n})]
        out[f] = top[0] if len(top) == 1 else ''
    return out


def find_functions(tables):
    analyzer = Analyzer(IMAGE, scrambled=SCRAMBLED)
    seeds = [f for *_, functions in tables for f in functions if analyzer.in_text(f)]
    return analyzer, {a: e - a for a, e in analyzer.run(seeds).items() if e > a}


def library(name):
    return [(a, size, names[0]) for a, size, _, names in libmatch.match(IMAGE, str(LIB / name))
            if names and region_of(a) == 'microsoft']


def main():
    tables = rtti.tables(rtti.PE(IMAGE))
    with ProcessPoolExecutor() as pool:
        libs = [pool.submit(library, name) for name in ('LIBC.LIB', 'LIBCP.LIB')]
        analyzer, funcs = find_functions(tables)
        symbols = {}
        for lib in libs:
            for a, size, name in lib.result():
                symbols.setdefault(a, (size, name))
    by_hand = {a: (size, name) for a, size, name in runtime_names()}
    symbols.update(by_hand)
    # The library's sizes and starts are exact, so they replace what following the code found.
    exact = sorted(symbols)
    for a in list(funcs):
        i = bisect_right(exact, a) - 1
        if i >= 0 and a < exact[i] + symbols[exact[i]][0]:
            del funcs[a]
    funcs.update({a: size for a, (size, _) in symbols.items()})
    # Exception handling funclets belong to their functions.
    funcs = {a: size for a, size in funcs.items() if region_of(a) != 'funclets'}

    known, owner = known_names(), owners(tables)
    if missing := [f'{a:08x}' for a in known if a not in funcs or region_of(a) != 'game']:
        sys.exit(f'data/knightrider_names.txt: not a function of the game: {", ".join(missing)}')
    order = sorted(funcs)
    before, last = {}, ''
    for a in order:
        before[a] = last
        last = owner.get(a) or last
    after, last = {}, ''
    for a in reversed(order):
        after[a] = last
        last = owner.get(a) or last

    first, count = {}, {}
    rows = [(SCRAMBLED[0], f'{SCRAMBLED[0]:08x}|{SCRAMBLED[1] - SCRAMBLED[0]}|scrambled||||||||')]
    for a in order:
        region, size = 'microsoft' if a in by_hand else region_of(a), funcs[a]
        hint, symbol = owner.get(a, ''), symbols.get(a, (0, ''))[1]
        extra = '||||'
        if region == 'game':
            code, calls = shape(analyzer, a, size)
            twin = first.setdefault(code, a)
            near = '' if hint else f'{before[a]}-{after[a]}'
            extra = '|'.join([near, str(sum(region_of(c) == 'game' and c not in by_hand for c in calls if c in funcs)),
                              f'{twin:08x}' if twin != a else '', *known.get(a, ('', ''))])
        rows.append((a, f'{a:08x}|{size}|{region}|{hint}|{symbol}|{"library" if symbol else ""}|{extra}'))
        n = count.setdefault(region, [0, 0])
        n[0], n[1] = n[0] + 1, n[1] + size
    (ROOT / 'data' / 'knightrider.csv').write_text(
        '# Generated by tools/inventory.py. Do not edit by hand.\n'
        'address|size|region|hint|symbol|type|near|calls|twin|suggested|purpose\n'
        + '\n'.join(row for _, row in sorted(rows)) + '\n')
    rtti.write(tables, ROOT / 'data' / 'classes.tsv')
    for region, (functions, size) in count.items():
        print(f'{region:11}{functions:6} functions {size:8} bytes')
    print(f'{len(symbols)} runtime functions named')


if __name__ == '__main__':
    main()
