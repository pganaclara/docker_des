#!/usr/bin/env python3
"""localize.py — the localized local modular supervisors, made by UltraDES.

    tools/ultrades/run.sh                       (sets up .NET and UltraDES, then runs this)
    python3 tools/ultrades/localize.py [problem ...] [--budget 100000]

For each problem of the UltraDES notebook of PHE-SCT (models.py, copied from
it): cluster_tool_2, cluster_tool_3 and fms by default.

 1. UltraDES synthesizes the local modular supervisors and LOCALIZES them:
    DeterministicFiniteAutomaton.LocalModularLocalizedSupervisor(plants,
    specifications, budget), with Multicore off, so that the result is the
    same at every run. It gives one localized controller per local modular
    supervisor S_j and per component (agent) of the plant whose controllable
    events S_j disables: LOC(S_j, agent). budget bounds the search of the
    reduction (with 0 or -1 nothing is reduced).
 2. The filter (injective.py) splits the states of each controller, never
    merging, until every event is injective, as the method of PHE-SCT needs
    (an event only moves the cells). It reads the groups from the product of
    the controller with its local modular supervisor S_j (UltraDES) and ends,
    at worst, at S_j itself.
 3. UltraDES checks the filtered controllers. With G the composition of the plants and S
    the monolithic supervisor (UltraDES):
      (a) minimize(G || LOC_1 || ... || LOC_k) is isomorphic to minimize(S): the
          controllers, each blocking whatever it does not define, give the
          monolithic closed loop (marked and generated languages);
      (b) the same with every controller made to decide only its agent's
          controllable events (the others of its alphabet get self-loops where
          it does not define them): the decisions the engine takes from each
          controller give the same closed loop.
    (a) and (b) together mean that, in the closed loop, every controller
    defines every event of its alphabet that occurs (it tracks the plant), and
    that each controllable event is allowed iff every controller of its agent
    that has it allows it: what the encrypted engine needs.
 4. Writes engine/supervisor_loc_<problem>.h: the controllers in the SupDesc
    format of the headers, the events each decides (its agent's controllable
    events in its alphabet), its agent, and the components of the plant.

Requires .NET 8 and UltraDES-Python 0.0.6 (tools/ultrades/run.sh installs them).
"""
import argparse
import os
import re
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ENGINE = os.path.join(HERE, '..', '..', 'engine')
sys.path.insert(0, HERE)

from ultrades.automata import (DeterministicFiniteAutomaton, isomorphism, minimize, monolithic_supervisor,  # noqa: E402
                               parallel_composition, local_modular_supervisors)
from System.Collections.Generic import List  # noqa: E402
from models import PROBLEMS  # noqa: E402
from injective import injective_controller, closed_loop_check  # noqa: E402

UD_VERSION = 'UltraDES-Python 0.0.6'


def header_events(problem):
    txt = open(os.path.join(ENGINE, f'supervisor_data_{problem}.h')).read()
    names = re.findall(r'static const char EV_\d+\[\] PROGMEM = "([^"]+)";', txt)
    lm = [int(x) for x in re.findall(r'// S\d+\s+—\s+(\d+) states', txt.split('Local modular REDUCED')[0])]
    return names, lm


def tables(a, names):
    """States (initial first, then by name), transitions per event, alphabet."""
    init = str(a.InitialState)
    sts = sorted({str(s) for s in a.States} - {init})
    order = [init] + sts
    idx = {s: i for i, s in enumerate(order)}
    tr = {}
    for t in a.Transitions:
        tr.setdefault(str(t.Trigger), []).append((idx[str(t.Origin)], idx[str(t.Destination)]))
    for e in tr:
        tr[e].sort()
    alpha = {str(e) for e in a.Events}
    return len(order), tr, alpha


def owner_only(loc, owned, events):
    """A copy of loc in which every event of its alphabet that it does not
    decide is defined everywhere (a self-loop where loc does not define it)."""
    from ultrades.automata import dfa
    trans = [(t.Origin, t.Trigger, t.Destination) for t in loc.Transitions]
    defined = {(str(t.Origin), str(t.Trigger)) for t in loc.Transitions}
    for s in loc.States:
        for e in loc.Events:
            if str(e) not in owned and (str(s), str(e)) not in defined:
                trans.append((s, e, s))
    return dfa(trans, loc.InitialState, str(loc.Name) + '_owner')


def converging(a):
    """Number of (event, state) entered from two or more states: 0 iff every event is injective."""
    into = {}
    for t in a.Transitions:
        into.setdefault((str(t.Trigger), str(t.Destination)), set()).add(str(t.Origin))
    return sum(1 for v in into.values() if len(v) > 1)


def compose(auts):
    r = auts[0]
    for a in auts[1:]:
        r = parallel_composition(r, a)
    return r


def run(problem, budget, out=ENGINE, local_only=False):
    DeterministicFiniteAutomaton.Multicore = False
    plants, specs, groups, seq = PROBLEMS[problem]()
    names, hdr_lm = header_events(problem)
    t0 = time.time()
    lm = [s for g in groups for s in local_modular_supervisors(plants, g)]
    assert [s.Size for s in lm] == hdr_lm[:len(lm)], f'local modular sizes differ from the header: {[s.Size for s in lm]}'
    P = List[DeterministicFiniteAutomaton](); [P.Add(x) for x in plants]
    E = List[DeterministicFiniteAutomaton](); [E.Add(x) for x in specs]
    locs = list(DeterministicFiniteAutomaton.LocalModularLocalizedSupervisor(P, E, budget))
    t_loc = time.time() - t0
    comp = {str(p.Name): {str(e) for e in p.Events} for p in plants}
    ctrl = {str(e) for p in plants for e in p.Events if e.IsControllable}
    # 2. the filter: every event of every controller injective (injective.py)
    t2 = time.time()
    sup = {str(s.Name): s for s in lm}
    info, raw = [], []
    for l in locs:
        agent = re.search(r'\((\w+)\)\)?\s*$', str(l.Name)).group(1)
        S = sup[re.match(r'LOC\((.*), \(\w+\)\)$', str(l.Name)).group(1)]
        inj, _ = injective_controller(S, l, comp[agent])
        assert inj is not None, f'{l.Name} is not a quotient of {S.Name}'
        alpha = {str(e) for e in inj.Events}
        owned = sorted(comp[agent] & ctrl & alpha, key=names.index)
        info.append((inj, agent, owned))
        raw.append((str(l.Name), l.Size, converging(l), inj.Size, S.Size))
    t_inj = time.time() - t2
    # 3. the checks, on the filtered controllers. Per local module (always): the closed loop of
    # its plants and controllers, explored state by state, allows exactly what S_j allows;
    # with the local modular supervisors nonconflicting (UltraDES checks it in the localization)
    # this is the monolithic closed loop. Globally, in UltraDES (when the compositions fit):
    t1 = time.time()
    by_sup = {}
    for (inj, agent, owned), (lname, *_rest) in zip(info, raw):
        by_sup.setdefault(re.match(r'LOC\((.*), \(\w+\)\)$', lname).group(1), []).append((inj, owned))
    check_m = []
    for sname, ctrls in by_sup.items():
        ok, n, msg = closed_loop_check(list(plants), sup[sname], ctrls)
        assert ok, f'{problem}: module {sname}: {msg}'
        check_m.append((sname, n))
    mono = monolithic_supervisor(plants, specs)
    check_a = check_b = None
    if not local_only:
        G = compose(list(plants))
        ref = minimize(mono)
        check_a = bool(isomorphism(minimize(compose([G] + [l for l, _, _ in info])), ref))
        check_b = bool(isomorphism(minimize(compose([G] + [owner_only(l, set(o), None) for l, _, o in info])), ref))
        assert check_a and check_b, f'{problem}: the closed loop differs from the monolithic one (a={check_a}, b={check_b})'
    t_chk = time.time() - t1
    report = dict(problem=problem, budget=budget, lmod=[s.Size for s in lm], mono=mono.Size, check_a=check_a,
                  check_b=check_b, check_m=check_m, t_loc=t_loc, t_chk=t_chk, t_inj=t_inj, raw=raw, plants=plants,
                  locs=[(str(l.Name), a, o, l.Size, len(list(l.Transitions))) for l, a, o in info])
    write_header(problem, names, info, plants, out, report)
    return report


def write_header(problem, names, info, plants, out, rep):
    agents = []
    for l, a, o in sorted(info, key=lambda x: min((names.index(e) for e in x[2]), default=99)):
        if a not in agents:
            agents.append(a)
    L = []
    w = L.append
    w(f'// supervisor_loc_{problem}.h')
    w('// Generated by tools/ultrades/localize.py with ' + UD_VERSION + ' — DO NOT EDIT BY HAND.')
    w('//')
    w(f'// The localized local modular supervisors of {problem}, made by UltraDES:')
    w(f'// LocalModularLocalizedSupervisor(plants, specifications, {rep["budget"]}), Multicore off.')
    w('// One controller per local modular supervisor and agent (component of the plant);')
    w("// each decides its agent's controllable events in its alphabet.")
    w('// Then filtered (tools/ultrades/injective.py): the states of each controller split, never merged,')
    w('// until every event is injective, so that an event only moves the cells (no homomorphic sum).')
    w('// UltraDES (states, converging (event, state) pairs) -> filtered states, of S_j:')
    for name, n, c, ni, ns in rep['raw']:
        w(f'//   {name}: {n} states, {c} converging -> {ni} (S_j {ns})')
    w(f'// Local modular supervisors: {rep["lmod"]} states; monolithic: {rep["mono"]} states.')
    w('// Checked per local module S_j: the closed loop of its plants and its filtered controllers, explored')
    w('// state by state (each controllable event allowed iff all controllers deciding it define it), allows')
    w('// exactly what S_j allows: ' + ', '.join(f'{n} states' for _, n in rep['check_m']) + '.')
    if rep['check_a'] is not None:
        w('// Checked in UltraDES: minimize(G || controllers) is isomorphic to minimize(monolithic),')
        w("// with every controller blocking what it does not define, and with each deciding only its agent's events.")
    else:
        w('// (The global check in UltraDES was not run: the compositions do not fit in memory.)')
    w('// Included by engine/des_split.h after supervisor_data_<problem>.h.')
    w('#pragma once')
    w('')
    w(f'#define LOC_COUNT {len(info)}')
    w(f'#define LOC_AGENT_COUNT {len(agents)}')
    w('#define LOC_MULTI 1                    // LOC_DECIDES: a mask of events per controller')
    w('static const char* const LOC_AGENT_NAMES[] = {' + ', '.join(f'"{a}"' for a in agents) + '};')
    w('')
    for k, (l, agent, owned) in enumerate(info):
        n, tr, alpha = tables(l, names)
        w(f'// {l.Name}: agent {agent}, decides {owned}, {n} states, {sum(len(v) for v in tr.values())} transitions, alphabet {sorted(alpha, key=names.index)}')
        w(f'static const int8_t loc{k}_init[] PROGMEM = {{' + ', '.join('1' if q == 0 else '0' for q in range(n)) + '};')
        en = []
        for e in names:
            dom = {a for a, b in tr.get(e, [])}
            for q in range(n):
                en.append('1' if (e not in alpha or q in dom) else '0')
        w(f'static const int8_t loc{k}_enable[] PROGMEM = {{' + ', '.join(en) + '};')
        w(f'static const uint16_t loc{k}_tcnt[] PROGMEM = {{' + ', '.join(str(len(tr.get(e, []))) for e in names) + '};')
        pairs = [str(x) for e in names for ab in tr.get(e, []) for x in ab]
        w(f'static const int16_t loc{k}_trans[] PROGMEM = {{' + (', '.join(pairs) if pairs else '0') + '};')
        w(f'static const char LOC_{k}_NAME[] PROGMEM = "L{agent}{k}";')
        w('')
    for k, p in enumerate(plants):
        n, tr, alpha = tables(p, names)
        w(f'// plant component {p.Name}: {n} states, alphabet {sorted(alpha, key=names.index)}')
        w(f'static const int8_t pl{k}_init[] PROGMEM = {{' + ', '.join('1' if q == 0 else '0' for q in range(n)) + '};')
        en = []
        for e in names:
            dom = {a for a, b in tr.get(e, [])}
            for q in range(n):
                en.append('1' if (e not in alpha or q in dom) else '0')
        w(f'static const int8_t pl{k}_enable[] PROGMEM = {{' + ', '.join(en) + '};')
        w(f'static const uint16_t pl{k}_tcnt[] PROGMEM = {{' + ', '.join(str(len(tr.get(e, []))) for e in names) + '};')
        pairs = [str(x) for e in names for ab in tr.get(e, []) for x in ab]
        w(f'static const int16_t pl{k}_trans[] PROGMEM = {{' + ', '.join(pairs) + '};')
        w(f'static const char PL_{k}_NAME[] PROGMEM = "{p.Name}";')
    w(f'#define PLANT_COUNT {len(plants)}')
    w('static const SupDesc PLANT_SUPS[] = {')
    for k, p in enumerate(plants):
        w(f'    {{ PL_{k}_NAME, {p.Size}, pl{k}_init, pl{k}_enable, pl{k}_tcnt, pl{k}_trans }},')
    w('};')
    w('')
    w('static const SupDesc LOC_SUPS[] = {')
    for k, (l, a, o) in enumerate(info):
        w(f'    {{ LOC_{k}_NAME, {l.Size}, loc{k}_init, loc{k}_enable, loc{k}_tcnt, loc{k}_trans }},')
    w('};')
    w('// The events each controller decides (bit = index into EVENT_NAMES) and its agent.')
    w('static const uint64_t LOC_DECIDES[] = {' + ', '.join(
        '0x%016xULL' % sum(1 << names.index(e) for e in o) for l, a, o in info) + '};')
    w('static const uint8_t LOC_AGENT[] = {' + ', '.join(str(agents.index(a)) for l, a, o in info) + '};')
    w('// Unused with LOC_MULTI (kept for the engine\'s single-event form).')
    w('static const uint8_t LOC_EVENT[] = {' + ', '.join('0' for _ in info) + '};')
    with open(os.path.join(out, f'supervisor_loc_{problem}.h'), 'w') as f:
        f.write('\n'.join(L) + '\n')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('problems', nargs='*', default=['cluster_tool_2', 'cluster_tool_3', 'fms'])
    ap.add_argument('--budget', type=int, default=100000)
    ap.add_argument('--local-only', action='store_true',
                    help='only the checks per local module (the global compositions of UltraDES do not fit in memory)')
    a = ap.parse_args()
    for p in a.problems:
        r = run(p, a.budget, local_only=a.local_only)
        tot = sum(x[3] for x in r['locs'])
        print(f'== {p}: {len(r["locs"])} controllers, {tot} states (local modular {sum(r["lmod"])}, monolithic {r["mono"]});'
              f' localized in {r["t_loc"]:.1f} s; checks per module {r["check_m"]}, UltraDES (a) {r["check_a"]},'
              f' (b) {r["check_b"]} in {r["t_chk"]:.1f} s')
        print(f'   filter (every event injective) in {r["t_inj"]:.1f} s; UltraDES -> filtered:')
        for name, n, c, ni, ns in r['raw']:
            print(f'   {name:45s} {n:>5} states ({c} converging) -> {ni:>5} (S_j {ns})')
        for name, agent, owned, n, nt in r['locs']:
            print(f'   {name:45s} {agent:6s} {n:>4} states {nt:>4} transitions  decides {" ".join(owned)}')


if __name__ == '__main__':
    main()
