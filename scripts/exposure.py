#!/usr/bin/env python3
"""What one read of a supervisor node's memory exposes, from the tables.

    python3 scripts/exposure.py

For each problem (2- and 3-cluster tool, FMS) and deployment (the monolithic
supervisor on one node, as on the two boards; the local modular supervisors;
the localized controllers, one node per agent), and for every node:
  - the share of the supervisor's tables it holds (states and transitions);
  - the share of the events it learns (its alphabet: with local events it is
    told only those), and the share of the steps of the header's trace in
    which it learns the event;
  - the controllable events whose decision it computes.
A read of the node's memory gives at most its tables and, from the next event
key, the events of its alphabet that come after the read.

Writes docs/exposicao.md and prints it.
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ENGINE = os.path.join(HERE, '..', 'engine')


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
    for m in re.finditer(r"// (LOC\(.*?\)): agent (\w+), decides \[([^\]]*)\], (\d+) states, (\d+) transitions, alphabet \[([^\]]*)\]", t):
        dec = re.findall(r"'([^']+)'", m.group(3))
        alpha = set(re.findall(r"'([^']+)'", m.group(6)))
        out.append((m.group(1), int(m.group(4)), int(m.group(5)), alpha, m.group(2), dec))
    agents = re.search(r'LOC_AGENT_NAMES\[\] = \{([^}]*)\}', t).group(1)
    agents = re.findall(r'"([^"]+)"', agents)
    return out, agents


def report(problem, label, nodes, names, trace, total_states, total_trans, ctrl_of):
    L = []
    for j, held in nodes:
        st = sum(h[1] for h in held)
        tr = sum(h[2] for h in held)
        alpha = set().union(*[h[3] for h in held])
        told = sum(1 for e in trace if e in alpha)
        dec = sorted({c for h in held for c in ctrl_of(h)}, key=lambda e: names.index(e))
        L.append(f'| {problem} | {label} | {j} | {" ".join(re.sub(r"LOC\(Sup\((.*)\), \((\w+)\)\)", r"LOC(\1; \2)", h[0]).replace("||", "‖") for h in held)} | {st} ({100 * st / total_states:.0f} %) | '
                 f'{tr} ({100 * tr / total_trans:.0f} %) | {len(alpha)} of {len(names)} | {told} of {len(trace)} | {" ".join(dec)} |')
    return L


def main():
    L = ['| problem | deployment | node | holds | states (share) | transitions (share) | events of its alphabet | steps of the trace it is told | decisions it computes |',
         '|---|---|---|---|---|---|---|---|---|']
    for problem, short in (('cluster_tool_2', 'ct2'), ('cluster_tool_3', 'ct3'), ('fms', 'FMS')):
        t, names, trace = data(problem)
        ctrl = {e for e in names if int(e[-1]) % 2 == 1}
        lm = factors_from_data(t, names, 'lm', 'S')
        mo = mono(t, names)
        lo, agents = locs(problem, names)
        ref_states = (mo or lm)[0][1] if mo else sum(x[1] for x in lm)
        ref_trans = (mo or lm)[0][2] if mo else sum(x[2] for x in lm)

        def disables(h):
            return sorted(h[3] & ctrl)
        if mo:
            L += report(short, 'monolithic, 1 node', [(1, mo)], names, trace, ref_states, ref_trans, disables)
        M = len(lm)
        L += report(short, f'local modular, {M} nodes', [(i + 1, [lm[i]]) for i in range(M)], names, trace,
                    ref_states, ref_trans, disables)
        A = len(agents)
        M = {'cluster_tool_2': 2, 'cluster_tool_3': 3, 'fms': 8}[problem]     # the deployment of the scenarios
        nodes = [(j + 1, [x for x in lo if 1 + agents.index(x[4]) * M // A == j + 1]) for j in range(M)]
        L += report(short, f'localized (UltraDES), {M} nodes', nodes, names, trace, ref_states, ref_trans, lambda h: h[5])
    text = '# O que uma leitura da memória de um nó expõe\n\n' \
        'Gerado por `scripts/exposure.py` a partir dos cabeçalhos. A participação é sobre o monolítico ' \
        '(cluster tools) ou sobre a soma dos modulares locais (FMS, sem monolítico no cabeçalho).\n\n' + '\n'.join(L) + '\n'
    out = os.path.join(HERE, '..', 'docs', 'exposicao.md')
    open(out, 'w').write(text)
    print(text)


if __name__ == '__main__':
    sys.exit(main())
