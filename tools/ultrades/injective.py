"""injective.py — the filter on the controllers of UltraDES: every event injective.

The method of PHE-SCT updates an encrypted state only
by MOVING its cells, which needs every event of a controller to be injective:
no two states go to the same state with the same event; then a
completion makes every event a permutation. (Reversing the
transitions is not enough: here an event may make a chain of two or
more transitions that is not a cycle. The engine pairs the states only entered with those only left; see
the comment above struct Moves in des_split.h.) The local
modular supervisors S_j of UltraDES satisfy it (each event labels at most one
transition of each plant component and specification); the localized
controllers do not always, since the localization MERGES states of S_j.

This filter does not change UltraDES nor what it computed: it takes a
localized controller L of UltraDES and the local modular supervisor S_j it
was made from (also UltraDES), reads which states of S_j each state of L
groups (the synchronous product of S_j and L), and SPLITS those groups (never
merges) until, for every event,
  - forward: all states of a group with the event go to one group (L stays
    deterministic), and
  - backward: all states of a group entered by the event are entered from one
    group (the event is injective).
It ends at worst at S_j itself, which satisfies both. A finer partition of a
control cover is a control cover, so the result is still a localized
controller of S_j for the same agent; localize.py checks it again in UltraDES
(the closed loop against the monolithic supervisor) before writing it.

The alphabet follows the rule of UltraDES: the agent's events and the events
with a transition between two different states; an event whose transitions
all stay in their group is dropped (it would only loop).
"""


def _tab(a):
    tr = {}
    for t in a.Transitions:
        tr[(str(t.Origin), str(t.Trigger))] = (str(t.Destination), t.Trigger)
    return tr


def classes(S, L):
    """The state of L that each state of S is grouped in, or None if L is not a quotient of S."""
    trS, trL = _tab(S), _tab(L)
    aL = {str(e) for e in L.Events}
    cls = {str(S.InitialState): str(L.InitialState)}
    stack = [str(S.InitialState)]
    while stack:
        s = stack.pop()
        for (p, e), (q, _) in trS.items():
            if p != s:
                continue
            l = cls[s]
            if e in aL:
                if (l, e) not in trL:
                    return None
                l2 = trL[(l, e)][0]
            else:
                l2 = l
            if q in cls:
                if cls[q] != l2:
                    return None
            else:
                cls[q] = l2
                stack.append(q)
    return cls


def refine(S, cls, seed=None):
    """Split the groups of cls until every event is deterministic and injective between groups.

    A group in conflict for an event (its states go to, or come from, several
    groups) is split by those groups; one part keeps the group and the states
    without the event. Which conflict is taken first, and which part keeps
    the group, change the result (all of them valid): seed None takes the
    events in order and keeps the part of the first state; a seed draws both.
    """
    import random
    from collections import deque
    trS = _tab(S)
    names = sorted(set(cls.values()))
    part = {s: names.index(c) for s, c in cls.items()}
    members = {}
    for st, g in part.items():
        members.setdefault(g, set()).add(st)
    out, inn = {}, {}                               # state -> [(event, state)]
    for (p, e), (q, _) in trS.items():
        if p in part and q in part:
            out.setdefault(p, []).append((e, q))
            inn.setdefault(q, []).append((e, p))
    rank = {e: i for i, e in enumerate(sorted({e for (_, e) in trS}))}
    rng = random.Random(seed)
    if seed is not None:
        ev = list(rank)
        rng.shuffle(ev)
        rank = {e: i for i, e in enumerate(ev)}
    nxt = len(names)
    work, queued = deque(sorted(members)), set(members)
    while work:
        X = work.popleft()
        queued.discard(X)
        if X not in members:
            continue
        groups = {}                                 # (event, direction) -> {group: [states]}
        for st in sorted(members[X]):
            for d, rel in ((0, out), (1, inn)):
                for e, t in rel.get(st, ()):
                    groups.setdefault((rank[e], d), {}).setdefault(part[t], []).append(st)
        bad = [k for k, g in groups.items() if len(g) > 1]
        if not bad:
            continue
        parts = list(groups[min(bad)].values())    # in the order of the states
        if seed is not None:
            rng.shuffle(parts)
        touched = {X}
        for g in parts[1:]:
            for st in g:
                part[st] = nxt
                members[X].discard(st)
                members.setdefault(nxt, set()).add(st)
                for _, t in out.get(st, ()) + inn.get(st, ()):
                    touched.add(part[t])
            touched.add(nxt)
            nxt += 1
        for g in touched:
            if g not in queued and g in members:
                work.append(g)
                queued.add(g)
    return part


def injective_controller(S, L, agent_events, tries=60):
    """The filtered controller (an UltraDES automaton), and the partition of the states of S."""
    from ultrades.automata import dfa, state
    cls = classes(S, L)
    if cls is None:
        return None, None
    part = None
    if S.Size > 5000:                               # a large S_j: a few draws only (each takes long)
        tries = min(tries, 5)
    for seed in [None] + list(range(tries)):        # the fewest states over seeded draws (reproducible)
        p = refine(S, cls, seed)
        if part is None or len(set(p.values())) < len(set(part.values())):
            part = p
    init = part[str(S.InitialState)]
    order = [init] + sorted(set(part.values()) - {init})
    num = {g: i for i, g in enumerate(order)}
    marked = {num[part[str(s)]] for s in S.States if str(s) in part and s.IsMarked}
    st = {i: state(str(i), i in marked) for i in range(len(order))}
    trans = {}
    for t in S.Transitions:
        o, d = str(t.Origin), str(t.Destination)
        if o in part and d in part:
            trans[(num[part[o]], str(t.Trigger))] = (t.Trigger, num[part[d]])
    keep = {e for (a, e), (_, b) in trans.items() if a != b} | set(agent_events)
    triples = [(st[a], ev, st[b]) for (a, e), (ev, b) in sorted(trans.items()) if e in keep]
    out = dfa(triples, st[0], f'INJ({L.Name})')
    # the two properties, checked on the result
    seen_f, seen_b = {}, {}
    for (a, e), (_, b) in trans.items():
        if e not in keep:
            continue
        assert seen_f.setdefault((a, e), b) == b
        assert seen_b.setdefault((b, e), a) == a, f'{L.Name}: {e} not injective'
    return out, part


def closed_loop_check(plants, S, ctrls):
    """The closed loop of a local module, explored state by state: the plant
    components that share events with S, and the controllers of S as the
    engine runs them (a controllable event allowed iff every controller that
    decides it defines it; an event of a controller's alphabet that occurs
    must be defined there, so that the controller tracks it). It must allow
    exactly what S allows, in every reachable state. Returns (ok, states, message).

    ctrls: [(automaton, events it decides)].
    """
    from collections import deque
    sE = {str(e) for e in S.Events}
    pl = [p for p in plants if {str(e) for e in p.Events} & sE]
    tS = _tab(S)
    tp = [(_tab(p), {str(e) for e in p.Events}) for p in pl]
    tc = [(_tab(c), {str(e) for e in c.Events}, set(o)) for c, o in ctrls]
    events = sorted(sE | set().union(*[a for _, a in tp]))
    start = (str(S.InitialState), tuple(str(p.InitialState) for p in pl), tuple(str(c.InitialState) for c, _ in ctrls))
    seen, todo = {start}, deque([start])
    while todo:
        s, g, q = todo.popleft()
        for e in events:
            if any(e in a and (g[i], e) not in t for i, (t, a) in enumerate(tp)):
                continue                                   # the plant cannot
            allowed = all((q[k], e) in t for k, (t, a, o) in enumerate(tc) if e in o)
            sup = (s, e) in tS
            if allowed != sup:
                return False, len(seen), f'{e} at {s}: controllers {allowed}, S {sup}'
            if not sup:
                continue
            for k, (t, a, o) in enumerate(tc):
                if e in a and (q[k], e) not in t:
                    return False, len(seen), f'{e} occurs at {s} and controller {k} does not define it'
            nxt = (tS[(s, e)][0],
                   tuple(t[(g[i], e)][0] if e in a else g[i] for i, (t, a) in enumerate(tp)),
                   tuple(t[(q[k], e)][0] if e in a else q[k] for k, (t, a, o) in enumerate(tc)))
            if nxt not in seen:
                seen.add(nxt)
                todo.append(nxt)
    return True, len(seen), ''
