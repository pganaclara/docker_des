#!/usr/bin/env python3
"""What one read of a supervisor node's memory exposes, from the tables.

    python3 scripts/exposure.py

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


def main():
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
    text = '# O que uma leitura da memória de um nó expõe\n\n' \
        'Gerado por `scripts/exposure.py` a partir dos cabeçalhos. A participação é sobre o monolítico ' \
        '(cluster tools até 4 clusters) ou sobre a soma dos modulares locais (ct5 e FMS, sem monolítico no cabeçalho). ' \
        'Na implantação com um nó por componente da planta, o nó guarda também o seu componente (cifrado, ' \
        '"plant"), que não entra nas participações, mas entra no alfabeto.\n\n' + '\n'.join(L) + '\n'
    out = os.path.join(HERE, '..', 'docs', 'exposicao.md')
    open(out, 'w').write(text)
    print(text)


if __name__ == '__main__':
    sys.exit(main())
