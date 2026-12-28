"""des.py — a small discrete-event-system toolkit, standard library only.

Enough of supervisory control theory to rebuild the supervisors of the
UltraDES notebook (PHE-SCT/notebook/generator_ultrades.ipynb) without .NET,
to check the localized controllers that UltraDES makes (check.py):

  Aut                     a deterministic automaton over named events
  sync(a, b)              the synchronous product (reachable part)
  supc(G, E)              the supremal controllable and nonblocking
                          sub-automaton of G || E (Wonham's fixpoint)
  local_modular(P, E)     one supervisor per specification, over its local plant
  closed_loop_equal(...)  the closed loop of a plant with several controllers
                          against a reference, state by state

States are integers 0..n-1 and state 0 is always the initial one. A state of
a product remembers its components in `comp`, so that the plant part of a
supervisor's state is known.
"""

from __future__ import annotations

from collections import deque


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
