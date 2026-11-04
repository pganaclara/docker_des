#!/usr/bin/env python3
"""The size of a step and what the plant learns, computed from the tables.

    python3 scripts/leakage.py [engine/supervisor_data_*.h ...]

For every header and every family of supervisors in it (MONO, LMOD, LMOD_RED),
from the tables alone, the way engine/des_split.h builds them:

  * the factors, their states and alphabets, the candidates per step (one per
    event and state it leads into, plus one per state for the events outside
    the factor's alphabet), the rows (distinct controllable enablement) and
    how many have several contributors (veto rows, blinded); the operations
    of a step follow from them (docs/arquitetura.md, section 6);
  * what the plant learns about each factor besides the decisions: for every
    state q, the set In(q) of the events whose candidates carry q's label; a
    state whose In(q) is unique among the factor's is recognized at every step
    under the renaming, and an event that leads into a single state tells the
    plant the state it reached.

Writes nothing; prints a Markdown table, or JSON with --json.
"""
import json
import re
import sys
from collections import Counter


def arr(txt, name):
    m = re.search(r'static const \w+ ' + re.escape(name) + r'\[\] PROGMEM = \{(.*?)\};', txt, re.S)
    return [int(x) for x in re.findall(r'-?\d+', m.group(1))] if m else None


def controllable(name):
    if name[0] == 'a':
        return True
    if name[0] == 'b':
        return False
    d = [c for c in name if c.isdigit()]
    return (int(d[-1]) & 1) == 1 if d else True


def parse(path):
    txt = open(path, encoding='utf-8').read()
    ne = int(re.search(r'#define EVENT_COUNT (\d+)', txt).group(1))
    names = re.findall(r'static const char EV_\d+\[\] PROGMEM = "([^"]*)";', txt)
    seq = arr(txt, 'SIM_SEQ')
    fams = {}
    for fam, pre, cnt in (('LMOD', 'lm', 'LMOD_COUNT'), ('LMOD_RED', 'lmr', 'LMOD_RED_COUNT')):
        m = re.search(r'#define ' + cnt + r' (\d+)', txt)
        if m:
            fams[fam] = [load(txt, f'{pre}{i}', ne) for i in range(int(m.group(1)))]
    if re.search(r'#define HAS_MONO 1', txt):
        fams['MONO'] = [load(txt, 'mono', ne)]
    return ne, names, seq, fams


def load(txt, pre, ne):
    init, en, tc, tr = arr(txt, pre + '_init'), arr(txt, pre + '_enable'), arr(txt, pre + '_tcnt'), arr(txt, pre + '_trans')
    n = len(init)
    T, off = {}, 0
    for e in range(ne):
        T[e] = [(tr[2 * (off + p)], tr[2 * (off + p) + 1]) for p in range(tc[e])]
        off += tc[e]
    return {'n': n, 'init': init.index(1), 'en': [en[e * n:(e + 1) * n] for e in range(ne)], 'T': T,
            'alpha': {e for e in range(ne) if tc[e] > 0}}


def analyse(ne, names, fams, fam):
    F = fams[fam]
    ctrl = [e for e in range(ne) if controllable(names[e])]
    full = set(range(ne))
    # rows: controllable events with equal enablement in every factor
    rows, first = [], []
    for e in ctrl:
        key = tuple(tuple(f['en'][e]) for f in F)
        for r in rows:
            if r['key'] == key:
                r['events'].append(e)
                break
        else:
            con = [i for i, f in enumerate(F) if 0 in f['en'][e]]
            if con:
                rows.append({'key': key, 'events': [e], 'contrib': con})
    cand, ident, out = 0, 0, []
    for f in F:
        T = {e: {t for _, t in f['T'][e]} for e in f['alpha']}
        c = sum(len(v) for v in T.values())
        idn = f['n'] if f['alpha'] != full else 0
        cand += c
        ident += idn
        In = [frozenset(e for e in T if q in T[e]) for q in range(f['n'])]
        cnt = Counter(In)
        unique = sum(1 for s in In if cnt[s] == 1)
        single = sum(1 for e in T if len(T[e]) == 1)
        out.append({'n': f['n'], 'alphabet': len(f['alpha']), 'candidates': c + idn, 'unique_states': unique,
                    'classes': len(cnt), 'single_target_events': single})
    veto = [r for r in rows if len(r['contrib']) > 1]
    return {'family': fam, 'factors': len(F), 'states': sum(f['n'] for f in F), 'events': ne,
            'controllable': len(ctrl), 'candidates': cand + ident, 'identity_candidates': ident,
            'rows': len(rows), 'veto_rows': len(veto), 'contributors': [len(r['contrib']) for r in rows],
            'per_factor': out}


def main(argv):
    as_json = '--json' in argv
    paths = [p for p in argv if not p.startswith('--')] or [f'engine/supervisor_data_{x}.h' for x in
            ('small_factory', 'extended_small_factory', 'cluster_tool_2', 'cluster_tool_3', 'cluster_tool_4', 'fms')]
    res = []
    for p in paths:
        ne, names, seq, fams = parse(p)
        for fam in ('MONO', 'LMOD', 'LMOD_RED'):
            if fam in fams:
                a = analyse(ne, names, fams, fam)
                a['problem'] = re.sub(r'.*supervisor_data_|\.h$', '', p)
                res.append(a)
    if as_json:
        print(json.dumps(res, indent=1))
        return
    print('| problem | family | factors | states | candidates (identity) | rows (veto) | contributors per row | '
          'states recognized by In(q) | events into one state |')
    print('|---|---|---|---|---|---|---|---|---|')
    for a in res:
        rec = sum(f['unique_states'] for f in a['per_factor'])
        one = sum(f['single_target_events'] for f in a['per_factor'])
        per = ' + '.join(f'{f["unique_states"]}/{f["n"]}' for f in a['per_factor'])
        print(f'| {a["problem"]} | {a["family"]} | {a["factors"]} | {a["states"]} | {a["candidates"]} ({a["identity_candidates"]}) | '
              f'{a["rows"]} ({a["veto_rows"]}) | {dict(sorted(Counter(a["contributors"]).items()))} | '
              f'{rec} of {a["states"]} ({per}) | {one} |')


if __name__ == '__main__':
    main(sys.argv[1:])
