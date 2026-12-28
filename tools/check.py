#!/usr/bin/env python3
"""check.py — the controllers of engine/ checked without UltraDES (pure Python).

    python3 tools/check.py [problem ...]       (default: ct2 to ct5 and fms, about 10 s)

From the plants and specifications (the notebook of PHE-SCT, cell 4) it synthesizes the local modular
supervisors (supc, below) and checks, against the headers of engine/:
  1. they have the states of the header's, and they do not conflict: their
     composition is nonblocking, and so is the monolithic supervisor;
  2. every event of every localized controller is injective;
  3. the closed loop of the plant with the localized controllers, explored state
     by state, allows exactly the events of the monolithic supervisor, and every
     controller defines every event of its alphabet that occurs.
Exit status 0 when all of it holds.

A state of an automaton is an integer 0..n-1, and 0 is always the initial one. A state of a
product remembers its components in `comp`.
"""
from __future__ import annotations

import os
import re
import sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
ENGINE = os.path.join(HERE, '..', 'engine')


# ---- automata and synthesis ----

class Aut:
    def __init__(self, name, events, ctrl, n=0):
        self.name = name
        self.events = frozenset(events)       # the alphabet
        self.ctrl = frozenset(ctrl)           # the controllable events (of the alphabet)
        self.n = n
        self.marked = set()
        self.d = []                           # d[q] = {event: q'}
        self.comp = []                        # comp[q] = tuple of component states
        self.label = []                       # a readable name per state

    def add_state(self, marked=False, comp=None, label=None):
        q = self.n
        self.n += 1
        self.d.append({})
        if marked:
            self.marked.add(q)
        self.comp.append(comp)
        self.label.append(label if label is not None else str(q))
        return q

    def trans(self):
        for q in range(self.n):
            for e, t in self.d[q].items():
                yield q, e, t

    def ntrans(self):
        return sum(len(x) for x in self.d)

    def __repr__(self):
        return f"Aut({self.name}: {self.n} states, {self.ntrans()} transitions, {len(self.events)} events)"


def dfa(name, transitions, init, marked, ctrl):
    """transitions: (state name, event, state name); marked: state names."""
    names = [init]
    for s, _, t in transitions:
        for x in (s, t):
            if x not in names:
                names.append(x)
    events = sorted({e for _, e, _ in transitions})
    a = Aut(name, events, [e for e in events if e in ctrl])
    idx = {}
    for x in names:
        idx[x] = a.add_state(x in marked, comp=(x,), label=x)
    for s, e, t in transitions:
        assert e not in a.d[idx[s]], f"{name}: nondeterministic at {s} on {e}"
        a.d[idx[s]][e] = idx[t]
    return a


def sync(a, b, name=None):
    """Synchronous product, reachable part; comp concatenates the components."""
    ev = a.events | b.events
    shared = a.events & b.events
    p = Aut(name or f"{a.name}||{b.name}", ev, a.ctrl | b.ctrl)
    idx = {(0, 0): p.add_state(0 in a.marked and 0 in b.marked, comp=a.comp[0] + b.comp[0],
                               label=f"{a.label[0]}|{b.label[0]}")}
    work = deque([(0, 0)])
    while work:
        x, y = work.popleft()
        q = idx[(x, y)]
        for e in sorted(ev):
            if e in shared:
                if e in a.d[x] and e in b.d[y]:
                    nx, ny = a.d[x][e], b.d[y][e]
                else:
                    continue
            elif e in a.events:
                if e not in a.d[x]:
                    continue
                nx, ny = a.d[x][e], y
            else:
                if e not in b.d[y]:
                    continue
                nx, ny = x, b.d[y][e]
            if (nx, ny) not in idx:
                idx[(nx, ny)] = p.add_state(nx in a.marked and ny in b.marked, comp=a.comp[nx] + b.comp[ny],
                                            label=f"{a.label[nx]}|{b.label[ny]}")
                work.append((nx, ny))
            p.d[q][e] = idx[(nx, ny)]
    return p


def sync_all(auts, name=None):
    r = auts[0]
    for a in auts[1:]:
        r = sync(r, a)
    if name:
        r.name = name
    return r


def _restrict(a, keep, name=None):
    """The sub-automaton on the states `keep` (must contain 0), reachable part, renumbered."""
    r = Aut(name or a.name, a.events, a.ctrl)
    idx = {0: r.add_state(0 in a.marked, a.comp[0], a.label[0])}
    work = deque([0])
    while work:
        q = work.popleft()
        for e, t in sorted(a.d[q].items()):
            if t not in keep:
                continue
            if t not in idx:
                idx[t] = r.add_state(t in a.marked, a.comp[t], a.label[t])
                work.append(t)
            r.d[idx[q]][e] = idx[t]
    r.orig = {v: k for k, v in idx.items()}     # new state -> state of a
    return r


def coreachable(a, keep):
    pred = [[] for _ in range(a.n)]
    for q, e, t in a.trans():
        if q in keep and t in keep:
            pred[t].append(q)
    seen = {q for q in a.marked if q in keep}
    work = deque(seen)
    while work:
        t = work.popleft()
        for q in pred[t]:
            if q not in seen:
                seen.add(q)
                work.append(q)
    return seen


def reachable(a, keep):
    if 0 not in keep:
        return set()
    seen = {0}
    work = deque([0])
    while work:
        q = work.popleft()
        for t in a.d[q].values():
            if t in keep and t not in seen:
                seen.add(t)
                work.append(t)
    return seen


def supc(plant, spec, name="S"):
    """Sup C(L_m(plant || spec), plant), as a sub-automaton of plant || spec.

    The product's states keep the plant's components first, so the plant
    state of every supervisor state is comp[:k] with k the number of plant
    components; it is recorded in `plant_state` (an index of `plant`)."""
    k = len(plant.comp[0])
    pidx = {plant.comp[q]: q for q in range(plant.n)}
    ps = sync(plant, spec, name)
    unc = plant.events - plant.ctrl
    good = set(range(ps.n))
    while True:
        changed = False
        for x in list(good):
            g = pidx[ps.comp[x][:k]]
            for u in unc:
                if u in plant.d[g] and (u not in ps.d[x] or ps.d[x][u] not in good):
                    good.discard(x)
                    changed = True
                    break
        trim = reachable(ps, good) & coreachable(ps, good)
        if trim != good:
            good = trim
            changed = True
        if not changed:
            break
    if 0 not in good:
        raise ValueError(f"{name}: the supremal controllable sublanguage is empty")
    s = _restrict(ps, good, name)
    s.ctrl = plant.ctrl & s.events
    s.plant = plant
    s.plant_state = [pidx[s.comp[q][:k]] for q in range(s.n)]
    return s


def local_plant(plants, spec):
    """The plants that share an event with the specification, composed."""
    loc = [p for p in plants if p.events & spec.events]
    return sync_all(loc, "Gloc(" + spec.name + ")")


def local_modular(plants, specs):
    out = []
    for i, e in enumerate(specs):
        g = local_plant(plants, e)
        out.append(supc(g, e, f"S{i}"))
    return out


def closed_loop_equal(plant, controllers, reference, decide):
    """Explore plant || reference || every controller (each over its own
    alphabet) and check, in every reachable situation, that an event is
    possible in the closed loop of the controllers iff it is in the reference
    closed loop. decide(ctrls_states, e) says whether the controllers allow e
    (they never disable an uncontrollable event). Returns (ok, situations)."""
    allc = list(controllers)
    start = (0, 0) + tuple(0 for _ in allc)
    seen = {start}
    work = deque([start])
    ev = sorted(plant.events)
    while work:
        st = work.popleft()
        g, r, cs = st[0], st[1], st[2:]
        for e in ev:
            if e not in plant.d[g]:
                continue
            allowed_ref = e in reference.d[r] if e in reference.events else True
            allowed = decide(cs, e)
            if allowed != allowed_ref:
                return False, (st, e, allowed, allowed_ref)
            if not allowed:
                continue
            # every controller with e in its alphabet must define it (tracking)
            nxt = []
            for k, c in enumerate(allc):
                if e in c.events:
                    if e not in c.d[cs[k]]:
                        return False, (st, e, "controller", c.name)
                    nxt.append(c.d[cs[k]][e])
                else:
                    nxt.append(cs[k])
            nr = reference.d[r][e] if e in reference.events else r
            ns = (plant.d[g][e], nr) + tuple(nxt)
            if ns not in seen:
                seen.add(ns)
                work.append(ns)
    return True, len(seen)


# ---- the plants and specifications (PHE-SCT, notebook/generator_ultrades.ipynb, cell 4) ----

def _ctrl(names):
    """Odd last digit: controllable (the notebook's convention)."""
    return {e for e in names if int(e[-1]) % 2 == 1}


def build_fms():
    def two(name, a, b, pre):
        return dfa(name, [(f"{pre}0", a, f"{pre}1"), (f"{pre}1", b, f"{pre}0")], f"{pre}0", {f"{pre}0"}, _ctrl([a, b]))

    C1 = two("C1", "11", "12", "c1_")
    C2 = two("C2", "21", "22", "c2_")
    Mill = two("Mill", "41", "42", "mi_")
    PD = two("PD", "81", "82", "pd_")
    Lathe = dfa("Lathe", [("la_0", "51", "la_1"), ("la_1", "52", "la_0"),
                          ("la_0", "53", "la_2"), ("la_2", "54", "la_0")], "la_0", {"la_0"}, _ctrl(["51", "53"]))
    C3 = dfa("C3", [("c3_0", "71", "c3_1"), ("c3_1", "72", "c3_0"),
                    ("c3_0", "73", "c3_2"), ("c3_2", "74", "c3_0")], "c3_0", {"c3_0"}, _ctrl(["71", "73"]))
    Robot = dfa("Robot", [("r0", "31", "r1"), ("r1", "32", "r0"), ("r0", "33", "r2"), ("r2", "34", "r0"),
                          ("r0", "35", "r3"), ("r3", "36", "r0"), ("r0", "37", "r4"), ("r4", "38", "r0"),
                          ("r0", "39", "r5"), ("r5", "30", "r0")], "r0", {"r0"},
                _ctrl(["31", "33", "35", "37", "39"]))
    AM = dfa("AM", [("a0", "61", "a1"), ("a1", "63", "a2"), ("a2", "64", "a0"),
                    ("a1", "65", "a3"), ("a3", "66", "a0")], "a0", {"a0"}, _ctrl(["61", "63", "65"]))
    plants = [C1, C2, Mill, Lathe, Robot, AM, C3, PD]

    def buf(name, a, b):
        return dfa(name, [(f"{name}_0", a, f"{name}_1"), (f"{name}_1", b, f"{name}_0")],
                   f"{name}_0", {f"{name}_0"}, _ctrl([a, b]))

    E1 = buf("E1", "12", "31")
    E2 = buf("E2", "22", "33")
    E3 = dfa("E3", [("E3_0", "32", "E3_1"), ("E3_1", "41", "E3_0"),
                    ("E3_0", "42", "E3_2"), ("E3_2", "35", "E3_0")], "E3_0", {"E3_0"}, _ctrl(["41", "35"]))
    E4 = dfa("E4", [("E4_0", "34", "E4_1"), ("E4_1", "51", "E4_0"), ("E4_1", "53", "E4_0"),
                    ("E4_0", "52", "E4_2"), ("E4_2", "37", "E4_0"),
                    ("E4_0", "54", "E4_3"), ("E4_3", "39", "E4_0")], "E4_0", {"E4_0"},
             _ctrl(["51", "53", "37", "39"]))
    E5 = buf("E5", "36", "61")
    E6 = buf("E6", "38", "63")
    E7 = dfa("E7", [("E7_0", "30", "E7_1"), ("E7_1", "71", "E7_0"),
                    ("E7_0", "74", "E7_2"), ("E7_2", "65", "E7_0")], "E7_0", {"E7_0"}, _ctrl(["71", "65"]))
    E8 = dfa("E8", [("E8_0", "72", "E8_1"), ("E8_1", "81", "E8_0"),
                    ("E8_0", "82", "E8_2"), ("E8_2", "73", "E8_0")], "E8_0", {"E8_0"}, _ctrl(["81", "73"]))
    E78 = sync(E7, E8, "E78")
    specs = [E1, E2, E3, E4, E5, E6, E78]
    names = {"1": "C1", "2": "C2", "3": "Robot", "4": "Mill", "5": "Lathe", "6": "AM", "7": "C3", "8": "PD"}
    return plants, specs, (lambda e: names[e[0]])


def build_cluster_tool(nc):
    plants, chamber, buffer = [], [], []
    for i in range(1, nc + 1):
        e = {k: f"{i}{k}" for k in range(1, 9)}
        r = [f"R{i}_{j}" for j in range(4)]
        if i != nc:
            R = dfa(f"R{i}", [(r[0], e[1], r[1]), (r[1], e[2], r[0]), (r[0], e[3], r[2]), (r[2], e[4], r[0]),
                              (r[0], e[5], r[3]), (r[3], e[6], r[0])], r[0], {r[0]}, _ctrl(e.values()))
        else:
            R = dfa(f"R{i}", [(r[0], e[1], r[1]), (r[1], e[2], r[0]),
                              (r[0], e[5], r[2]), (r[2], e[4], r[0])], r[0], {r[0]}, _ctrl(e.values()))
        c = [f"C{i}_{j}" for j in range(2)]
        C = dfa(f"C{i}", [(c[0], e[7], c[1]), (c[1], e[8], c[0])], c[0], {c[0]}, _ctrl(e.values()))
        q = [f"E{i}_{j}" for j in range(3)]
        E = dfa(f"E{i}", [(q[0], e[2], q[1]), (q[1], e[7], q[0]), (q[0], e[8], q[2]), (q[2], e[5], q[0])],
                q[0], {q[0]}, _ctrl(e.values()))
        plants += [R, C]
        chamber.append(E)
    for i in range(1, nc):
        q = [f"E{i}{i + 1}_{j}" for j in range(3)]
        ev = [f"{i}6", f"{i + 1}1", f"{i + 1}4", f"{i}3"]
        buffer.append(dfa(f"E{i}_{i + 1}", [(q[0], ev[0], q[1]), (q[1], ev[1], q[0]),
                                            (q[0], ev[2], q[2]), (q[2], ev[3], q[0])],
                          q[0], {q[0]}, _ctrl(ev)))
    rest = buffer[0]
    for E in buffer[1:] + chamber[1:]:
        rest = sync(rest, E)
    rest.name = "Erest"
    specs = [chamber[0], rest]
    return plants, specs, (lambda e: f"cluster{e[0]}")


def build(problem):
    if problem == "fms":
        return build_fms()
    if problem.startswith("cluster_tool_"):
        return build_cluster_tool(int(problem.rsplit("_", 1)[1]))
    raise ValueError(problem)


# ---- the check ----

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
