# models.py — the problems of the UltraDES notebook of PHE-SCT
# (lacsed/PHE-SCT, notebook/generator_ultrades.ipynb, cell 4), copied verbatim
# below this header: the plants, specifications and traces of the small
# factory, the extended small factory, the FMS and the linear cluster tools.
# Two changes, marked "docker_des": the cluster tools with 5 and 6 clusters in
# the registry, and no trace for them in cell 4 (make_header.py has cell 6b
# draw one).
from ultrades.automata import state, event, dfa, parallel_composition

# ── Cell 4: Problem definitions ───────────────────────────────────────────────
#
# Each builder function returns a tuple:
#   (plants, specs, spec_groups, sim_seq)
#
#   plants      — list of plant DFAs (model the physical machines/buffers)
#   specs       — list of specification DFAs (model the desired behaviour)
#   spec_groups — list of lists grouping specs that share events.
#                 Each group is synthesised independently for local modular.
#                 Specs in the SAME group share events through the plant and
#                 must be grouped to avoid "Conflicting Supervisors" errors.
#                 Specs in DIFFERENT groups have disjoint alphabets.
#   sim_seq     — list of event names for the simulation sequence used in
#                 the ESP32 benchmark
#
# IMPORTANT — UltraDES event matching:
#   UltraDES synchronises automata by event NAME, not by object identity.
#   Plants and specs must use separate event objects with the same name string
#   so that UltraDES can synchronise them during composition.
#   Example:  e2 = event('e2', False)  in the plant
#             e2_s = event('e2', False) in the spec  → same logical event


# ═══════════════════════════════════════════════════════════════════════════════
# SMALL FACTORY
# ═══════════════════════════════════════════════════════════════════════════════
#
#   M1 ──e1(start)──► busy ──e2(finish)──► idle
#   M2 ──e3(start)──► busy ──e4(finish)──► idle
#   Buf: empty ──e2──► full ──e3──► empty
#        (M1 can only finish if buffer is empty; M2 can only start if buffer is full)
#
#   Controllable : e1 (start M1), e3 (start M2)
#   Conflict     : only 1 spec → no conflict possible

def build_small_factory():
    # ── States ────────────────────────────────────────────────────────────────
    m1_idle   = state('M1_idle',   marked=True)
    m1_busy   = state('M1_busy',   marked=False)
    m2_idle   = state('M2_idle',   marked=True)
    m2_busy   = state('M2_busy',   marked=False)
    buf_empty = state('Buf_empty', marked=True)
    buf_full  = state('Buf_full',  marked=False)

    # ── Plant events ──────────────────────────────────────────────────────────
    e1 = event('e1', controllable=True)    # start M1
    e2 = event('e2', controllable=False)   # M1 finishes
    e3 = event('e3', controllable=True)    # start M2
    e4 = event('e4', controllable=False)   # M2 finishes

    # ── Spec events (same names — UltraDES synchronises by name) ─────────────
    e2_s = event('e2', controllable=False)
    e3_s = event('e3', controllable=True)

    # ── Plant automata ────────────────────────────────────────────────────────
    M1  = dfa([(m1_idle, e1, m1_busy),
               (m1_busy, e2, m1_idle)], m1_idle, 'M1')
    M2  = dfa([(m2_idle, e3, m2_busy),
               (m2_busy, e4, m2_idle)], m2_idle, 'M2')

    # ── Specification automaton ───────────────────────────────────────────────
    # Buffer: M1 can only finish (e2) when buffer is empty;
    #         M2 can only start (e3) when buffer is full.
    Buf = dfa([(buf_empty, e2_s, buf_full),
               (buf_full,  e3_s, buf_empty)], buf_empty, 'Buf')

    plants      = [M1, M2]
    specs       = [Buf]
    spec_groups = [[Buf]]                         # 1 spec → 1 group
    sim_seq     = ['e1', 'e2', 'e3', 'e4']

    return plants, specs, spec_groups, sim_seq


# ═══════════════════════════════════════════════════════════════════════════════
# EXTENDED SMALL FACTORY
# ═══════════════════════════════════════════════════════════════════════════════
#
#   M1 ──a1──► busy ──b1──► idle     (a=start, b=finish)
#   M2 ──a2──► busy ──b2──► idle
#   M3 ──a3──► busy ──b3──► idle
#   B1: empty ──b1──► full ──a2──► empty  (buffer between M1 and M2)
#   B2: empty ──b2──► full ──a3──► empty  (buffer between M2 and M3)
#
#   Controllable : a1, a2, a3
#   Conflict     : B1 uses {b1,a2}, B2 uses {b2,a3} → disjoint → no conflict

def build_extended_small_factory():
    # ── States ────────────────────────────────────────────────────────────────
    m1i = state('M1_idle', True);  m1b = state('M1_busy', False)
    m2i = state('M2_idle', True);  m2b = state('M2_busy', False)
    m3i = state('M3_idle', True);  m3b = state('M3_busy', False)
    b1e = state('B1_empty', True); b1f = state('B1_full', False)
    b2e = state('B2_empty', True); b2f = state('B2_full', False)

    # ── Plant events ──────────────────────────────────────────────────────────
    a1 = event('a1', controllable=True);  b1 = event('b1', controllable=False)
    a2 = event('a2', controllable=True);  b2 = event('b2', controllable=False)
    a3 = event('a3', controllable=True);  b3 = event('b3', controllable=False)

    # ── Spec events ───────────────────────────────────────────────────────────
    b1_s = event('b1', controllable=False); a2_s = event('a2', controllable=True)
    b2_s = event('b2', controllable=False); a3_s = event('a3', controllable=True)

    # ── Plant automata ────────────────────────────────────────────────────────
    M1 = dfa([(m1i, a1, m1b), (m1b, b1, m1i)], m1i, 'M1')
    M2 = dfa([(m2i, a2, m2b), (m2b, b2, m2i)], m2i, 'M2')
    M3 = dfa([(m3i, a3, m3b), (m3b, b3, m3i)], m3i, 'M3')

    # ── Specification automata ────────────────────────────────────────────────
    B1 = dfa([(b1e, b1_s, b1f), (b1f, a2_s, b1e)], b1e, 'B1')
    B2 = dfa([(b2e, b2_s, b2f), (b2f, a3_s, b2e)], b2e, 'B2')

    plants      = [M1, M2, M3]
    specs       = [B1, B2]
    spec_groups = [[B1], [B2]]                    # disjoint alphabets → separate groups
    sim_seq     = ['a1', 'b1', 'a2', 'b2', 'a3', 'b3']

    return plants, specs, spec_groups, sim_seq


# ═══════════════════════════════════════════════════════════════════════════════
# FLEXIBLE MANUFACTURING SYSTEM  (Queiroz & Cury 2000)
# ═══════════════════════════════════════════════════════════════════════════════
#
# Plants  : C1, C2, Mill, Lathe, Robot, AM (Assembly Machine), C3, PD
# Specs   : E1 … E8  (buffer/routing constraints)
#
# Event naming convention:  XY
#   X = machine number (1=C1, 2=C2, 3=Robot, 4=Mill, 5=Lathe,
#                       6=AM, 7=C3, 8=PD)
#   Y = 1 (start, controllable), 2+ (finish, uncontrollable)
#
# Conflict resolution:
#   E7 and E8 share events through the plant (Robot, C3, PD, AM).
#   They are composed in parallel (E78 = E7 ∥ E8) before synthesis,
#   which resolves the conflict.

def build_fms():
    def s(name, marked=True):
        return state(name, marked)

    def e(name, ctrl):
        return event(name, controllable=ctrl)

    # ── Plants ────────────────────────────────────────────────────────────────
    # Simple two-state machines: idle ──start──► busy ──finish──► idle

    c1_0 = s('c1_0'); c1_1 = s('c1_1', False)
    C1 = dfa([(c1_0, e('11',True), c1_1), (c1_1, e('12',False), c1_0)], c1_0, 'C1')

    c2_0 = s('c2_0'); c2_1 = s('c2_1', False)
    C2 = dfa([(c2_0, e('21',True), c2_1), (c2_1, e('22',False), c2_0)], c2_0, 'C2')

    mi_0 = s('mi_0'); mi_1 = s('mi_1', False)
    Mill = dfa([(mi_0, e('41',True), mi_1), (mi_1, e('42',False), mi_0)], mi_0, 'Mill')

    pd_0 = s('pd_0'); pd_1 = s('pd_1', False)
    PD = dfa([(pd_0, e('81',True), pd_1), (pd_1, e('82',False), pd_0)], pd_0, 'PD')

    # Lathe: two possible operations (51/52 = op A,  53/54 = op B)
    la_0 = s('la_0'); la_1 = s('la_1', False); la_2 = s('la_2', False)
    Lathe = dfa([
        (la_0, e('51',True),  la_1), (la_1, e('52',False), la_0),
        (la_0, e('53',True),  la_2), (la_2, e('54',False), la_0),
    ], la_0, 'Lathe')

    # C3: two possible routes (71/72 = route A,  73/74 = route B)
    c3_0 = s('c3_0'); c3_1 = s('c3_1', False); c3_2 = s('c3_2', False)
    C3 = dfa([
        (c3_0, e('71',True),  c3_1), (c3_1, e('72',False), c3_0),
        (c3_0, e('73',True),  c3_2), (c3_2, e('74',False), c3_0),
    ], c3_0, 'C3')

    # Robot: five possible operations (31-39/30)
    r0=s('r0'); r1=s('r1',False); r2=s('r2',False)
    r3=s('r3',False); r4=s('r4',False); r5=s('r5',False)
    Robot = dfa([
        (r0, e('31',True), r1), (r1, e('32',False), r0),
        (r0, e('33',True), r2), (r2, e('34',False), r0),
        (r0, e('35',True), r3), (r3, e('36',False), r0),
        (r0, e('37',True), r4), (r4, e('38',False), r0),
        (r0, e('39',True), r5), (r5, e('30',False), r0),
    ], r0, 'Robot')

    # AM (Assembly Machine): 4 states, two assembly paths
    a0=s('a0'); a1=s('a1',False); a2=s('a2',False); a3=s('a3',False)
    AM = dfa([
        (a0, e('61',True),  a1),
        (a1, e('63',True),  a2), (a2, e('64',False), a0),  # path A
        (a1, e('65',True),  a3), (a3, e('66',False), a0),  # path B
    ], a0, 'AM')

    plants = [C1, C2, Mill, Lathe, Robot, AM, C3, PD]

    # ── Specifications ────────────────────────────────────────────────────────
    # Each spec is a buffer constraint: machine X deposits (uncontrollable finish)
    # then machine Y picks up (controllable start).
    # State 0 = buffer empty, State 1 = buffer full.

    # E1: C1 deposits (12) → Robot picks up (31)
    E1 = dfa([(s('E1_0'),       e('12',False), s('E1_1',False)),
              (s('E1_1',False), e('31',True),  s('E1_0'))],  s('E1_0'), 'E1')

    # E2: C2 deposits (22) → Robot picks up (33)
    E2 = dfa([(s('E2_0'),       e('22',False), s('E2_1',False)),
              (s('E2_1',False), e('33',True),  s('E2_0'))],  s('E2_0'), 'E2')

    # E3: Robot deposits (32) → Mill picks up (41); Mill deposits (42) → Robot picks up (35)
    e3_0=s('E3_0'); e3_1=s('E3_1',False); e3_2=s('E3_2',False)
    E3 = dfa([
        (e3_0, e('32',False), e3_1), (e3_1, e('41',True), e3_0),
        (e3_0, e('42',False), e3_2), (e3_2, e('35',True), e3_0),
    ], e3_0, 'E3')

    # E4: Robot deposits (34) → Lathe picks up (51 or 53); Lathe deposits (52 or 54) → Robot picks up (37 or 39)
    e4_0=s('E4_0'); e4_1=s('E4_1',False); e4_2=s('E4_2',False); e4_3=s('E4_3',False)
    E4 = dfa([
        (e4_0, e('34',False), e4_1),
        (e4_1, e('51',True),  e4_0), (e4_1, e('53',True),  e4_0),
        (e4_0, e('52',False), e4_2), (e4_2, e('37',True),  e4_0),
        (e4_0, e('54',False), e4_3), (e4_3, e('39',True),  e4_0),
    ], e4_0, 'E4')

    # E5: Robot deposits (36) → AM picks up (61)
    E5 = dfa([(s('E5_0'),       e('36',False), s('E5_1',False)),
              (s('E5_1',False), e('61',True),  s('E5_0'))],  s('E5_0'), 'E5')

    # E6: Robot deposits (38) → AM picks up (63)
    E6 = dfa([(s('E6_0'),       e('38',False), s('E6_1',False)),
              (s('E6_1',False), e('63',True),  s('E6_0'))],  s('E6_0'), 'E6')

    # E7: buffer B7 — two paths:
    #   path 1: Robot deposits (30) → C3 picks up (71)
    #   path 2: C3 deposits   (74) → AM  picks up (65)
    e7_0=s('E7_0'); e7_1=s('E7_1',False); e7_2=s('E7_2',False)
    E7 = dfa([
        (e7_0, e('30',False), e7_1), (e7_1, e('71',True), e7_0),
        (e7_0, e('74',False), e7_2), (e7_2, e('65',True), e7_0),
    ], e7_0, 'E7')

    # E8: buffer B8 — two paths:
    #   path 1: C3 deposits (72) → PD  picks up (81)
    #   path 2: PD deposits (82) → C3  picks up (73)
    e8_0=s('E8_0'); e8_1=s('E8_1',False); e8_2=s('E8_2',False)
    E8 = dfa([
        (e8_0, e('72',False), e8_1), (e8_1, e('81',True), e8_0),
        (e8_0, e('82',False), e8_2), (e8_2, e('73',True), e8_0),
    ], e8_0, 'E8')

    # E7 and E8 share events through the plant (Robot, C3, AM, PD).
    # Synthesising them separately would raise "Conflicting Supervisors".
    # Solution: compose them in parallel first → single combined spec E78.
    E78 = parallel_composition(E7, E8)

    specs       = [E1, E2, E3, E4, E5, E6, E78]
    spec_groups = [[E1], [E2], [E3], [E4], [E5], [E6], [E78]]

    # Verified admissible against the synthesised supervisors (both the full
    # and the reduced local-modular families), covers all 31 events, and
    # returns to the initial state so it can be looped.
    #
    # The previous hand-written sequence fired '39' at step 9 without ever
    # running the Lathe. E4 only permits '39' after '54', so the supervisor
    # disabled it and every later step was downstream of that break.
    # Cell 6b now checks this automatically.
    sim_seq = ['21','11','12','31','32','41','22','42','33','34','35',
               '53','54','36','39','61','30','71','72','81','82','73',
               '74','65','66','11','21','12','31','32','41','42','35',
               '36','22','61','33','34','51','52','37','38','63','64']

    return plants, specs, spec_groups, sim_seq

# ═══════════════════════════════════════════════════════════════════════════════
# LINEAR CLUSTER TOOL  (PlanningDES, Problems/CusterTool.cs)
# ═══════════════════════════════════════════════════════════════════════════════
#
# Cluster i has a robot R_i and a processing chamber C_i; neighbouring clusters
# exchange wafers through a one-place buffer. A wafer goes from the load lock
# through every chamber and back. PlanningDES names the events "i|k"; here they
# are "ik", numbered like the FMS (odd = controllable, even = uncontrollable):
#
#   i1  R_i picks from the load lock (i = 1) or from the buffer B_{i-1,i}
#   i2  R_i drops the wafer into C_i
#   i7  C_i starts          i8  C_i finishes
#   i5  R_i picks from C_i
#   i6  R_i drops into B_{i,i+1}                (not in the last cluster)
#   i3  R_i picks a returning wafer from B_{i,i+1}   (not in the last cluster)
#   i4  R_i drops into the load lock (i = 1) or into B_{i-1,i}
#
# Specifications: E_i (C_i is loaded only when empty and unloaded before it is
# loaded again) and E_{i,i+1} (the buffer holds one wafer, going or returning).
#
# One supervisor per specification gives conflicting supervisors. Checked over
# EVERY partition of the specifications for 2, 3 and 4 clusters, the only
# nonconflicting grouping keeps E_1 alone and composes all the others, so the
# local modular family has two supervisors: 10 + 18, 10 + 167 and 10 + 1 661
# states, against 45, 419 and 4 184 states for the monolithic supervisor.

def build_cluster_tool(nc):
    def states(prefix, k):
        return [state(f'{prefix}{j}', j == 0) for j in range(k)]

    plants, chamber_specs, buffer_specs = [], [], []
    for i in range(1, nc + 1):
        e = {k: event(f'{i}{k}', controllable=(k % 2 == 1)) for k in range(1, 9)}
        r = states(f'R{i}_', 4)
        if i != nc:
            R = dfa([(r[0], e[1], r[1]), (r[1], e[2], r[0]),
                     (r[0], e[3], r[2]), (r[2], e[4], r[0]),
                     (r[0], e[5], r[3]), (r[3], e[6], r[0])], r[0], f'R{i}')
        else:   # the last cluster has no buffer after it
            R = dfa([(r[0], e[1], r[1]), (r[1], e[2], r[0]),
                     (r[0], e[5], r[2]), (r[2], e[4], r[0])], r[0], f'R{i}')
        c = states(f'C{i}_', 2)
        C = dfa([(c[0], e[7], c[1]), (c[1], e[8], c[0])], c[0], f'C{i}')
        q = states(f'E{i}_', 3)
        E = dfa([(q[0], e[2], q[1]), (q[1], e[7], q[0]),
                 (q[0], e[8], q[2]), (q[2], e[5], q[0])], q[0], f'E{i}')
        plants += [R, C]
        chamber_specs.append(E)
    for i in range(1, nc):
        q = states(f'E{i}{i + 1}_', 3)
        buffer_specs.append(dfa([
            (q[0], event(f'{i}6', False),     q[1]), (q[1], event(f'{i + 1}1', True), q[0]),
            (q[0], event(f'{i + 1}4', False), q[2]), (q[2], event(f'{i}3', True),     q[0]),
        ], q[0], f'E{i}_{i + 1}'))

    E1   = chamber_specs[0]
    rest = buffer_specs[0]
    for E in buffer_specs[1:] + chamber_specs[1:]:
        rest = parallel_composition(rest, E)

    specs       = [E1, rest]
    spec_groups = [[E1], [rest]]

    # Two wafers, each through every event, interleaved; found by a seeded
    # random walk on the monolithic supervisor and checked by Cell 6b.
    sim_seq = {
        2: ['11','12','17','18','15','16','21','22','27','11','12','28','17','18',
            '25','24','13','14','15','16','21','22','27','28','25','24','13','14'],
        3: ['11','12','17','18','15','16','21','22','27','11','12','28','17','18',
            '25','15','26','16','21','31','32','22','37','38','35','27','34','28',
            '23','24','13','14','25','26','31','32','37','38','35','34','23','24',
            '13','14'],
        4: ['11','12','17','18','15','16','21','22','27','11','12','28','17','18',
            '25','15','26','16','21','31','32','22','37','38','35','27','36','41',
            '42','28','25','26','47','31','48','45','32','44','33','34','23','24',
            '13','37','14','38','35','36','41','42','47','48','45','44','33','34',
            '23','24','13','14'],
    }.get(nc)   # docker_des: None for 5 and 6 clusters; make_header.py draws one (Cell 6b)

    return plants, specs, spec_groups, sim_seq

# ── Problem registry ──────────────────────────────────────────────────────────
PROBLEMS = {
    'small_factory':          build_small_factory,
    'extended_small_factory': build_extended_small_factory,
    'fms':                    build_fms,
    'cluster_tool_2':         lambda: build_cluster_tool(2),
    'cluster_tool_3':         lambda: build_cluster_tool(3),
    'cluster_tool_4':         lambda: build_cluster_tool(4),
    'cluster_tool_5':         lambda: build_cluster_tool(5),   # docker_des
    'cluster_tool_6':         lambda: build_cluster_tool(6),   # docker_des
}

