#!/usr/bin/env python3
"""make_header.py — engine/supervisor_data_<problem>.h with the PHE-SCT notebook.

    tools/ultrades/run.sh --header cluster_tool_5 [--no-reduced]

Runs, unchanged, the cells of lacsed/PHE-SCT notebook/generator_ultrades.ipynb
that make the header (5: extraction, 6: synthesis, 6b: the trace, 7: the .h),
with the problems of models.py (cell 4). Two departures, both printed in the
header's first lines:

  * a problem without a trace in cell 4 (the cluster tools with 5 and 6
    clusters) gets the one cell 6b draws (AUTOFIX: a seeded random walk on the
    local modular supervisors that covers every event and returns to the
    initial state);
  * --no-reduced skips the reduced local modular supervisors (LMOD_RED_COUNT 0),
    which the localized deployment does not use and whose reduction of a
    supervisor with tens of thousands of states UltraDES does not finish.

The monolithic supervisor is in the header only below the notebook's flash
limit (1.2 MB), as in the notebook.
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
NB = os.path.join(HERE, 'generator_ultrades.ipynb')
ENGINE = os.path.join(HERE, '..', '..', 'engine')


def cell(nb, title):
    for c in nb['cells']:
        s = ''.join(c['source'])
        if c['cell_type'] == 'code' and s.startswith(f'# ── {title}'):
            return s
    raise KeyError(title)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    no_red = '--no-reduced' in sys.argv
    problem = args[0]
    nb = json.load(open(NB))
    sys.path.insert(0, HERE)
    import models
    from ultrades.automata import (state, event, dfa, monolithic_supervisor, local_modular_supervisors,  # noqa: F401
                                   local_modular_reduced_supervisors, parallel_composition)
    g = dict(globals())
    g.update(dict(state=state, event=event, dfa=dfa, monolithic_supervisor=monolithic_supervisor,
                  local_modular_supervisors=local_modular_supervisors,
                  local_modular_reduced_supervisors=local_modular_reduced_supervisors,
                  parallel_composition=parallel_composition, PROBLEMS=models.PROBLEMS, PROBLEM=problem))
    exec(cell(nb, 'Cell 5'), g)
    c6 = cell(nb, 'Cell 6:')
    if no_red:
        a = c6.index('    # ── Local modular REDUCED supervisors')
        b = c6.index('except Exception as exc:')
        c6 = c6[:a] + "    lmod_red_list = []\n    print('Reduced local modular supervisors: skipped (--no-reduced)')\n\n" + c6[b:]
    c6 = c6.replace("    print(f'Synthesis error: {exc}')\n    traceback.print_exc()",
                    "    print(f'Synthesis error: {exc}')\n    traceback.print_exc()\n    raise")
    exec(c6, g)
    c6b = cell(nb, 'Cell 6b').replace('AUTOFIX = False', 'AUTOFIX = True')
    drawn = g['sim_seq'] is None
    if drawn:
        defs = c6b[:c6b.index('_bad = []')]
        exec(defs, g)
        g['sim_seq'] = g['synthesise_sim_seq'](g['lmod_list'], g['gevents'])
        if not g['sim_seq']:
            raise SystemExit('cell 6b found no trace')
        print(f'sim_seq drawn by cell 6b: {len(g["sim_seq"])} steps')
    exec(c6b, g)
    g['__name__'] = 'cell7'
    cwd = os.getcwd()
    os.chdir(ENGINE)
    try:
        exec(cell(nb, 'Cell 7'), g)
    finally:
        os.chdir(cwd)
    path = os.path.join(ENGINE, f'supervisor_data_{problem}.h')
    txt = open(path).read()
    notes = ['// docker_des: made by tools/ultrades/make_header.py, which runs cells 5, 6, 6b and 7 of the notebook.']
    if drawn:
        notes.append('// docker_des: no trace in cell 4 for this problem; Sim seq drawn by cell 6b (AUTOFIX).')
    if no_red:
        notes.append('// docker_des: the reduced local modular supervisors skipped (--no-reduced).')
    lines = txt.split('\n')
    lines[3:3] = notes
    open(path, 'w').write('\n'.join(lines))
    print(f'{path}: {os.path.getsize(path):,} bytes')


if __name__ == '__main__':
    main()
