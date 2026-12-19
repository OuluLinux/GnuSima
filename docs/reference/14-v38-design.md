# 14 v38 implementation design

[← Index](README.md) · Code: `uppsrc/Sima/Psy/` (`Psy.h`, `Psy.cpp`, `V38.cpp`, `PsyDU.cpp`) · Tests: `tests/SimaCheckPsy`, `tests/SimaCheckUC1`

This document records what the psy-v38 phase built, the design decisions where the documents leave the algorithm open **[U]**, and what the acceptance run does and does not show. It writes back into the specification as the AGENTS rule requires: every design choice below is labelled **design**, and the code comment above the module says the same.

## 1. Evidence labels

- **[E]** the value, name or rule is in the archived documents (chapters 04–07 of this directory).
- **[I]** inferred from the documents; the inference is stated.
- **[U]** unknown in the documents; the choice here is a **design**.

## 2. Framework

| Element | Implementation | Evidence |
|---|---|---|
| Module | `Module` (id, name, activation function) | [E] module table, `F<nn>` names (04 §1) |
| Interfaces | `Payload` rows (ids, labels, values, extra), one per `I<a>.<b>` | [E] names (04 §4); row layout **design** |
| Edges | 61 solid edges of the overview figure, `Processor::Connect` (`V38.cpp`) | [E] `overview-functional-model-v38.puml` |
| Stores | DT1 and DT3 are `CyclicStore`; DT2 is a content list (`Repressed`) | [E] 05 §3.1; DT2 as a temporary container is [E] (F06 text) |
| Activation | every module once per cycle, in registration order (fixed) | [E] synchronous cycle (02); order **design** |
| Latency | a message sent in cycle t is readable in t+1 (double-buffered inboxes) | **design**; the docs say "temporal firewall" (07) without a rule |

The 21 dashed "temporal data base" edges of the figure are not interfaces. They are direct access to the DT stores from the context, as the docs describe DT1–DT3 as stores with reserved areas (05 §3.1).

Chain length: a stimulus needs one cycle per hop. A perceived object reaches the environmental image after about 17 cycles (F14 → F46 → F37 → F35 → F45 → F18 → F07 → F19 → F21 → F61). A command reaches the body about 3 cycles after F30 issues it (I2.5 → F31 → F32 → body).

## 3. Module status (42 modules)

Status: **impl** = documented function implemented, with the design choices listed; **pass** = pass-through, because the docs describe it as dummy or it is not exercised by UC1; **partial** = some documented behaviour missing.

| Module | Status | Implementation and design choices |
|---|---|---|
| F01 Sensors metabolism | pass | Hunger from the body (I0.3) to I1.2. |
| F02 Neurosymbolization of needs | pass | |
| F03 Generation of self-preservation drives | impl | **design**: inflow = `HOMEOSTASIS_STOMACH` × hunger, added each cycle to the stomach drive meshes (a tank). |
| F04 Fusion of self-preservation drives | impl | Pleasure = fall in tension against the previous cycle [E: "check whether drive tension was reduced → pleasure"]. |
| F06 Defense mechanisms for drives | partial | Repression only: QoA detached to DT2 (origin F06) when residual unpleasure > `REPRESSION_THRESHOLD`. The other eight defenses listed in 04 are **[U]**. |
| F07 Super-Ego reactive | impl | **design**: conflict = violation × `SUPER_EGO_STRENGTH`. DT3 discharges it if at least `PSYCHIC_ENERGY_THRESHOLD` is available. The rest is unpleasure. |
| F08 Conversion to SP for drive wishes | impl | One goal per drive representative, sorted by QoA [E: 05 §1.3]. Goals are labels, not WPM structures (**design**). |
| F10, F11, F12, F13 Sensors and neurosymbolization | pass | |
| F14 External perception | impl | **design**: a visible object is matched by exact content in LTM, or a new TPM is created. Value = 1/(1+distance). |
| F18 Composition of affects for perception | impl | Sums equal TPM rows, capped at 1 [E: "merge equivalent links", paper]. |
| F19 Defense mechanisms for perception | partial | Repression into DT2 (origin F19). Rule labels from F55 (I5.14) are received but not applied: the docs give no perception-rule catalogue **[U]**. |
| F20 Inner perception (affects) | impl | **design**: feeling = PLEASURE if pleasure ≥ aggregated QoA, else UNPLEASURE. Basic emotion fields are filled. |
| F21 Conversion to SP for perception | impl | Increments the STM time once per cycle [E: 05 §3.2]. Word presentation = NAME association. |
| F23 External perception (focused) | impl | **design**: goals sorted by QoA, boosted ×1.5 when an object is perceived now, top `FOCUS_COUNT` (3) passed. |
| F26 Decision making | impl | **design**: score = QoA × (0.25 + 0.75 × feasibility); top `NUMBER_OF_GOALS_TO_PASS` above `AFFECT_THRESHOLD`. The docs say "select 3 satisfaction demands" [E]. |
| F29 Evaluation of imaginary actions | impl | **design**: score = value × feasibility / (1 + 0.1 × steps). Hysteresis: the plan in progress is kept while it scores ≥ 90 % of the best. The mood input I6.2 is not weighted. |
| F30 Motility control | impl | Decomposes the plan into steps. The head step is popped only when the body reports that same command complete (see §5). |
| F31 Neuro-desymbolization | pass | Docs: "Empty/dummy function" [E]. |
| F32 Actuators | impl | Commands of the cycle are handed to the body (I0.6). |
| F35 Emersion of blocked content | impl | Repressed perception (DT2, origin F19) returns when its object is perceived. |
| F37 Primal repression for perception | pass | Not exercised by UC1. The activation rule (ACTIVATION_THRESHOLD, ACTIVATION_LIMIT) is in 07 §5.2 but its semantics are **[U]**. |
| F39 Seeking system (Libido source) | impl | **design**: constant stream `IMPACT_FACTOR` (0.05) × (1 + erogenous input). |
| F40, F41 Neurosymbolization of libido; Libidostasis | pass | Libidostasis accumulation is done by the DT1 deposit in F43. |
| F43 Separation into partial sexual drives | impl | **design**: libido split over oral, anal, genital, phallic meshes by the F64 split factors (0.25 each). Half of the libido goes to DT1 for F45 and half for F56. |
| F45 Libido discharge | impl | **design**: a perceived object of a drive discharges at most `PERCEPTION_REDUCE_FACTOR` (0.05) × QoA, limited by DT1. The discharge is pleasure. This is hallucinatory satisfaction (paper, F57 concept), not eating. |
| F46 Fusion with memory traces | impl | **design**: spread activation from each perceived TPM (energy 1, threshold `MATCH_THRESHOLD` 0.2). Phantasized plan steps (I5.19) are fused only with a perceived object of the same name. I5.20 is not used. |
| F47 Conversion to primary process | impl | Each distinct plan step becomes an unordered row [E: "remove order from phantasized content"]. |
| F48 Accumulation of affects for drives | impl | Merges the sexual and self-preservation candidates, highest QoA first. |
| F49 Primal repression for drives | pass | Not exercised by UC1 (DP07, **[U]**). |
| F51 Reality check wish fulfilment | impl | **design**: feasibility 1 if an object is perceived now, 0.5 if known but not perceived, 0 if the drive has no object. |
| F52 Generation of imaginary actions | impl | **design**: one plan per drive object: `MOVE_TO X;EAT X` if perceived, else `SEARCH_FOR X;MOVE_TO X;EAT X`. I2.5 feedback and I6.11 refinement are received but their use is **[U]**. |
| F53 Reality check action planning | impl | **design**: plan feasibility = lowest step feasibility (perceived 1, known 0.5, search 0.5, unknown 0). |
| F54 Emersion of blocked drive content | impl | Repressed drive QoA (DT2, origin F06) is added back to its drive mesh [E: "attach repressed contents when association possible"]. |
| F55 Super-Ego proactive | impl | **design**: a rule forbids aggressive QoA above `RULE_THRESHOLD` (0.7). Violations go to F07 (I5.12), the rest to F06 (I5.5). A rule label goes to F19 (I5.14). |
| F56 Desexualization/Neutralization | impl | Algorithm from 05 §5 (see §4). |
| F57 Memory traces for drives | impl | One row per drive: QoA, and the share of its objects currently perceived. |
| F61 Localization | partial | The environmental image is set to the objects perceived now. The paper's learning ("first learning in SiMA") is not implemented [U]. |
| F62 Drive objects and actions | impl | **[I]**: objects are TPMs with a `SATISFIES` association to the drive mesh. The docs give F62 only as "dada" (placeholder). The seed (`config/memories/uc1-seed.json`) gained the link SCHNITZEL ↔ stomach drive. |

## 4. F56 neutralization: the algorithm

The docs (05 §5) give these steps, which are implemented in order:

1. **Reduce drive QoA.** Each drive mesh loses `QoA × rate`, where the rate is `ENERGY_REDUCTION_RATE_SEXUAL` for libido meshes and `ENERGY_REDUCTION_RATE_SELF_PRESERV` otherwise [E: 05 §5 names; keys from 07 §5.2].
2. **Divide the free intensity.** The free intensity goes to the DT3 consumers (F07, F08, F20, F21, F23, F26, F29, F30, F51, F52, F53, F55, F61; [E] 05 §3.1). The share of each is `strength × demand / Σ`, where **demand** is the mean use of the last five cycles (`CyclicStore::Demand`, default 1). The docs say demand is estimated from t−1…t−5 and the priority is strength × demand [E]. The exact division formula is **[U]**; proportional division is a **design**.
3. **Check consumed intensity.** Consumers take their intensity with `CyclicStore::Use`. Use is accounted, but a consumer is never stopped for lack of energy (see §6).
4. **Generate pleasure.** Pleasure = `LIBIDO_GENERATION_RATE` × Σ demand. The docs say "the intensity used in the last iteration" [E]. The mean use is used instead, because the store keeps history rather than the last cycle; **design**.

After each cycle the DT1 and DT3 remainder is redistributed equally over the areas (05 §3.1 "redistributed after each cycle" [E]; equal split [E] for the implementation contract).

## 5. Motility and the feedback loop

The body receives commands about three cycles after F30 issues them. A completion report that only said "done" would therefore advance the plan for a command the body had already finished. The body reports the **command** it completed (`PsyContext::completedCommand`), and F30 pops the head step only when that command equals its head. This is **design**; the docs give no protocol.

## 6. Limits of the design

- **No energy gating.** The docs describe neutralized energy as a limit on how deeply a module can think [E: 06 §1.2]. Here consumption is accounted for only. A starved module still runs.
- **Memory after consumption (fixed in the world phase, [D]).** The docs give no learning rule for eaten objects [U]; SiMA learns only in F61 (paper). Design: when the body reports a successful EAT, every TPM of the eaten type is removed from LTM with `DataStructureStore::Forget`, which also removes the associations pointing at it. For `ConsumedWindow` = 4 cycles, that type is not perceived (F14 skips it) and not planned (F30 drops plan labels that name it), because messages sent before the meal are still in the pipeline. Effect on UC1: the agent eats at step 124, is idle from step 127, and hunger then rises to 0.90 by step 400 with no food left. Known gap: body-state TPMs (e.g. `STOMACH`, created by F14 from I2.4) have no association, so `Validate()` reports them. The docs do not say how body states link to drives. The UC1 test therefore counts only dangling links.
- **Drive satisfaction lags.** After the meal the stomach drive falls only through the reduction rate and a lower inflow. In the UC1 trace it is still 1.13 (sum of two meshes) at the meal and falls slowly.
- **Body.** The body is minimal (stomach, vision, MOVE_TO, SEARCH_FOR, EAT). The world-phase task bodies-sensors (07 §3) is still open.
- **Dummy, development and final variants** (07) are not implemented. Only the final module set exists.
- **Parameter names.** The keys read by the modules are listed in `DefaultDecisionUnitParameters()` (`V38.cpp`). Keys that come from the docs: `F39.IMPACT_FACTOR` (older name in 07; the other name `LIBIDO_IMPACT_FACTOR` is in the contradictions), `F07.SUPER_EGO_STRENGTH`, `F07.PSYCHIC_ENERGY_THRESHOLD`, `F56.ENERGY_REDUCTION_RATE_*`, `F26.NUMBER_OF_GOALS_TO_PASS`, `F26.AFFECT_THRESHOLD`, `F45.PERCEPTION_REDUCE_FACTOR`, `F46.MATCH_THRESHOLD`, `F48.SPLITFACTOR_STOMACH`, `F64.SPLITFACTOR_*`, `F23.FOCUS_COUNT`, `F06/F19.REPRESSION_THRESHOLD`, `F55.RULE_THRESHOLD`, `F56.LIBIDO_GENERATION_RATE`, `F03.HOMEOSTASIS_STOMACH` (the docs give `F03 HOMEOSTASIS_RECTUM` as the pattern [E]). Keys marked "design" have no value in the docs. The defaults are in `config/personality_parameters/decision_unit/default.properties`.

## 7. What the acceptance run shows

Command: `bin/GnuSimaCli -steps 400 -trace` (repository root). The UC1 scenario: Adam (ARSIN) at (40, 40) with the seed memory, one Schnitzel at (150, 150), a 200×200 torus, seed 1.

- The drive reaches the decision: the agent starts searching at step 19 (`cmd=SEARCH_FOR SCHNITZEL`).
- The agent sees the Schnitzel, moves to it, and eats it at step 262 (`cmd=EAT SCHNITZEL done=1 eaten=1`). The meal adds 0.4 to the stomach fill.
- No routing errors. Two runs with the same seed give identical traces. `SimaCheckUC1` asserts this.
- The search before the meal is slow (about 240 steps) because the seeking is a random walk within vision range 60. A faster search is not part of the design.

This shows that the drive → decision → motility → action chain is connected and deterministic. It does not show that the psychic apparatus behaves as SiMA does. The docs give no reference run, and the UC1 acceptance in the plan asks only that the agent eats.
