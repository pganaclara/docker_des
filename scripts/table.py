#!/usr/bin/env python3
"""One table over every run of a results directory (scripts/run-all.sh).

    python3 scripts/table.py results/<timestamp>-<group>/

Reads the summary.json of every run folder, groups the repetitions of a
scenario, and writes tabela.md and tabela.json next to them. A step's time is
the mean over its steps; with repetitions, the table gives the mean of the
runs' means and their standard deviation.
"""
import json
import os
import re
import statistics
import sys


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
        ok = [r for r in rs if r['plant']]
        if not ok:
            rows.append({'scenario': scen, 'runs': len(rs), 'ok': False, 'problems': rs[0]['problems']})
            continue
        p = ok[0]['plant']
        means = [r['plant']['step_ms']['mean'] for r in ok]
        row = {
            'scenario': scen, 'runs': len(rs), 'ok': all(r['ok'] for r in rs),
            'problem': p['data'].replace('supervisor_data_', '').replace('.h', ''), 'family': p['family'],
            'sup_nodes': p['nodes'] - 1, 'factors': p['factors'], 'states': p['states'],
            'candidates': p['candidates'], 'rows': p['rows'], 'veto_rows': p['veto_rows'],
            'steps': p['steps'], 'planner': p['planner'], 'emulated': p['emu_mul_ms'] > 0,
            'loss_pct': p.get('loss_pct', 0),
            'step_ms': statistics.mean(means), 'step_sd_runs': statistics.stdev(means) if len(means) > 1 else 0.0,
            'step_sd': statistics.mean(r['plant']['step_ms']['sd'] for r in ok),
            'step_min': min(r['plant']['step_ms']['min'] for r in ok),
            'step_max': max(r['plant']['step_ms']['max'] for r in ok),
            'cand_ms': statistics.mean(r['plant']['cand_ms'] for r in ok),
            'rr_ms': statistics.mean(r['plant']['rr_ms'] for r in ok),
            'sums_ms': statistics.mean(r['plant']['sums_ms'] for r in ok),
            'parts_ms': statistics.mean(r['plant']['parts_ms'] for r in ok),
            'zt_ms': statistics.mean(r['plant']['zt_ms'] for r in ok),
            'between_native_s': statistics.mean(r['between_events_native']['between_events_s'] for r in ok),
            'between_esp32_s': statistics.mean(r['between_events_esp32_estimate']['between_events_s'] for r in ok),
            'clear_us': p['clear_us'], 'resent': sum(r['plant']['resent'] for r in ok),
            'decisions': 'PASS' if all(r['plant']['decisions'] == 'PASS' for r in ok) else 'FAIL',
            'checked': sum(r['plant']['checked'] for r in ok),
            'records': sum(r['plant']['records'] for r in ok),
            'problems': sorted({x for r in rs for x in r['problems']}),
        }
        rows.append(row)
    json.dump(rows, open(os.path.join(d, 'tabela.json'), 'w'), indent=1)
    L = ['| scenario | runs | family | nodes | states | candidates | rows (veto) | steps | step (ms) | sd | min .. max | '
         're-rand | sums | parts+ZT | between events: here / ESP32 (s) | decisions | resent |',
         '|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|']
    for r in rows:
        if 'step_ms' not in r:
            L.append(f'| {r["scenario"]} | {r["runs"]} | ? | | | | | | | | | | | | | FAILED: {"; ".join(r["problems"])} | |')
            continue
        sd = f'{r["step_sd"]:.1f}' + (f' (runs {r["step_sd_runs"]:.1f})' if r['runs'] > 1 else '')
        L.append(f'| {r["scenario"]} | {r["runs"]} | {r["family"]} | {r["sup_nodes"]} | {r["states"]} | {r["candidates"]} | '
                 f'{r["rows"]} ({r["veto_rows"]}) | {r["steps"]} | **{r["step_ms"]:.1f}** | {sd} | '
                 f'{r["step_min"]:.1f} .. {r["step_max"]:.1f} | {r["rr_ms"]:.1f} | {r["sums_ms"]:.1f} | {r["parts_ms"]:.1f} | '
                 f'{r["between_native_s"]:.2f} / {r["between_esp32_s"]:.1f} | {r["decisions"]} {r["checked"]} | {r["resent"]} |')
    text = '\n'.join(L) + '\n'
    open(os.path.join(d, 'tabela.md'), 'w').write(text)
    print(text)


if __name__ == '__main__':
    main(sys.argv[1])
