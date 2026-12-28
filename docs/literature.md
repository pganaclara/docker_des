# Literature review: distributed DES supervisors in containers

This document gathers the literature behind `docker_des`: supervisors of
Supervisory Control Theory with an encrypted state, one container per node, talking
over UDP, with the protocol of [PHE-SCT](https://github.com/lacsed/PHE-SCT) taken
from two boards to N nodes. It is organized to answer three questions:

1. **How is this usually done?** (§1–§6)
2. **Which gap does this work fill?** (§7)
3. **What can each claim of the work rest on, and which experiments does the
   literature expect to see?** (§8–§9)

The numbered references `[n]` are at the end.

> **The results** are in [`results.md`](results.md) and the protocol in
> [`architecture.md`](architecture.md); how they stand in the literature, in §8–§9
> below.

> **How the references were checked.** Search made in September 2026. In the
> environment where this text was written, the pages of the publishers (IEEE, ACM,
> Elsevier, Springer) and the databases (arXiv, Crossref, Semantic Scholar) were
> blocked. Authors, venue, year, pages and DOI were therefore checked by crossing
> results of search engines, not on the publisher's page. Whatever did not match is
> marked with ⚠. **Check each DOI at the source.** References [14]–[16], [26],
> [28], [29] and [33]–[36] had already been verified in
> `esp32_crypto/docs/code-explained.md` and were reused from there.

---

## One-page summary

| line of research | what is usually done | key references |
|---|---|---|
| **Industrial control in containers** ("virtual PLC") | PLC control logic (IEC 61131/61499) packed in containers on an edge platform. Latency, jitter and deadline misses are measured against the physical PLC, with Linux PREEMPT_RT and bridge, host or macvlan networks. The typical conclusion is that it works for cycles in the ms range (soft real time), with a small overhead. | [1]–[11] |
| **Distributed and networked supervisory control** | Theory: supervisor localization, delay robustness, conditions of networked controllability and observability with delay and loss. Implementation: supervisors in PLCs, validated with hardware-in-the-loop. | [14]–[25] |
| **Encrypted control** | Controllers (almost always continuous, linear) evaluated on data encrypted with homomorphic schemes, ElGamal included, since 2015. | [26]–[29] |
| **Emulated network testbeds** | Nodes as processes or containers on one machine, the network emulated with Linux namespaces and `netem`. | [30]–[32] |
| **Reproducibility** | A Docker image as the artifact that fixes the environment of the experiment. | [12], [13] |

**The gap (§7):** no published work was found that runs *supervisors of Supervisory
Control Theory (Ramadge–Wonham)* in containers, let alone with the state of the
supervisor encrypted. The closest neighbours are Schouten et al. [22] (distributed
supervisors, with delay, but in PLCs) and the virtual PLC line [9]–[11] (containers,
but running IEC 61131 logic, not synthesized supervisors).

---

## 1. Industrial control in containers: how it is done

**Origin.** The idea of taking the control logic out of the physical PLC and putting
it in containers comes from the automation industry. Goldschmidt and
Hauck-Stattelmann (ABB) [1] proposed software containers as the deployment unit of a
multipurpose controller, with two goals: emulating legacy PLC code and deploying new
functions flexibly. The journal version [2] details the architecture, in which each
subsystem is in an isolated container inside the controller. Moga, Sivanthi and
Franke [3] asked the feasibility question ("*are we there yet?*") for Docker with
real-time requirements.

**Architectures.** Tasci, Melcher and Verl [4] modularize real-time control
applications with containers, message passing and a hardware abstraction layer, which
is the same pattern as in this repository (engine ↔ transport ↔ platform). Telschig,
Schönberger and Knapp [5] deal specifically with **distributed** and dependable
embedded applications in containers (LXC), with time criticality from hard real time
to none.

**Determinism and the cloud.** Hofer et al. [6] show, with dedicated latency tests,
that running time-critical control in containers on an IaaS platform is feasible, as
long as the system is configured for it (real-time kernel, CPU isolation).

**Surveys.** Struhár et al. [7] systematically surveyed how the community brings
real-time properties to containers. They later proposed the orchestration of
real-time containers (REACT) [8]. Queiroz et al. [9] (ACM Computing Surveys, 2023) is
the most recent and complete systematic review of container virtualization in
real-time industrial systems. **It is the reference to cite to place the work in this
line.**

**Virtual PLC (vPLC), the current state.** Gaffurini et al. [10] evaluate
containerized virtual PLCs on an edge platform exchanging data with machines,
controllers and supervisors (M2M). The conclusion is that the vPLC matches the real
PLC in switching and response time for applications below 10 ms, but the IP stack
adds delays. Ben Kebaier et al. [11] compare Docker and Podman running CODESYS and
OpenPLC with PREEMPT_RT, and Podman proves more predictable without fine tuning.

**Cost of the container.** Felter et al. [12] show that containers perform as well as
or better than virtual machines in almost every case: isolation by namespaces does not
put a hypervisor in between.

**What this means for this work.**

- The choice "one controller = one container" is the established practice [1], [2],
  [9], [10]. Here it becomes "the controllers of one plant component = one container".
- The metric that this literature asks for is **time**: latency, jitter and deadline
  misses. Here the time per step and per event is measured and, with the timers, how
  many uncontrollable events are late ([`results.md`](results.md)). These are times of
  containers that share one host with a generic kernel, not of boards nor of a PLC. Any
  real-time claim would need PREEMPT_RT and isolated CPUs [6], [9], [11].

---

## 2. Distributed and networked supervisory control: how it is done

**Foundations.** The Supervisory Control Theory (SCT) of Ramadge and Wonham [14]
synthesizes supervisors that are correct by construction, given a plant and a
specification. **Decentralized** control [15] studies when agents with a partial view
can decide correctly (co-observability). The **local modular** control of de Queiroz
and Cury [16] synthesizes a small supervisor per specification instead of a monolithic
one, which is exactly the decomposition that the FMS uses (7 supervisors) and that this
repository distributes. The reference textbook is Cassandras and Lafortune [26].

**Supervisor localization.** Cai and Wonham [18] propose the top-down approach: the
global supervisor is synthesized and then *localized* into local controllers, one per
agent. This is what this repository uses: UltraDES localizes each local modular
supervisor per plant component, and each controller runs in the container of its
component. As the encrypted state can only be moved, the controllers are then filtered
until every event is injective ([`architecture.md`](architecture.md) §2).

**Delay and loss in the communication.** This is the problem that appears when the
supervisors leave a PLC and go to a network:

- Zhang et al. [19] define **delay robustness**: distributed controllers whose behavior
  with delay is logically equivalent to that without delay, with a computational test
  to verify it.
- Lin [20] studies **networked** discrete event systems with delays and losses in
  observation and control, and gives conditions for the existence of a supervisor.
- Zhu et al. [21] give the overview (2023) of networked supervisory control with
  imperfect channels (delay, loss, out of order), classifying the arrangements as
  centralized, decentralized and distributed. **It is the best entry point to this
  line.**
- Hou and Li [23] (preprint) give necessary and sufficient conditions for distributed
  nonblocking control with delays and losses: networked controllability, networked
  joint observability and language closure.

**Actual distributed implementation.** Schouten et al. [22] is the closest work: they
distribute a synthesized supervisor (dependency matrices + localization), implement it
in real controllers with communication delay and use **mutual exclusion algorithms** to
make the distributed supervisor robust to delay, validating it with
hardware-in-the-loop. Here the problem does not appear in the same way: node0 is the
only one that fires events, and it fires the next one only when every node has answered
the previous one.

**What this means for this work.**

- The events are totally ordered by node0, and the next one waits for the rows and the
  records of every node. Delay and loss therefore lengthen the step but do not change
  the order that each controller sees, and the conditions of [19]–[21], [23] are not
  needed. The price is that there is no concurrency between events.
- A lost frame is asked for again. With 5 % and 10 % loss all decisions were right, with
  longer steps ([`results.md`](results.md)).
- Distributing divides the cryptographic work among the nodes; the step is limited by
  the node with the most rows, as Amdahl's law predicts [43].

---

## 3. Supervisors in real controllers: how they are implemented

There is a long way between the synthesized automaton and the code that runs. Fabian and
Hellgren [24] pointed out early the gap between the abstract supervisor and its physical
implementation in a PLC (signals, simultaneity, events "lost" between scan cycles). de
Queiroz and Cury [17] implemented the local modular control of a manufacturing cell in a
PLC, the direct Brazilian reference, from UFSC, for the same kind of problem. Today the
whole cycle (modeling → synthesis → simulation → PLC code generation) is covered by
tools such as Eclipse ESCET [25].

**For this work:** `docker_des` skips the PLC and runs the supervisor as data (tables
generated by UltraDES) in a generic engine, compiled once per problem. This is a
difference in approach from [17], [24], [25] that is worth making explicit.

---

## 4. Encrypted control

Kogiso and Fujita [27] introduced (CDC 2015) the idea of **encrypting the controller**
with homomorphic schemes, RSA and **ElGamal**, so that the control device only sees
scrambled parameters and signals. Schulze Darup et al. [28] and the survey by Schlüter,
Binfet and Schulze Darup [29] organize the area in generations: partially homomorphic
schemes (Paillier, ElGamal) and then lattice-based ones (BFV, CKKS). Almost all of this
literature is about **linear continuous control**. PHE-SCT, and `docker_des` here, apply
additive ElGamal on an elliptic curve to **discrete event supervisors**, where the
decision is Boolean and a zero test is enough, with no discrete logarithm.

**For this work:** the key of each node's cells is split between the node and the plant,
so no node decrypts alone, and the state is never decrypted: only the sum that says
whether an event is allowed.

---

## 5. Emulated network testbeds

Running several nodes on one machine, each in its own network namespace, is the
technique of Mininet [31]. Containernet [32] extended Mininet to use Docker containers as
hosts. Linux `netem` [30] injects delay, jitter, loss and reordering in interfaces, and is
what is used to emulate a Wi-Fi or WAN link over a virtual network.

**For this work:** `compose.yaml` is a testbed in the same spirit, with up to 17
containers on one bridge. Multicast works between containers on the same bridge, but not
in overlay networks (Swarm/Kubernetes), where VXLAN does not replicate multicast
([moby/libnetwork#552](https://github.com/moby/libnetwork/issues/552)). Frame loss is made
by the node itself (`DES_LOSS_PCT`), without `netem`. Old WSL 2 kernels do not come with
`sch_netem` ([microsoft/WSL#6065](https://github.com/microsoft/WSL/issues/6065)); a
current one (September 2026) has it as a module.

---

## 6. Reproducibility

Boettiger [13] argues that the Docker image is the artifact that lets others run a
computational experiment again, because it fixes the system, the libraries and the
versions. Here that means: Ubuntu 26.04 LTS as the base, mbedTLS 3.6.5 (the same 3.6 LTS
branch that ESP-IDF 5.5 uses on the boards [41]), `BUILD_INFO` written inside the image,
the hashes of the copied files checked at build time (`engine/SHA256SUMS`), and scenarios
as versioned files.

---

## 7. The gap

Crossing the lines above:

| work | SCT supervisor | distributed over a network | in a container | encrypted state |
|---|---|---|---|---|
| vPLC [9]–[11] | no (IEC 61131 logic) | sometimes | **yes** | no |
| Schouten et al. [22] | **yes** | **yes** | no (PLC / HIL) | no |
| networked SCT [19]–[21], [23] | **yes** | **yes** (theory) | no | no |
| encrypted control [27]–[29] | no (continuous control) | yes | sometimes | **yes** |
| PHE-SCT | **yes** (monolithic) | between two boards | no | **yes** |
| **`docker_des`** | **yes** | **yes** (1 to 16 nodes) | **yes** | **yes** |

No work was found that fills all four columns. The search was broad but not exhaustive: it
is worth repeating it in Scopus/IEEE Xplore with terms such as
`"supervisory control" AND (container OR Docker OR Kubernetes)`.

---

## 8. What each claim of the work rests on

| claim | evidence | literature |
|---|---|---|
| One controller per container is a legitimate way to deploy control | `compose.yaml`, scenarios `*-loc-pl-*` | [1], [2], [5], [9] |
| Distribution preserves the behavior of the monolithic supervisor | verification in UltraDES and in `tools/check/check.py`; all decisions equal to those of the supervisor in the clear | [14], [16], [18] |
| Distributing speeds it up, up to the limit of the busiest node | tables `base` and `scale` of [`results.md`](results.md) | [18], [22]; [43] |
| Frame loss does not change the decisions | table `loss` | [20], [21], [33] |
| UDP is enough as a transport | end-to-end reliability in the protocol; multicast | [33], [36] |
| Encrypting distributed supervisors is feasible | all the runs, with P-256 | [27]–[29] |

---

## 9. Experiments that the literature expects, and what has been done

| question | line that asks it | status | how to measure it with this repository |
|---|---|---|---|
| Scalability in the number of nodes | distributed SCT [18], [22] | done: 1 to 16 nodes | `scripts/run-all.sh scale` |
| Deadlines | vPLC [9]–[11] | partial: late uncontrollable events; no PREEMPT_RT | `scripts/run-all.sh plants` |
| Robustness to loss | networked SCT [20], [21] | done: 5 % and 10 % | `scripts/run-all.sh loss` |
| Equivalence with the monolithic supervisor | SCT [16] | done: ct2 to ct5 and FMS | `python3 tools/check/check.py` |
| Robustness to delay | [19], [22] | not done | — |
| Overhead of the container | [3], [12] | not done with this engine | — |

---

## References

**Containers in automation and control**

1. Goldschmidt, T., & Hauck-Stattelmann, S. (2016). Software containers for
   industrial control. *42nd Euromicro Conference on Software Engineering and
   Advanced Applications (SEAA)*, 258–265.
2. Goldschmidt, T., Hauck-Stattelmann, S., Malakuti, S., & Grüner, S. (2018).
   Container-based architecture for flexible industrial control applications.
   *Journal of Systems Architecture*, 84, 28–36.
   doi:10.1016/j.sysarc.2018.03.002
3. Moga, A., Sivanthi, T., & Franke, C. (2016). OS-level virtualization for
   industrial automation systems: are we there yet? *Proc. 31st ACM Symposium
   on Applied Computing (SAC '16)*. doi:10.1145/2851613.2851737
4. Tasci, T., Melcher, J., & Verl, A. (2018). A container-based architecture
   for real-time control applications. *IEEE Int. Conf. on Engineering,
   Technology and Innovation (ICE/ITMC)*.
5. Telschig, K., Schönberger, A., & Knapp, A. (2018). A real-time container
   architecture for dependable distributed embedded applications. *IEEE 14th
   Int. Conf. on Automation Science and Engineering (CASE)*, 1367–1374.
   doi:10.1109/COASE.2018.8560546
6. Hofer, F., Sehr, M. A., Sangiovanni-Vincentelli, A., & Russo, B. (2021).
   Industrial control via application containers: Maintaining determinism in
   IAAS. *Systems Engineering* (Wiley). doi:10.1002/sys.21590 · arXiv:2005.01890.
   ⚠ author list: some sources omit M. A. Sehr; to be checked.
7. Struhár, V., Behnam, M., Ashjaei, M., & Papadopoulos, A. V. (2020).
   Real-time containers: A survey. *2nd Workshop on Fog Computing and the IoT
   (Fog-IoT 2020)*, OASIcs 80, 7:1–7:9. doi:10.4230/OASIcs.Fog-IoT.2020.7
8. Struhár, V., Craciunas, S. S., Ashjaei, M., Behnam, M., & Papadopoulos,
   A. V. (2021). REACT: Enabling real-time container orchestration. *26th IEEE
   Int. Conf. on Emerging Technologies and Factory Automation (ETFA)*.
   doi:10.1109/ETFA45728.2021.9613685
9. Queiroz, R., Cruz, T., Mendes, J., Sousa, P., & Simões, P. (2023).
   Container-based virtualization for real-time industrial systems—A
   systematic review. *ACM Computing Surveys*. doi:10.1145/3617591
10. Gaffurini, M., Bellagente, P., Depari, A., Flammini, A., Sisinni, E., &
    Ferrari, P. (2024). Virtual PLC in industrial edge platform: Performance
    evaluation of supervision and control communication. *IEEE Transactions on
    Instrumentation and Measurement*, 73. (IEEE Xplore 10449455)
11. Ben Kebaier, N., et al. (2025). Real-time performance evaluation of
    containerized virtual PLCs: A comparative study of Docker and Podman for
    industrial automation. *IEEE conference, Oct. 2025* (IEEE Xplore 11229890).
    ⚠ co-authors and conference name not confirmed.
12. Felter, W., Ferreira, A., Rajamony, R., & Rubio, J. (2015). An updated
    performance comparison of virtual machines and Linux containers. *IEEE
    Int. Symp. on Performance Analysis of Systems and Software (ISPASS)*,
    171–172.
13. Boettiger, C. (2015). An introduction to Docker for reproducible
    research. *ACM SIGOPS Operating Systems Review*, 49(1), 71–79.
    doi:10.1145/2723872.2723882

**Supervisory control: foundations, distributed, networked**

14. Ramadge, P. J., & Wonham, W. M. (1987). Supervisory control of a class of
    discrete event processes. *SIAM J. Control and Optimization*, 25(1),
    206–230.
15. Rudie, K., & Wonham, W. M. (1992). Think globally, act locally:
    decentralized supervisory control. *IEEE Trans. Automatic Control*, 37(11),
    1692–1708.
16. de Queiroz, M. H., & Cury, J. E. R. (2000). Modular supervisory control of
    large scale discrete event systems. *WODES 2000*, 103–110.
17. de Queiroz, M. H., & Cury, J. E. R. (2002). Synthesis and implementation
    of local modular supervisory control for a manufacturing cell. *6th Int.
    Workshop on Discrete Event Systems (WODES'02)*, Zaragoza, 377–382.
18. Cai, K., & Wonham, W. M. (2010). Supervisor localization: a top-down
    approach to distributed control of discrete-event systems. *IEEE Trans.
    Automatic Control*, 55(3), 605–618.
19. Zhang, R., Cai, K., Gan, Y., et al. (2016). Distributed supervisory
    control of discrete-event systems with communication delay. *Discrete
    Event Dynamic Systems*, 26, 263–293. arXiv:1207.5072
20. Lin, F. (2014). Control of networked discrete event systems: dealing with
    communication delays and losses. *SIAM J. Control and Optimization*,
    52(2), 1276–1298. doi:10.1137/130914942
21. Zhu, Y., Lin, L., Tai, R., et al. (2023). Overview of networked
    supervisory control with imperfect communication channels. *Discrete Event
    Dynamic Systems*, 33, 25–61. doi:10.1007/s10626-022-00368-2
22. Schouten, R. H. J., Moormann, L., van de Mortel-Fronczak, J. M., & Rooda,
    J. E. Synthesis and implementation of distributed supervisory controllers
    with communication delays. *IEEE CASE 2021*, 1268–1275; journal
    version: *IEEE Trans. Automation Science and Engineering*, 20(3),
    1591–1606 (2023). arXiv:2102.09821
23. Hou, Y., & Li, Q. (2023). Distributed nonblocking supervisory control of
    timed discrete-event systems with communication delays and losses.
    arXiv:2308.16545 (preprint; no journal version found).
24. Fabian, M., & Hellgren, A. (1998). PLC-based implementation of
    supervisory control for discrete event systems. *37th IEEE Conf. on
    Decision and Control (CDC)*, vol. 3, 3305–3310. doi:10.1109/CDC.1998.758209
25. Fokkink, W., Goorden, M., Hendriks, D., van Beek, D. A., Hofkamp, A.,
    Reijnen, F., et al. (2023). Eclipse ESCET™: The Eclipse Supervisory
    Control Engineering Toolkit. *TACAS 2023*, LNCS, 44–52.
    doi:10.1007/978-3-031-30820-8_6
26. Cassandras, C. G., & Lafortune, S. (2021). *Introduction to Discrete Event
    Systems* (3rd ed.). Springer.

**Encrypted control**

27. Kogiso, K., & Fujita, T. (2015). Cyber-security enhancement of networked
    control systems using homomorphic encryption. *54th IEEE Conf. on Decision
    and Control (CDC)*, 6836–6843. doi:10.1109/CDC.2015.7403296
28. Schulze Darup, M., Alexandru, A. B., Quevedo, D. E., & Pappas, G. J.
    (2021). Encrypted control for networked systems: An illustrative
    introduction and current challenges. *IEEE Control Systems Magazine*.
    arXiv:2010.00268
29. Schlüter, N., Binfet, P., & Schulze Darup, M. (2023). A brief survey on
    encrypted control: From the first to the second generation and beyond.
    *Annual Reviews in Control*, 56, 100913. doi:10.1016/j.arcontrol.2023.100913

**Network emulation**

30. Hemminger, S. (2005). Network emulation with NetEm. *linux.conf.au 2005*,
    Canberra.
31. Lantz, B., Heller, B., & McKeown, N. (2010). A network in a laptop: rapid
    prototyping for software-defined networks. *9th ACM Workshop on Hot Topics
    in Networks (HotNets-IX)*.
32. Peuster, M., Karl, H., & van Rossem, S. (2016). MeDICINE: Rapid
    prototyping of production-ready network services in multi-PoP
    environments. *IEEE NFV-SDN 2016*, 148–153.
    doi:10.1109/NFV-SDN.2016.7919490 (introduces Containernet)

**Distributed systems (foundations of the protocol)**

33. Saltzer, J. H., Reed, D. P., & Clark, D. D. (1984). End-to-end arguments in
    system design. *ACM Trans. Computer Systems*, 2(4), 277–288.
34. Gray, J. (1978). Notes on data base operating systems. In *Operating
    Systems: An Advanced Course*, LNCS 60. Springer (*two-phase commit*).
35. Rosenkrantz, D. J., Stearns, R. E., & Lewis, P. M. (1978). System level
    concurrency control for distributed database systems. *ACM Trans. Database
    Systems*, 3(2), 178–198 (*wound-wait*).
36. Deering, S. (1989). Host extensions for IP multicasting. RFC 1112.

**Language and tools**

37. Pereira, R., Couto, M., Ribeiro, F., Rua, R., Cunha, J., Fernandes, J. P.,
    & Saraiva, J. (2021). Ranking programming languages by energy efficiency.
    *Science of Computer Programming*, 205, 102609.
38. Eclipse 4diac FORTE, an IEC 61499 runtime in C++ for embedded
    control devices. <https://eclipse.dev/4diac/4diac_forte/>
39. moby/libnetwork, issue #552: multicast in overlay networks.
    <https://github.com/moby/libnetwork/issues/552>
40. Docker, "Install Docker Engine on Ubuntu"
    <https://docs.docker.com/engine/install/ubuntu/>; Microsoft, "systemd
    support in WSL" <https://learn.microsoft.com/windows/wsl/systemd>.
41. Espressif, release notes of ESP-IDF v5.5 (mbedTLS updated to
    3.6.3). <https://github.com/espressif/esp-idf/releases/tag/v5.5>
42. microsoft/WSL, issue #6065: `tc qdisc netem` not available in WSL 2.
    <https://github.com/microsoft/WSL/issues/6065>

**Parallel computing**

43. Amdahl, G. M. (1967). Validity of the single processor approach to
    achieving large scale computing capabilities. *AFIPS Spring Joint Computer
    Conference*, 483–485. doi:10.1145/1465482.1465560
