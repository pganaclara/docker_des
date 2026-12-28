#!/usr/bin/env python3
"""What the timing of the rows tells an observer of the network about the event.

    python3 scripts/timing.py results/<group>/ [scenario-substring ...]

Every frame is 1400 bytes and encrypted, and every node sends the same number
of rows at every step (unless DES_CHANGED_ROWS=1), so what an observer of the
network sees of a step is when each node's rows leave it. The plant prints, at
every step, the time from STEP to the first and to the last row of each node
([timing] lines). This script groups the steps by event and, for every node,
compares the mean time of its last row across events: the spread (largest
minus smallest mean) against the spread within an event (pooled standard
deviation). A spread well above the noise means the timing tells events apart.

Writes timing.md in the directory and prints it.
"""
import os
import re
import statistics
import sys


def parse(log):
    out = []                                     # (event, {node: (first, last, n)})
    for line in open(log, encoding='utf-8', errors='replace'):
        line = line.strip()
        if not line.startswith('[timing] '):
            continue
        parts = line.split()
        ev = parts[2]
        nodes = {}
        for p in parts[3:]:
            j, rest = p.split(':')
            f, l, n = rest.split('/')
            if f != '-':
                nodes[int(j)] = (int(f), int(l), int(n))
        out.append((ev, nodes))
    return out


def main(d, filt):
    acc = {}                                     # scenario -> node -> event -> [last]
    counts = {}
    for run in sorted(os.listdir(d)):
        p = os.path.join(d, run, 'node0.log')
        if not os.path.exists(p):
            continue
        scen = re.sub(r'^\d{8}-\d{6}-', '', run)
        if filt and not any(f in scen for f in filt):
            continue
        for ev, nodes in parse(p):
            for j, (f, l, n) in nodes.items():
                acc.setdefault(scen, {}).setdefault(j, {}).setdefault(ev, []).append(l)
                counts.setdefault(scen, {}).setdefault(j, set()).add(n)
    L = ['| scenario | node | events | rows per step | last row: mean over events (ms) | spread of the means across events (ms) | within an event, pooled sd (ms) | spread / sd |',
         '|---|---|---|---|---|---|---|---|']
    for scen in sorted(acc):
        for j in sorted(acc[scen]):
            byev = acc[scen][j]
            means = [statistics.mean(v) for v in byev.values()]
            within = [x - statistics.mean(v) for v in byev.values() for x in v]
            sd = statistics.pstdev(within) if len(within) > 1 else 0.0
            spread = max(means) - min(means)
            ratio = spread / sd if sd > 0 else float('inf')
            L.append(f'| {scen} | {j} | {len(byev)} | {",".join(map(str, sorted(counts[scen][j])))} | '
                     f'{statistics.mean(means):.1f} | {spread:.1f} | {sd:.1f} | {ratio:.1f} |')
    text = '\n'.join(L) + '\n'
    open(os.path.join(d, 'timing.md'), 'w').write(text)
    print(text)


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2:])
