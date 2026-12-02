#!/usr/bin/env python3
"""What two reads of a supervisor node's memory can relate.

    python3 scripts/linkability.py results/<group>/       (runs made with DES_DUMP=1)

With DES_DUMP=1 every supervisor node prints, after every step, a fingerprint
of each of its cells (the first 4 bytes of their SHA-256): what a reader of its
memory between two steps finds. For two reads d steps apart this script counts
the cells of the later read that are also in the earlier one. When the cells
only move (the protocol of the two boards), every cell of the second read is
in the first, and the reader learns the permutation between them, and with it
the state if it knew the state at the first read. With re-randomization
(DES_RERAND=1) no cell is shared.

Writes linkability.md in the directory and prints it.
"""
import os
import re
import sys


def cells_of(log):
    snaps = {}
    for line in open(log, encoding='utf-8', errors='replace'):
        if line.startswith('[cells] '):
            parts = line.split()
            snaps[int(parts[1])] = parts[2:]
    return snaps


def shared(a, b):
    sa = set(a)
    return sum(1 for x in b if x in sa)


def main(d):
    rows = []
    for run in sorted(os.listdir(d)):
        path = os.path.join(d, run)
        if not os.path.isdir(path):
            continue
        scen = re.sub(r'^\d{8}-\d{6}-', '', run)
        for name in sorted(os.listdir(path)):
            m = re.fullmatch(r'node(\d+)\.log', name)
            if not m or m.group(1) == '0':
                continue
            snaps = cells_of(os.path.join(path, name))
            if len(snaps) < 2:
                continue
            ks = sorted(snaps)
            n = len(snaps[ks[0]])
            for gap in (1, 5):
                tot = sh = pairs = full = 0
                for k in ks:
                    if k + gap in snaps:
                        s = shared(snaps[k], snaps[k + gap])
                        tot += n; sh += s; pairs += 1; full += s == n
                if pairs:
                    rows.append((scen, int(m.group(1)), n, gap, pairs, sh / tot, full / pairs))
    L = ['| scenario | node | cells | reads apart (steps) | pairs of reads | cells of the 2nd read found in the 1st | pairs with every cell found |',
         '|---|---|---|---|---|---|---|']
    for scen, j, n, gap, pairs, frac, full in rows:
        L.append(f'| {scen} | {j} | {n} | {gap} | {pairs} | {100 * frac:.1f} % | {100 * full:.1f} % |')
    text = '\n'.join(L) + '\n'
    open(os.path.join(d, 'linkability.md'), 'w').write(text)
    print(text)


if __name__ == '__main__':
    main(sys.argv[1])
