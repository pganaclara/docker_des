#!/usr/bin/env python3
"""One table over every run of a results directory (scripts/run-all.sh).

    python3 scripts/table.py results/<timestamp>-<group>/

Reads the summary.json of every run folder, groups the repetitions of a
scenario, and writes tabela.md and tabela.json next to them. A step's time is
the mean over its steps; with repetitions, the table gives the mean of the
runs' means, their standard deviation and a 95 % confidence interval
(Student's t) of that mean.
"""
import json
import os
import re
import statistics
import sys

T95 = {1: 12.71, 2: 4.30, 3: 3.18, 4: 2.78, 5: 2.57, 6: 2.45, 7: 2.36, 8: 2.31, 9: 2.26}


def ci(xs):
    if len(xs) < 2:
        return 0.0
    return T95.get(len(xs) - 1, 1.96) * statistics.stdev(xs) / len(xs) ** 0.5


def main(d):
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
            'steps': p['steps'], 'planner': p['planner'], 'emulated': p['emu_mul_ms'] > 0,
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
    json.dump(rows, open(os.path.join(d, 'tabela.json'), 'w'), indent=1)
    L = ['| scenario | runs | family | nodes | states | rows | steps | step (ms) | ±IC95 | sd | min .. max | '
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
    open(os.path.join(d, 'tabela.md'), 'w').write(text)
    print(text)


if __name__ == '__main__':
    main(sys.argv[1])
