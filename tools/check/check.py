#!/usr/bin/env python3
"""check.py — the controllers of engine/ checked without UltraDES (pure Python).

    python3 tools/check/check.py [problem ...]       (default: ct2 to ct5 and fms, about 10 s)

From the plants and specifications (models.py) it synthesizes the local modular
supervisors (des.py) and checks, against the headers of engine/:
  1. they have the states of the header's, and they do not conflict: their
     composition is nonblocking, and so is the monolithic supervisor;
  2. every event of every localized controller is injective;
  3. the closed loop of the plant with the localized controllers, explored state
     by state, allows exactly the events of the monolithic supervisor, and every
     controller defines every event of its alphabet that occurs.
Exit status 0 when all of it holds.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ENGINE = os.path.join(HERE, '..', '..', 'engine')
sys.path.insert(0, HERE)

from des import Aut, closed_loop_equal, coreachable, local_modular, sync_all  # noqa: E402
from models import build  # noqa: E402


def controllers(problem):
    """The names of the events, the localized controllers of the header, and the events each decides."""
    data = open(os.path.join(ENGINE, f'supervisor_data_{problem}.h')).read()
    names = re.findall(r'static const char EV_\d+\[\] PROGMEM = "([^"]+)";', data)
    t = open(os.path.join(ENGINE, f'supervisor_loc_{problem}.h')).read()
    arr = {m.group(1): m.group(2) for m in re.finditer(r'\b(loc\w+)\[\] PROGMEM = \{([^}]*)\}', t)}
    ints = lambda a: [int(x) for x in arr[a].split(',')]
    decides = [int(x, 16) for x in re.search(r'LOC_DECIDES\[\] = \{([^}]*)\}', t).group(1).replace('ULL', '').split(',')]
    out = []
    for k, mask in enumerate(decides):
        cnt, tr = ints(f'loc{k}_tcnt'), ints(f'loc{k}_trans')
        own = {e for i, e in enumerate(names) if mask >> i & 1}
        a = Aut(f'loc{k}', own | {e for e, c in zip(names, cnt) if c}, own)
        init = ints(f'loc{k}_init')
        assert init[0] == 1 and sum(init) == 1
        for _ in init:
            a.add_state()
        i = 0
        for e, c in zip(names, cnt):
            pairs = [(tr[2 * j], tr[2 * j + 1]) for j in range(i, i + c)]
            i += c
            assert len({q for _, q in pairs}) == c, f'loc{k}: event {e} is not injective'
            for p, q in pairs:
                a.d[p][e] = q
        out.append((a, own))
    mono = int(re.search(r'monolithic: (\d+) states', t).group(1))
    sizes = [int(x) for x in re.search(r'Local modular supervisors: \[([^\]]*)\]', t).group(1).split(',')]
    return out, sizes, mono


def check(problem):
    plants, specs, _ = build(problem)
    ctrls, sizes, nmono = controllers(problem)
    sup = local_modular(plants, specs)
    assert [s.n for s in sup] == sizes, f'local modular supervisors {[s.n for s in sup]}, the header has {sizes}'
    mono = sync_all(sup, 'mono')
    assert mono.n == nmono, f'monolithic {mono.n}, the header has {nmono}'
    assert len(coreachable(mono, set(range(mono.n)))) == mono.n, 'the local modular supervisors conflict'
    ok, n = closed_loop_equal(sync_all(plants), [a for a, _ in ctrls], mono,
                              lambda q, e: all(e in a.d[q[k]] for k, (a, own) in enumerate(ctrls) if e in own))
    assert ok, f'the closed loops differ: {n}'
    print(f'{problem}: {len(ctrls)} controllers, {sum(a.n for a, _ in ctrls)} states, every event injective; local modular '
          f'{sizes}, no conflict; closed loop equal to the monolithic supervisor ({nmono} states) in {n} situations', flush=True)


if __name__ == '__main__':
    for p in sys.argv[1:] or ['cluster_tool_2', 'cluster_tool_3', 'cluster_tool_4', 'cluster_tool_5', 'fms']:
        check(p)
