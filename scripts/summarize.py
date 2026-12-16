#!/usr/bin/env python3
"""Summarise one run directory written by scripts/run.sh.

    python3 scripts/summarize.py results/<run>/

Reads nodeK.log, nodeK.exit and scenario.env, writes summary.json and
summary.md next to them, and prints summary.md. Everything comes from what the
nodes printed: the @@RESULT line each node prints last. Nothing is inferred,
except the ESP32-S3 estimate of the boot of the supervisor nodes, which
converts their counts with the unit cost measured on the boards (PHE-SCT,
P-256): an encryption is two scalar multiplications of 113.6 ms.

Checked: every node printed a result with the same configuration fingerprint,
no node halted, the plant ran every step and every decision matched its oracle,
every supervisor node signed every step (the plant checked the records), and,
after a run with DES_AUDIT=1, des_audit found no deviation of any node
(audit_nodeK.txt). Exit status 0 when all of it holds, 1 otherwise.
"""
import json
import os
import re
import sys

MUL_MS, ADD_MS = 113.6, 8.85          # ESP32-S3, P-256 (PHE-SCT)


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
        if plant['decisions'] != 'PASS':
            problems.append(f'{plant["failed"]} of {plant["checked"]} steps had a decision that differs from the oracle')
        want = int(sc.get('DES_STEPS', '0') or 0)
        if want and plant['steps'] != want:
            problems.append(f'the plant ran {plant["steps"]} of {want} steps')
        if plant['records'] != (plant['steps'] + 1) * (plant['nodes'] - 1):
            problems.append(f'{plant["records"]} signed records checked, '
                            f'{(plant["steps"] + 1) * (plant["nodes"] - 1)} expected')
        # The boot of a supervisor node on the boards: its initial cells and
        # its stock, each an encryption and its W (three multiplications); the nodes in parallel.
        for k, r in sups.items():
            if r and 'cells' in r:
                # an encryption and its W = -k_j U: three multiplications
                boot[f'node{k}_s'] = (r['cells'] + r['items_boot']) * 3 * MUL_MS / 1000
                boot[f'node{k}_here_s'] = (r['init_ms'] + r['pool_ms']) / 1000
        b = [v for k, v in boot.items() if not k.endswith('here_s')]
        h = [v for k, v in boot.items() if k.endswith('here_s')]
        boot['esp32_s'] = max(b) if b else 0
        boot['here_s'] = max(h) if h else 0
    # The audit (DES_AUDIT=1): des_audit's verdict on every supervisor node.
    audit = {}
    for k in sups:
        p = os.path.join(run, f'audit_node{k}.txt')
        if not os.path.exists(p):
            continue
        m = re.search(r'\[audit-result\] node \d+: steps (\d+) .*?checked entirely (\d+), records signed and matching (\d+), '
                      r'deviations (\d+), gaps (\d+)', open(p, encoding='utf-8', errors='replace').read())
        if not m:
            audit[k] = None
            problems.append(f'the audit of node {k} gave no verdict')
            continue
        audit[k] = dict(zip(('steps', 'entire', 'records', 'deviations', 'gaps'), map(int, m.groups())))
        if audit[k]['deviations'] and not sc.get('EXPECT_DEVIATION'):
            problems.append(f'the audit found {audit[k]["deviations"]} deviation(s) of node {k}')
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
              f'- emulation: {"ESP32-S3, %.2f ms per multiplication, %.2f ms per addition, frames paced %d us" % (plant["emu_mul_ms"], plant["emu_add_ms"], plant["pace_us"]) if plant["emu_mul_ms"] else "none (this machine)"}'
              f'{"; %d %% of the frames dropped" % plant["loss_pct"] if plant.get("loss_pct") else ""}',
              f'- boot of the supervisor nodes (initial state and stock): {boot.get("here_s", 0):.2f} s here; '
              f'ESP32-S3 estimate {boot.get("esp32_s", 0):.1f} s', '']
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


if __name__ == '__main__':
    sys.exit(summarize(sys.argv[1]))
