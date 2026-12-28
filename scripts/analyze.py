#!/usr/bin/env python3
"""What a reader of a node or an observer of the network learns.

    python3 scripts/analyze.py reads results/<group>/                        runs made with DES_DUMP=1
    python3 scripts/analyze.py timing results/<group>/ [scenario-substring ...]
    python3 scripts/analyze.py exposure                                      from the headers, no run needed

reads: what two reads of a supervisor node's memory can relate.

With DES_DUMP=1 every supervisor node prints, after every step, a fingerprint
of each of its cells (the first 4 bytes of their SHA-256): what a reader of its
memory between two steps finds. For two reads d steps apart this script counts
the cells of the later read that are also in the earlier one. When the cells
only move (the protocol of the two boards), every cell of the second read is
in the first, and the reader learns the permutation between them, and with it
the state if it knew the state at the first read. With re-randomization
(DES_RERAND=1) no cell is shared.

That compares ciphertexts only. The [reader] lines are the test against a reader
of the WHOLE memory: it takes the cells, the stock of encryptions of zero and
the key z that makes the next ones, knows every later event, and foresees the
cells of the later steps. The second table gives the share of the cells it
foresees at the read's own step (+0) and at the next ones; "-" where it had
already lost them all and read again.

Writes linkability.md in the directory and prints it.

timing: what the timing of the rows tells an observer of the network about the event.

Every frame is 1400 bytes and encrypted, and every node sends the same number
of rows at every step (unless DES_CHANGED_ROWS=1), so what an observer of the
network sees of a step is when each node's rows leave it. The plant prints, at
every step, the time from STEP to the first and to the last row of each node
([timing] lines). This script groups the steps by event and, for every node,
compares the mean time of its last row across events: the spread (largest
minus smallest mean) against the spread within an event (pooled standard
deviation). A spread well above the noise means the timing tells events apart.

Writes timing.md in the directory and prints it.

exposure: what one read of a supervisor node's memory exposes, from the tables.

For each problem (the cluster tools with 2 to 5 clusters, FMS) and deployment
(the monolithic supervisor on one node, as on the two boards; the local modular
supervisors; the localized controllers in blocks of agents; one node per plant
component, holding its plant, encrypted, and its controllers), and every node:
  - the share of the supervisor's tables it holds (states and transitions);
  - the share of the events it learns (its alphabet: with local events it is
    told only those), and the share of the steps of the header's trace in
    which it learns the event;
  - the controllable events whose decision it computes.
A read of the node's memory gives at most its tables and, from the next event
key, the events of its alphabet that come after the read.

Prints the report.
"""
import os
import re
import statistics
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ENGINE = os.path.join(HERE, '..', 'engine')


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


def reads(d):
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
    rd = {}
    for run in sorted(os.listdir(d)):
        path = os.path.join(d, run)
        if not os.path.isdir(path):
            continue
        scen = re.sub(r'^\d{8}-\d{6}-', '', run)
        for name in sorted(os.listdir(path)):
            m = re.fullmatch(r'node(\d+)\.log', name)
            if not m:
                continue
            for line in open(os.path.join(path, name), encoding='utf-8', errors='replace'):
                if line.startswith('[reader] '):
                    t, k, same, n = map(int, line.split()[1:5])
                    a = rd.setdefault((scen, int(m.group(1)), n), {}).setdefault(k - t, [0, 0])
                    a[0] += same; a[1] += n
    if rd:
        show = (0, 1, 2, 3, 5, 9)
        L += ['', '| scenario | node | cells | ' + ' | '.join(f'foreseen at +{g}' for g in show) + ' |', '|---' * (3 + len(show)) + '|']
        for (scen, j, n), g in sorted(rd.items()):
            L.append(f'| {scen} | {j} | {n} | ' + ' | '.join(
                f'{100 * g[x][0] / g[x][1]:.1f} %' if x in g else '-' for x in show) + ' |')
    text = '\n'.join(L) + '\n'
    open(os.path.join(d, 'linkability.md'), 'w').write(text)
    print(text)


def rows_of(log):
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


def timing(d, filt):
    acc = {}                                     # scenario -> node -> event -> [last]
    counts = {}
    for run in sorted(os.listdir(d)):
        p = os.path.join(d, run, 'node0.log')
        if not os.path.exists(p):
            continue
        scen = re.sub(r'^\d{8}-\d{6}-', '', run)
        if filt and not any(f in scen for f in filt):
            continue
        for ev, nodes in rows_of(p):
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


def data(problem):
    t = open(os.path.join(ENGINE, f'supervisor_data_{problem}.h')).read()
    names = re.findall(r'static const char EV_\d+\[\] PROGMEM = "([^"]+)";', t)
    seq = [int(x) for x in re.search(r'SIM_SEQ\[\] PROGMEM = \{([^}]*)\}', t).group(1).replace('\n', ' ').split(',') if x.strip()]
    return t, names, [names[i] for i in seq]


def factors_from_data(t, names, prefix, label):
    """(name, states, transitions, alphabet) of the SupDesc tables with the given array prefix."""
    out = []
    for m in re.finditer(rf'static const uint16_t {prefix}(\d+)_tcnt\[\] PROGMEM = \{{([^}}]*)\}}', t):
        k = int(m.group(1))
        cnt = [int(x) for x in m.group(2).replace('\n', ' ').split(',') if x.strip()]
        en = re.search(rf'{prefix}{k}_enable\[\] PROGMEM = \{{([^}}]*)\}}', t).group(1)
        en = [int(x) for x in en.replace('\n', ' ').split(',') if x.strip()]
        n = len(en) // len(names)
        alpha = {names[e] for e in range(len(names)) if cnt[e] > 0}
        out.append((f'{label}{k}', n, sum(cnt), alpha))
    return out


def mono(t, names):
    m = re.search(r'static const uint16_t mono_tcnt\[\] PROGMEM = \{([^}]*)\}', t)
    if not m:
        return None
    cnt = [int(x) for x in m.group(1).replace('\n', ' ').split(',') if x.strip()]
    en = re.search(r'mono_enable\[\] PROGMEM = \{([^}]*)\}', t).group(1)
    n = len([x for x in en.replace('\n', ' ').split(',') if x.strip()]) // len(names)
    return [('Mono', n, sum(cnt), {names[e] for e in range(len(names)) if cnt[e] > 0})]


def locs(problem, names):
    """The UltraDES controllers of the LOC header: (name, states, transitions, alphabet, agent, decides)."""
    t = open(os.path.join(ENGINE, f'supervisor_loc_{problem}.h')).read()
    out = []
    for m in re.finditer(r"// (?:INJ\()?(LOC\(.*?\))\)?: agent (\w+), decides \[([^\]]*)\], (\d+) states, (\d+) transitions, alphabet \[([^\]]*)\]", t):
        dec = re.findall(r"'([^']+)'", m.group(3))
        alpha = set(re.findall(r"'([^']+)'", m.group(6)))
        out.append((m.group(1), int(m.group(4)), int(m.group(5)), alpha, m.group(2), dec))
    agents = re.search(r'LOC_AGENT_NAMES\[\] = \{([^}]*)\}', t).group(1)
    agents = re.findall(r'"([^"]+)"', agents)
    plants = []
    for m in re.finditer(r"// plant component (\w+): (\d+) states, alphabet \[([^\]]*)\]", t):
        k = len(plants)
        cnt = re.search(rf'pl{k}_tcnt\[\] PROGMEM = \{{([^}}]*)\}}', t).group(1)
        tr = sum(int(x) for x in cnt.replace('\n', ' ').split(',') if x.strip())
        plants.append((m.group(1), int(m.group(2)), tr, set(re.findall(r"'([^']+)'", m.group(3)))))
    return out, agents, plants


def report(problem, label, nodes, names, trace, total_states, total_trans, ctrl_of):
    """held: tables of the supervisor (counted in the shares) and plant components ('plant' in h[0])."""
    L = []
    for j, held in nodes:
        sup = [h for h in held if not h[0].startswith('plant ')]
        st = sum(h[1] for h in sup)
        tr = sum(h[2] for h in sup)
        alpha = set().union(*[h[3] for h in held])
        told = sum(1 for e in trace if e in alpha)
        dec = sorted({c for h in held for c in ctrl_of(h)}, key=lambda e: names.index(e))
        L.append(f'| {problem} | {label} | {j} | {" ".join(re.sub(r"LOC\(Sup\((.*)\), \((\w+)\)\)", r"LOC(\1; \2)", h[0]).replace("||", "‖") for h in held)} | {st} ({100 * st / total_states:.0f} %) | '
                 f'{tr} ({100 * tr / total_trans:.0f} %) | {len(alpha)} of {len(names)} | {told} of {len(trace)} | {" ".join(dec)} |')
    return L


def exposure():
    L = ['| problem | deployment | node | holds | states (share) | transitions (share) | events of its alphabet | steps of the trace it is told | decisions it computes |',
         '|---|---|---|---|---|---|---|---|---|']
    scen = {'cluster_tool_2': 2, 'cluster_tool_3': 3, 'cluster_tool_4': 4, 'cluster_tool_5': 5, 'fms': 8}
    for problem, short in (('cluster_tool_2', 'ct2'), ('cluster_tool_3', 'ct3'), ('cluster_tool_4', 'ct4'),
                           ('cluster_tool_5', 'ct5'), ('fms', 'FMS')):
        if not os.path.exists(os.path.join(ENGINE, f'supervisor_loc_{problem}.h')):
            continue
        t, names, trace = data(problem)
        ctrl = {e for e in names if int(e[-1]) % 2 == 1}
        lm = factors_from_data(t, names, 'lm', 'S')
        mo = mono(t, names)
        lo, agents, plants = locs(problem, names)
        ref_states = (mo or lm)[0][1] if mo else sum(x[1] for x in lm)
        ref_trans = (mo or lm)[0][2] if mo else sum(x[2] for x in lm)

        def disables(h):
            return [] if h[0].startswith('plant ') else sorted(h[3] & ctrl)
        if mo:
            L += report(short, 'monolithic, 1 node', [(1, mo)], names, trace, ref_states, ref_trans, disables)
        M = len(lm)
        L += report(short, f'local modular, {M} nodes', [(i + 1, [lm[i]]) for i in range(M)], names, trace,
                    ref_states, ref_trans, disables)
        A = len(agents)
        M = scen[problem]     # the deployment of the scenarios
        nodes = [(j + 1, [x for x in lo if 1 + agents.index(x[4]) * M // A == j + 1]) for j in range(M)]
        L += report(short, f'localized (UltraDES), {M} nodes', nodes, names, trace, ref_states, ref_trans, lambda h: h[5])
        # one node per plant component (DES_PLANTS_IN_NODES=1): its controllers and its plant, which
        # decides (encrypted) every event of the component; a plant with no controller gets a node of its own
        order = agents + [p[0] for p in plants if p[0] not in agents]
        nodes = [(j + 1, [x for x in lo if x[4] == a] + [('plant ' + p[0],) + p[1:] for p in plants if p[0] == a])
                 for j, a in enumerate(order)]
        L += report(short, f'one node per plant component, {len(order)} nodes', nodes, names, trace,
                    ref_states, ref_trans, lambda h: h[5] if len(h) > 5 else [])
    text = '# What one read of a node\'s memory exposes\n\n' \
        'Generated by `scripts/analyze.py exposure` from the headers. The shares are of the monolithic supervisor ' \
        '(cluster tools up to 4 clusters) or of the sum of the local modular ones (ct5 and FMS, whose headers have no monolithic). ' \
        'With one node per plant component, the node also holds its component (encrypted, ' \
        '"plant"), which does not count in the shares but does in the alphabet.\n\n' + '\n'.join(L) + '\n'
    print(text)


if __name__ == '__main__':
    what, args = sys.argv[1], sys.argv[2:]
    if what == 'reads':
        reads(args[0])
    elif what == 'timing':
        timing(args[0], args[1:])
    elif what == 'exposure':
        exposure()
    else:
        sys.exit(__doc__)
