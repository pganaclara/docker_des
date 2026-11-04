#!/usr/bin/env python3
"""How much of the closed loop a run visits: the trace of the header, or the planner's.

    python3 scripts/coverage.py PROBLEM FAMILY [STEPS SEED]

Replays, in clear, the events the plant node fires (engine/des_split.h,
choose_event): the trace of the header, or, with STEPS > 0, the planner's
draws (xorshift32 from SEED among the events the plant can do and, if
controllable, the factors allow). Every decision of an encrypted run matched
the oracle, so the planner drew the same events. Prints the distinct states of
the conjunction of the factors visited, and of each factor.
"""
import sys
from leakage import parse, controllable


def main(problem, family, steps=0, seed=1):
    ne, names, seq, fams = parse(f'engine/supervisor_data_{problem}.h')
    F = fams[family]
    P = fams['LMOD'] if family == 'LMOD_RED' and steps else []
    ctrl = [controllable(n) for n in names]

    def step(f, e, q):
        for a, b in f['T'][e]:
            if a == q:
                return b
        return -1

    q = [f['init'] for f in F]
    qp = [f['init'] for f in P]
    rng = seed or 1
    seen, seen_f = {tuple(q)}, [{x} for x in q]
    for k in range(steps or len(seq)):
        dec = [all(f['en'][e][q[i]] for i, f in enumerate(F)) for e in range(ne)]
        if steps:
            cand = [e for e in range(ne)
                    if all(e not in f['alpha'] or step(f, e, q[i]) >= 0 for i, f in enumerate(F))
                    and all(e not in f['alpha'] or step(f, e, qp[i]) >= 0 for i, f in enumerate(P))
                    and (not ctrl[e] or dec[e])]
            if not cand:
                print(f'blocked after {k} steps'); break
            rng ^= (rng << 13) & 0xffffffff; rng ^= rng >> 17; rng ^= (rng << 5) & 0xffffffff
            e = cand[rng % len(cand)]
        else:
            e = seq[k]
        for i, f in enumerate(F):
            if e in f['alpha']:
                q[i] = step(f, e, q[i])
        for i, f in enumerate(P):
            if e in f['alpha']:
                qp[i] = step(f, e, qp[i])
        seen.add(tuple(q))
        for i, x in enumerate(q):
            seen_f[i].add(x)
    per = ' + '.join(f'{len(s)}/{f["n"]}' for s, f in zip(seen_f, F))
    print(f'{problem} {family} {"planner %d steps, seed %d" % (steps, seed) if steps else "trace %d steps" % len(seq)}: '
          f'{len(seen)} states of the conjunction visited; per factor {per}')


if __name__ == '__main__':
    a = sys.argv[1:]
    main(a[0], a[1], int(a[2]) if len(a) > 2 else 0, int(a[3]) if len(a) > 3 else 1)
