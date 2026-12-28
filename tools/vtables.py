# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The knightrider contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Compare every virtual table with the original, with its length.

Usage: .venv/bin/python -I tools/vtables.py [--verbose] [CLASS]      (run tools/check.sh first)
  --verbose   show every slot that differs
  CLASS       only tables of classes with this text in their name; implies --verbose

`tools/reccmp.sh vtable` takes the length of our table, so a table that misses its last functions can pass.
This reads the length from data/classes.tsv. It also knows that the original linker kept one copy of equal
functions: a slot with the same code as the original counts as right. A slot is one of:
  same       the function reccmp pairs with the original's, or one with the same code
  unwritten  nobody has written the original function yet
  different  another function
  missing    our table ends before this slot
It only reports, and never fails because of a difference.
"""
import logging
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools' / 'analysis'))
from disasm import function  # noqa: E402
from pe import PE  # noqa: E402
from reccmp.compare import Compare  # noqa: E402
from reccmp.project.detect import RecCmpProject  # noqa: E402
from reccmp.types import ImageId  # noqa: E402

HEX = re.compile(r'0x[0-9a-f]+')


def original_tables():
    out = {}
    for line in (ROOT / 'data' / 'classes.tsv').read_text().splitlines():
        cells = line.split('\t')
        if re.fullmatch('[0-9a-f]{8}', cells[0]):
            out[int(cells[0], 16)] = [int(x, 16) for x in cells[4].split(',')]
    return out


class Tables:
    def __init__(self):
        target = RecCmpProject.from_directory(ROOT / 'build').get('KNIGHTRIDER')
        self.compare = Compare.from_target(target)
        self.db = self.compare._db
        self.orig, self.ours = PE(target.original_path), PE(target.recompiled_path)
        self.text = {pe: pe.section('.text') for pe in (self.orig, self.ours)}

    def in_text(self, pe, va):
        _, start, size, _, _ = self.text[pe]
        return start <= va < start + size

    def paired(self, a, b):
        entity = self.db.get(ImageId.ORIG, a)
        return entity is not None and entity.recomp_addr == b

    def normal(self, pe, ins, start, end):
        """The instruction without addresses, and the addresses."""
        found = []

        def replace(m):
            va = int(m[0], 16)
            if start <= va < end:
                return f'+{va - start:x}'
            if pe.off(va) is not None or any(s <= va < s + n for _, s, n, _, _ in pe.sections):
                found.append(va)
                return 'ADDRESS'
            return m[0]
        return HEX.sub(replace, f'{ins.mnemonic} {ins.op_str}'), found

    def same_code(self, a, b, depth=0):
        """The same instructions, and every address in them belongs together."""
        x, y = function(self.orig, a), function(self.ours, b)
        if not x or len(x) != len(y):
            return False
        ends = x[-1].address + x[-1].size, y[-1].address + y[-1].size
        for i, j in zip(x, y):
            (one, to), (two, ours) = self.normal(self.orig, i, a, ends[0]), self.normal(self.ours, j, b, ends[1])
            if one != two or len(to) != len(ours):
                return False
            for p, q in zip(to, ours):
                if not self.paired(p, q) and not (depth < 3 and self.in_text(self.orig, p) and self.in_text(self.ours, q)
                                                  and self.same_code(p, q, depth + 1)):
                    return False
        return True

    def slots(self, table, original):
        """(kind, original function, our function) for every slot of the original, and our length."""
        count = table.any_size(ImageId.RECOMP) // 4
        ours = [self.ours.u32(table.recomp_addr + 4 * i) for i in range(count)]
        while ours and not ours[-1]:  # padding after the table
            ours.pop()
        out = []
        for i, a in enumerate(original):
            if i >= len(ours):
                out.append(('missing', a, None))
                continue
            b, entity = ours[i], self.db.get(ImageId.ORIG, a)
            if self.paired(a, b) or (self.in_text(self.ours, b) and self.same_code(a, b)):
                kind = 'same'
            else:
                kind = 'different' if entity is not None and entity.recomp_addr else 'unwritten'
            out.append((kind, a, b))
        return out, len(ours)

    def name(self, image, va):
        entity = self.db.get(image, va)
        return entity.best_name() if entity is not None else 'no name'


def main():
    args = sys.argv[1:]
    only = next((a for a in args if a[0] != '-'), None)
    verbose = '--verbose' in args or only
    logging.disable(logging.CRITICAL)
    tables, originals = Tables(), original_tables()
    kinds, total = Counter(), Counter()
    for table in tables.compare.get_vtables():
        name = table.best_name().split('::`')[0]
        if only and only not in name:
            continue
        original = originals.get(table.orig_addr)
        if original is None:
            print(f'0x{table.orig_addr:08x} {name}: not in data/classes.tsv')
            continue
        slots, length = tables.slots(table, original)
        found = Counter(kind for kind, _, _ in slots)
        kinds += found
        total['tables'] += 1
        total['complete'] += found['same'] == len(slots) and length == len(slots)
        total['short'] += length < len(slots)
        total['long'] += length > len(slots)
        total['hidden'] += length < len(slots) and found['same'] == length
        if found['same'] == len(slots) == length:
            continue
        print(f'0x{table.orig_addr:08x} {name}: {length} of {len(slots)} slots, '
              + ', '.join(f'{n} {kind}' for kind, n in found.items()))
        if verbose:
            for i, (kind, a, b) in enumerate(slots):
                if kind != 'same':
                    mine = f'ours: {tables.name(ImageId.RECOMP, b)}' if b else ''
                    print(f'    0x{4 * i:02x} {kind:9} 0x{a:08x} {tables.name(ImageId.ORIG, a)}  {mine}'.rstrip())
    print(f'{total["tables"]} tables: {total["complete"]} complete, {total["short"]} too short, {total["long"]} too long; '
          f'{total["hidden"]} of the short ones are right as far as they go')
    print('slots: ' + ', '.join(f'{kinds[k]} {k}' for k in ('same', 'unwritten', 'different', 'missing')))


if __name__ == '__main__':
    main()
