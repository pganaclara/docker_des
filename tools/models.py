"""models.py — the plants and specifications of the UltraDES notebook of PHE-SCT
(notebook/generator_ultrades.ipynb, cell 4), without UltraDES.

build(problem) returns (plants, specs, agent_of): agent_of(event) names the
component (machine, robot, chamber) whose actuator the event commands; the
localized controllers of an event are deployed with its agent.
"""

from des import dfa, sync


def _ctrl(names):
    """Odd last digit: controllable (the notebook's convention)."""
    return {e for e in names if int(e[-1]) % 2 == 1}


def build_fms():
    def two(name, a, b, pre):
        return dfa(name, [(f"{pre}0", a, f"{pre}1"), (f"{pre}1", b, f"{pre}0")], f"{pre}0", {f"{pre}0"}, _ctrl([a, b]))

    C1 = two("C1", "11", "12", "c1_")
    C2 = two("C2", "21", "22", "c2_")
    Mill = two("Mill", "41", "42", "mi_")
    PD = two("PD", "81", "82", "pd_")
    Lathe = dfa("Lathe", [("la_0", "51", "la_1"), ("la_1", "52", "la_0"),
                          ("la_0", "53", "la_2"), ("la_2", "54", "la_0")], "la_0", {"la_0"}, _ctrl(["51", "53"]))
    C3 = dfa("C3", [("c3_0", "71", "c3_1"), ("c3_1", "72", "c3_0"),
                    ("c3_0", "73", "c3_2"), ("c3_2", "74", "c3_0")], "c3_0", {"c3_0"}, _ctrl(["71", "73"]))
    Robot = dfa("Robot", [("r0", "31", "r1"), ("r1", "32", "r0"), ("r0", "33", "r2"), ("r2", "34", "r0"),
                          ("r0", "35", "r3"), ("r3", "36", "r0"), ("r0", "37", "r4"), ("r4", "38", "r0"),
                          ("r0", "39", "r5"), ("r5", "30", "r0")], "r0", {"r0"},
                _ctrl(["31", "33", "35", "37", "39"]))
    AM = dfa("AM", [("a0", "61", "a1"), ("a1", "63", "a2"), ("a2", "64", "a0"),
                    ("a1", "65", "a3"), ("a3", "66", "a0")], "a0", {"a0"}, _ctrl(["61", "63", "65"]))
    plants = [C1, C2, Mill, Lathe, Robot, AM, C3, PD]

    def buf(name, a, b):
        return dfa(name, [(f"{name}_0", a, f"{name}_1"), (f"{name}_1", b, f"{name}_0")],
                   f"{name}_0", {f"{name}_0"}, _ctrl([a, b]))

    E1 = buf("E1", "12", "31")
    E2 = buf("E2", "22", "33")
    E3 = dfa("E3", [("E3_0", "32", "E3_1"), ("E3_1", "41", "E3_0"),
                    ("E3_0", "42", "E3_2"), ("E3_2", "35", "E3_0")], "E3_0", {"E3_0"}, _ctrl(["41", "35"]))
    E4 = dfa("E4", [("E4_0", "34", "E4_1"), ("E4_1", "51", "E4_0"), ("E4_1", "53", "E4_0"),
                    ("E4_0", "52", "E4_2"), ("E4_2", "37", "E4_0"),
                    ("E4_0", "54", "E4_3"), ("E4_3", "39", "E4_0")], "E4_0", {"E4_0"},
             _ctrl(["51", "53", "37", "39"]))
    E5 = buf("E5", "36", "61")
    E6 = buf("E6", "38", "63")
    E7 = dfa("E7", [("E7_0", "30", "E7_1"), ("E7_1", "71", "E7_0"),
                    ("E7_0", "74", "E7_2"), ("E7_2", "65", "E7_0")], "E7_0", {"E7_0"}, _ctrl(["71", "65"]))
    E8 = dfa("E8", [("E8_0", "72", "E8_1"), ("E8_1", "81", "E8_0"),
                    ("E8_0", "82", "E8_2"), ("E8_2", "73", "E8_0")], "E8_0", {"E8_0"}, _ctrl(["81", "73"]))
    E78 = sync(E7, E8, "E78")
    specs = [E1, E2, E3, E4, E5, E6, E78]
    names = {"1": "C1", "2": "C2", "3": "Robot", "4": "Mill", "5": "Lathe", "6": "AM", "7": "C3", "8": "PD"}
    return plants, specs, (lambda e: names[e[0]])


def build_cluster_tool(nc):
    plants, chamber, buffer = [], [], []
    for i in range(1, nc + 1):
        e = {k: f"{i}{k}" for k in range(1, 9)}
        r = [f"R{i}_{j}" for j in range(4)]
        if i != nc:
            R = dfa(f"R{i}", [(r[0], e[1], r[1]), (r[1], e[2], r[0]), (r[0], e[3], r[2]), (r[2], e[4], r[0]),
                              (r[0], e[5], r[3]), (r[3], e[6], r[0])], r[0], {r[0]}, _ctrl(e.values()))
        else:
            R = dfa(f"R{i}", [(r[0], e[1], r[1]), (r[1], e[2], r[0]),
                              (r[0], e[5], r[2]), (r[2], e[4], r[0])], r[0], {r[0]}, _ctrl(e.values()))
        c = [f"C{i}_{j}" for j in range(2)]
        C = dfa(f"C{i}", [(c[0], e[7], c[1]), (c[1], e[8], c[0])], c[0], {c[0]}, _ctrl(e.values()))
        q = [f"E{i}_{j}" for j in range(3)]
        E = dfa(f"E{i}", [(q[0], e[2], q[1]), (q[1], e[7], q[0]), (q[0], e[8], q[2]), (q[2], e[5], q[0])],
                q[0], {q[0]}, _ctrl(e.values()))
        plants += [R, C]
        chamber.append(E)
    for i in range(1, nc):
        q = [f"E{i}{i + 1}_{j}" for j in range(3)]
        ev = [f"{i}6", f"{i + 1}1", f"{i + 1}4", f"{i}3"]
        buffer.append(dfa(f"E{i}_{i + 1}", [(q[0], ev[0], q[1]), (q[1], ev[1], q[0]),
                                            (q[0], ev[2], q[2]), (q[2], ev[3], q[0])],
                          q[0], {q[0]}, _ctrl(ev)))
    rest = buffer[0]
    for E in buffer[1:] + chamber[1:]:
        rest = sync(rest, E)
    rest.name = "Erest"
    specs = [chamber[0], rest]
    return plants, specs, (lambda e: f"cluster{e[0]}")


def build(problem):
    if problem == "fms":
        return build_fms()
    if problem.startswith("cluster_tool_"):
        return build_cluster_tool(int(problem.rsplit("_", 1)[1]))
    raise ValueError(problem)
