#!/usr/bin/env python3
"""Summarise the runs of scripts/run.sh.

    python3 scripts/report.py results/<run>/                     one run
    python3 scripts/report.py --table results/<timestamp>-<group>/  one table over the runs of a group

Reads nodeK.log, nodeK.exit and scenario.env, writes summary.json and
summary.md next to them, and prints summary.md. Everything comes from what the
nodes printed: the @@RESULT line each node prints last. Nothing is inferred
or converted to other hardware: all times are those of the containers.

Checked: every node printed a result with the same configuration fingerprint,
no node halted, the plant ran every step and every decision matched its oracle,
every supervisor node sent a record at every step and signed it where due
(the plant checked the records and the signatures), and,
after a run with DES_AUDIT=1, des_audit found no deviation of any node
(audit_nodeK.txt), or, with EXPECT_DEVIATION, one of every node. Exit status 0 when all of it holds, 1 otherwise.

--table (scripts/run-all.sh): reads the summary.json of every run folder, groups the repetitions of a
scenario, and writes table.md and table.json next to them. A step's time is
the mean over its steps; with repetitions, the table gives the mean of the
runs' means, their standard deviation and a 95 % confidence interval
(Student's t) of that mean.
"""
import json
import os
import re
import statistics
import sys


def results(run):
    out = {}
    for name in sorted(os.listdir(run)):
        m = re.fullmatch(r'node(\d+)\.log', name)
        if not m:
            continue
        k = int(m.group(1))
        text = open(os.path.join(run, name), encoding='utf-8', errors='replace').read()
        res = [l for l in text.splitlines() if l.startswith('@@RESULT ')]
        r = json.loads(res[-1][9:]) if res else None
        ex = os.path.join(run, f'node{k}.exit')
        code = int(open(ex).read().strip() or 255) if os.path.exists(ex) else None
        out[k] = {'result': r, 'exit': code}
    return out


def scenario(run):
    s = {}
    p = os.path.join(run, 'scenario.env')
    if os.path.exists(p):
        for line in open(p):
            if '=' in line and not line.startswith('#'):
                k, v = line.rstrip('\n').split('=', 1)
                s[k] = v.strip('"')
    return s


def summarize(run):
    nodes = results(run)
    sc = scenario(run)
    problems = []
    plant = nodes.get(0, {}).get('result')
    sups = {k: v['result'] for k, v in nodes.items() if k > 0}
    if not plant:
        problems.append('the plant printed no result')
    for k, v in nodes.items():
        if not v['result']:
            problems.append(f'node {k} printed no result (exit {v["exit"]})')
        elif v['result']['halt']:
            problems.append(f'node {k} halted: {v["result"]["halt"]}')
    cfgs = {v['result']['config'] for v in nodes.values() if v['result']}
    if len(cfgs) > 1:
        problems.append(f'configuration fingerprints differ: {sorted(cfgs)}')
    boot = {}
    if plant:
        if plant['decisions'] != 'PASS' and not sc.get('EXPECT_DEVIATION'):   # a node that deviates changes a decision
            problems.append(f'{plant["failed"]} of {plant["checked"]} steps had a decision that differs from the oracle')
        want = int(sc.get('DES_STEPS', '0') or 0)
        if want and plant['steps'] != want:
            problems.append(f'the plant ran {plant["steps"]} of {want} steps')
        if plant['records'] != (plant['steps'] + 1) * (plant['nodes'] - 1):
            problems.append(f'{plant["records"]} signed records checked, '
                            f'{(plant["steps"] + 1) * (plant["nodes"] - 1)} expected')
        # The boot of a supervisor node: its initial cells and its stock; the nodes in parallel.
        for k, r in sups.items():
            if r and 'cells' in r:
                boot[f'node{k}_here_s'] = (r['init_ms'] + r['pool_ms']) / 1000
        h = [v for k, v in boot.items() if k.endswith('here_s')]
        boot['here_s'] = max(h) if h else 0
    # The audit (DES_AUDIT=1): des_audit's verdict on every supervisor node.
    audit = {}
    for k in sups:
        p = os.path.join(run, f'audit_node{k}.txt')
        if not os.path.exists(p):
            if sc.get('DES_AUDIT') == '1':
                problems.append(f'node {k} was not audited')
            continue
        m = re.search(r'\[audit-result\] node \d+: steps (\d+) .*?checked entirely (\d+), records signed and matching (\d+), '
                      r'deviations (\d+), gaps (\d+)', open(p, encoding='utf-8', errors='replace').read())
        if not m:
            audit[k] = None
            problems.append(f'the audit of node {k} gave no verdict')
            continue
        audit[k] = dict(zip(('steps', 'entire', 'records', 'deviations', 'gaps'), map(int, m.groups())))
        if audit[k]['gaps']:
            problems.append(f'the transcript lacks {audit[k]["gaps"]} message(s) of node {k}: not audited entirely')
        if audit[k]['deviations'] and not sc.get('EXPECT_DEVIATION'):
            problems.append(f'the audit found {audit[k]["deviations"]} deviation(s) of node {k}')
    if sc.get('EXPECT_DEVIATION') and any(not a or not a['deviations'] for a in (audit or {0: None}).values()):
        problems.append('a node built to deviate was not found out by the audit')
    summary = {'run': os.path.basename(os.path.normpath(run)), 'scenario': sc, 'ok': not problems,
               'problems': problems, 'plant': plant, 'supervisors': sups, 'audit': audit, 'boot': boot}
    with open(os.path.join(run, 'summary.json'), 'w') as f:
        json.dump(summary, f, indent=1)

    L = [f'# {summary["run"]}', '']
    if plant:
        s = plant['step_ms']
        opts = [n for n, on in (('re-randomized', plant['rerand']), ('constant work', plant['constwork']),
                                ('changed rows', plant['changed_rows']), ('local events', plant['local_events'])) if on]
        L += [f'- problem `{plant["data"]}`, family **{plant["family"]}**, {plant["factors"]} factor(s), '
              f'{plant["states"]} states, {plant["rows"]} rows; the plant and {plant["nodes"] - 1} supervisor node(s); '
              f'P-{plant["curve"]}; {", ".join(opts) or "no option"}',
              f'- {"planner" if plant["planner"] else "trace of the header"}: {plant["steps"]} steps; decisions '
              f'**{plant["decisions"]}** ({plant["decisions_checked"]} decisions checked over {plant["checked"]} steps);'
              f' {plant["records"]} signed records checked',
              f'- step: **{s["mean"]:.1f} ms** (sd {s["sd"]:.1f}, {s["min"]:.1f} .. {s["max"]:.1f}); '
              f'first row at {plant["first_ms"]:.1f}; zero tests {plant["zt_ms"]:.1f}; per event, records included, '
              f'{plant["event_ms"]:.1f} ms',
              *([f'- plant and controllers in the same container, encrypted; timers: an uncontrollable event '
                 f'{plant["unctrl_ms"]} ms after the step that made it possible; {plant["unctrl_fired"]} fired, '
                 f'{plant["unctrl_late"]} late (mean {plant["late_mean_ms"]:.1f}, max {plant["late_max_ms"]} ms); '
                 f'{plant["wait_ms"] / 1000:.1f} s waiting, {plant["run_ms"] / 1000:.1f} s in all']
                if plant.get('unctrl_ms') else []),
              f'- frames dropped: {"%d %%" % plant["loss_pct"] if plant.get("loss_pct") else "none"}',
              f'- boot of the supervisor nodes (initial state and stock): {boot.get("here_s", 0):.2f} s', '']
        L += ['| node | holds | cells | rows | deficit | Enc(0) per step | step: move / row (ms) | stock: boot / between events / in a step | frames sent | resent | exit |',
              '|---|---|---|---|---|---|---|---|---|---|---|']
        L.append(f'| 0 (plant) | — | — | {plant["rows"]} tested | — | 0 | — | — | {plant["tx"]} | {plant["resent"]} | {nodes[0]["exit"]} |')
        for k, r in sorted(sups.items()):
            if not r or 'held' not in r:
                L.append(f'| {k} | ? | | | | | | | | | {nodes[k]["exit"]} |')
                continue
            L.append(f'| {k} | {" ".join(r["held"])} | {r["cells"]} | {r["my_rows"]} | {r["deficit"]} | {r["bundle"]} | '
                     f'{r["move_ms"]:.2f} / {r["row_ms"]:.1f} | {r["items_boot"]} / {r["items_idle"]} / {r["items_step"]} | '
                     f'{r["tx"]} | {r["resent"]} | {nodes[k]["exit"]} |')
        L.append('')
    if audit:
        L.append('- audit (des_audit, from each node\'s seed and the plant\'s transcript): ' + '; '.join(
            f'node {k}: {a["entire"]} of {a["steps"]} steps entirely, {a["records"]} records, '
            f'{a["deviations"]} deviations, {a["gaps"]} gaps' if a else f'node {k}: no verdict'
            for k, a in sorted(audit.items())))
        L.append('')
    L.append('**OK**' if not problems else '**PROBLEMS**: ' + '; '.join(problems))
    text = '\n'.join(L) + '\n'
    with open(os.path.join(run, 'summary.md'), 'w') as f:
        f.write(text)
    print(text)
    return 0 if not problems else 1


T95 = {1: 12.71, 2: 4.30, 3: 3.18, 4: 2.78, 5: 2.57, 6: 2.45, 7: 2.36, 8: 2.31, 9: 2.26}


def ci(xs):
    if len(xs) < 2:
        return 0.0
    return T95.get(len(xs) - 1, 1.96) * statistics.stdev(xs) / len(xs) ** 0.5


def table(d):
    runs = []
    for name in sorted(os.listdir(d)):
        p = os.path.join(d, name, 'summary.json')
        if os.path.exists(p):
            runs.append(json.load(open(p)))
    by = {}
    for r in runs:
        scen = re.sub(r'^\d{8}-\d{6}-', '', r['run'])
        by.setdefault(scen, []).append(r)
    rows = []
    for scen, rs in by.items():
        ok = [r for r in rs if r['plant'] and r['plant']['steps']]
        if not ok:
            rows.append({'scenario': scen, 'runs': len(rs), 'ok': False,
                         'problems': sorted({x for r in rs for x in r['problems']})})
            continue
        p = ok[0]['plant']
        means = [r['plant']['step_ms']['mean'] for r in ok]
        ev = [r['plant']['event_ms'] for r in ok]
        sups = [s for r in ok for s in r['supervisors'].values() if s and 'cells' in s]
        row = {
            'scenario': scen, 'runs': len(rs), 'ok': all(r['ok'] for r in rs),
            'problem': p['data'].replace('supervisor_data_', '').replace('.h', ''), 'family': p['family'],
            'sup_nodes': p['nodes'] - 1, 'factors': p['factors'], 'states': p['states'], 'rows': p['rows'],
            'steps': p['steps'], 'planner': p['planner'],
            'cores': p.get('cores', 1), 'rerand': p['rerand'], 'constwork': p['constwork'], 'changed_rows': p['changed_rows'],
            'local_events': p['local_events'], 'loss_pct': p.get('loss_pct', 0),
            'step_ms': statistics.mean(means), 'step_ci': ci(means),
            'step_sd_runs': statistics.stdev(means) if len(means) > 1 else 0.0,
            'step_sd': statistics.mean(r['plant']['step_ms']['sd'] for r in ok),
            'step_min': min(r['plant']['step_ms']['min'] for r in ok),
            'step_max': max(r['plant']['step_ms']['max'] for r in ok),
            'event_ms': statistics.mean(ev), 'event_ci': ci(ev),
            'first_ms': statistics.mean(r['plant']['first_ms'] for r in ok),
            'zt_ms': statistics.mean(r['plant']['zt_ms'] for r in ok),
            'boot_here_s': statistics.mean(r['boot'].get('here_s', 0) for r in ok),
            'max_cells': max((s['cells'] for s in sups), default=0),
            'deficit_used': sum(s['deficit_used'] for s in sups),
            'items_idle': sum(s['items_idle'] for s in sups),
            'items_step': sum(s['items_step'] for s in sups),
            'clear_us': p['clear_us'], 'resent': sum(r['plant']['resent'] for r in ok) +
            sum(s['resent'] for s in sups), 'nacks': sum(r['plant']['nacks'] for r in ok),
            'decisions': 'PASS' if all(r['plant']['decisions'] == 'PASS' for r in ok) else 'FAIL',
            'checked': sum(r['plant']['checked'] for r in ok),
            'decisions_checked': sum(r['plant']['decisions_checked'] for r in ok),
            'records': sum(r['plant']['records'] for r in ok),
            'audit': [a for r in ok for a in r.get('audit', {}).values()],
            'problems': sorted({x for r in rs for x in r['problems']}),
            'plants_in_nodes': p.get('plants_in_nodes', 0), 'unctrl_ms': p.get('unctrl_ms', 0),
            'unctrl_fired': sum(r['plant'].get('unctrl_fired', 0) for r in ok),
            'unctrl_late': sum(r['plant'].get('unctrl_late', 0) for r in ok),
            'late_max_ms': max(r['plant'].get('late_max_ms', 0) for r in ok),
        }
        rows.append(row)
    json.dump(rows, open(os.path.join(d, 'table.json'), 'w'), indent=1)
    L = ['| scenario | runs | family | nodes | states | rows | steps | step (ms) | ±CI95 | sd | min .. max | '
         'zero tests | per event (ms) | boot (s) | decisions | resent |',
         '|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|']
    for r in rows:
        if 'step_ms' not in r:
            L.append(f'| {r["scenario"]} | {r["runs"]} | ? | | | | | | | | | | | | FAILED: {"; ".join(r["problems"])} | |')
            continue
        L.append(f'| {r["scenario"]} | {r["runs"]} | {r["family"]} | {r["sup_nodes"]} | {r["states"]} | {r["rows"]} | '
                 f'{r["steps"]} | **{r["step_ms"]:.1f}** | {r["step_ci"]:.1f} | {r["step_sd"]:.1f} | '
                 f'{r["step_min"]:.1f} .. {r["step_max"]:.1f} | {r["zt_ms"]:.1f} | {r["event_ms"]:.1f} | '
                 f'{r["boot_here_s"]:.2f} | {r["decisions"]} {r["decisions_checked"]} | '
                 f'{r["resent"]} |')
    T = [r for r in rows if r.get('unctrl_ms')]
    if T:
        L += ['', 'Timers (plant and controllers in the same container): an uncontrollable event so many ms after '
              'the step that made it possible; late = the supervisors were still on an earlier event.', '',
              '| scenario | timer (ms) | uncontrollable fired | late | max late (ms) |', '|---|---|---|---|---|']
        L += [f'| {r["scenario"]} | {r["unctrl_ms"]} | {r["unctrl_fired"]} | {r["unctrl_late"]} | {r["late_max_ms"]} |' for r in T]
    text = '\n'.join(L) + '\n'
    open(os.path.join(d, 'table.md'), 'w').write(text)
    print(text)


if __name__ == '__main__':
    if sys.argv[1] == '--table':
        table(sys.argv[2])
    else:
        sys.exit(summarize(sys.argv[1]))
