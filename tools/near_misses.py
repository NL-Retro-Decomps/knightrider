#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2027 The knightrider contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Group the functions that almost match, to find the ones with one cause.

Usage: python3 -I tools/near_misses.py [WORD] [--lines N] [--json]      after tools/check.sh

  WORD       only groups with a function whose name or address has this in it
  --lines N  how many lines of a difference to show (12)

Four lists:
  1. Functions that differ from the original in the same way. Registers, places on the stack and the distance of
     jumps do not count here: they mostly follow from something else. Solve one, and try the same on the others.
  2. Variables that are in the differences of four functions or more. Its type, or an inline function around it, can be
     wrong. Popular variables are in this list by chance: look at how many functions with it do match.
  3. Functions with nothing but other registers, places on the stack or jumps. Without registers it is a real
     difference: another variable, or a jump to another place.
  4. Three functions or more with exactly the same score. This can be chance, mostly at a round number such
     as 50%. Many with one score point to a compiler option or to a fault in reccmp.

In a difference, - is the original and + is ours. R is a register (R16 and R8 a smaller one), N a number, and
<function>, <data> and the like a name.
"(other number)" and "(other name)" mean that the line is the same, apart from that.
"""
import argparse
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import progress  # noqa: E402

REGISTERS = ((re.compile(r'\be(?:[abcd]x|[sd]i|bp)\b'), 'R'), (re.compile(r'\b(?:[abcd]x|[sd]i|bp)\b'), 'R16'),
             (re.compile(r'\b[abcd][lh]\b'), 'R8'))
NUMBER = re.compile(r'-?\b(?:0x[0-9a-f]+|\d+)\b')
STACK = re.compile(r'\[esp(?: [+-] (?:0x[0-9a-f]+|\d+))?\]')
JUMP = re.compile(r'(j[a-z]+|loop[a-z]*) -?(?:0x[0-9a-f]+|\d+)')
OPERAND = re.compile(r'(?<=[ \[])[^\[\]]*? \((FUNCTION|DATA|VTABLE|STRING|WIDECHAR|FLOAT|IMPORT|IMPORT_THUNK|OFFSET|LABEL|UNK)\)')
VARIABLE = re.compile(r'(?<=\[)([^\[\]]*?)(?:\+\d+)? \((?:DATA|OFFSET)\)')
UNKNOWN = re.compile(r'<OFFSET\d+>')


def registers(text):
    """Without the names of the registers. Their size stays: another size is another type."""
    for pattern, short in REGISTERS:
        text = pattern.sub(short, text)
    return text


def normal(line):
    """(the line without what follows from other differences, its shape without numbers and names)."""
    line = JUMP.sub(r'\1 N', STACK.sub('[stack]', line))
    shape = UNKNOWN.sub('<unknown>', OPERAND.sub(lambda m: f'<{m[1].lower()}>', line))
    named = shape != line
    parts = re.split(r'(<[a-z_]+>)', shape)
    shape = ''.join(p if i % 2 else registers(NUMBER.sub('N', p)) for i, p in enumerate(parts))
    return (line if named else registers(line)), shape


def changes(entry):
    """(lines of the original, our lines) of every place that differs."""
    for _, blocks in entry['diff']:
        for block in blocks:
            if 'both' not in block:
                # Without the place in our source, which reccmp adds.
                yield tuple([x[1].split(' \t(')[0] for x in block.get(side, ())] for side in ('orig', 'recomp'))


def difference(entry):
    """What differs, as a tuple of lines. Empty when it is only registers, the stack or jumps."""
    out = []
    for theirs, ours in changes(entry):
        ours, theirs = [normal(x) for x in ours], [normal(x) for x in theirs]
        if [s for _, s in theirs] == [s for _, s in ours]:
            for (a, shape), (b, _) in zip(theirs, ours):
                if registers(a) != registers(b):
                    out.append(f'~ {shape} (other {"name" if "<" in shape else "number"})')
        else:
            out += [f'- {s}' for _, s in theirs] + [f'+ {s}' for _, s in ours]
    return tuple(out)


def small_things(entry):
    """Which of registers, stack and jumps differ."""
    kinds = set()
    for theirs, ours in changes(entry):
        for a, b in zip(theirs, ours):
            if JUMP.fullmatch(a) and JUMP.fullmatch(b):
                kinds |= {'jumps'} if a != b else set()
                continue
            if registers(a) != registers(b):
                kinds.add('stack')
            if STACK.sub('', a) != STACK.sub('', b):
                kinds.add('registers')
    return sorted(kinds)


def variables(entry):
    return sorted({m[1] for side in changes(entry) for lines in side for line in lines for m in VARIABLE.finditer(line)})


def near_misses():
    """Every function of the game that is written and does not match."""
    out = []
    for name in progress.PROGRAMS:
        report = progress.load_report(name)
        for addr, (size, _) in sorted(progress.load_functions(name).items()):
            entry = report.get(addr)
            status = progress.status_of(entry)
            if status in ('partial', 'effective'):
                if 'diff' not in entry:
                    sys.exit(f'build/{name}.json has no differences in it: run tools/check.sh')
                out.append({'address': f'0x{addr:08x}', 'name': entry['name'], 'size': size, 'status': status,
                            'score': entry['matching'], 'difference': difference(entry),
                            'small': small_things(entry), 'variables': variables(entry)})
    return out


def worth(group):
    """The groups with the most functions left to match come first, then the largest."""
    open_ = [f for f in group if f['status'] == 'partial']
    return -len(open_), -sum(f['size'] for f in open_), group[0]['address']


def groups(functions):
    alike, scores, used = defaultdict(list), defaultdict(list), defaultdict(list)
    for f in functions:
        alike[f['difference']].append(f)
        scores[f['score']].append(f)
        for v in f['variables'] if f['status'] == 'partial' else ():
            used[v].append(f)
    rest = [f for f in alike.pop((), []) if f['status'] == 'partial']
    # One or two lines in only two functions are often chance: one instruction in another place.
    same = [g for d, g in alike.items() if len(g) > 1 and (len(d) > 2 or len(g) > 2)]
    seen = {frozenset(f['address'] for f in g) for g in same}
    score = [g for g in scores.values() if len(g) > 2 and frozenset(f['address'] for f in g) not in seen]
    used = sorted(((v, g) for v, g in used.items() if len(g) > 3), key=lambda x: (-len(x[1]), x[0]))
    return sorted(same, key=worth), used, rest, sorted(score, key=lambda g: (-len(g), g[0]['address']))


def show(group, small=False):
    for f in group:
        note = '  effective' if f['status'] == 'effective' else f"  ({', '.join(f['small'])})" if small else ''
        print(f"  {f['address']} {100 * f['score']:6.2f}% {f['size']:5} bytes  {f['name']}{note}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter, usage=argparse.SUPPRESS)
    ap.add_argument('word', nargs='?', default='', help=argparse.SUPPRESS)
    ap.add_argument('--lines', type=int, default=12, help=argparse.SUPPRESS)
    ap.add_argument('--json', action='store_true', help=argparse.SUPPRESS)
    a = ap.parse_args()
    functions, word = near_misses(), a.word.lower()
    same, used, rest, score = groups(functions)

    def wanted(group):
        return any(word in f['name'].lower() or word in f['address'] for f in group)
    same, score = [g for g in same if wanted(g)], [g for g in score if wanted(g)]
    used = [(v, g) for v, g in used if word in v.lower() or wanted(g)]
    rest = [f for f in rest if wanted([f])]
    if a.json:
        print(json.dumps({'same_difference': same, 'same_variable': dict(used), 'only_small': rest, 'same_score': score}, indent=1))
        return

    print(f'{len(functions)} functions are written and do not match yet, '
          f'{sum(f["status"] == "effective" for f in functions)} of them effective.')
    print(f'\n== 1. The same difference: {len(same)} groups')
    for g in same:
        print(f'\n{len(g)} functions')
        show(g)
        lines = g[0]['difference']
        print(''.join(f'      {x}\n' for x in lines[:a.lines])
              + (f'      ... and {len(lines) - a.lines} more lines\n' if len(lines) > a.lines else ''), end='')
    print(f'\n== 2. The same variable in the difference: {len(used)} variables')
    for v, g in used:
        print(f'\n{v}: {len(g)} functions')
        show(g)
    print(f'\n== 3. Only registers, the stack or jumps differ: {len(rest)} functions\n')
    show(rest, small=True)
    print(f'\n== 4. Exactly the same score: {len(score)} groups')
    for g in score:
        print(f'\n{len(g)} functions')
        show(g)


if __name__ == '__main__':
    main()
