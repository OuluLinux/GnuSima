# 15. World phase: implementation status and design choices

[← Index](README.md) · Spec: [07 simulator platform](07-simulator-platform.md), [02 architecture](02-architecture.md) · Code: `uppsrc/Sima/World/`, `uppsrc/Sima/Scenario/`, `uppsrc/GnuSimaCli/`

Evidence labels: **[E]** explicit in the docs, **[I]** inferred from the docs, **[D]** design choice made here (the docs give no value or no algorithm). Each design choice is also listed in section 5 so it can be revisited.

## 1. What is implemented

| Area | Status | Code |
|---|---|---|
| 2D field, torus or walls, shortest torus delta | done | `World.h/.cpp` |
| Scheduler phases update / sense / process / execute, then physics, then removal of dead entities, step counter | done | `World::Step` |
| Circle contact physics, weighted push apart, contact list per entity (bump sensor input) | done [D] | `World::ResolveCollisions` |
| Entity base class, stationary flag | done | `WorldEntity` |
| Decision-unit boundary: `SensorData` (temporal firewall), `ActionCommand`, `Feedback` | done | `DecisionUnit.h` |
| Decision units: DUMB, REACTIVE, REMOTE | done [D] | `DecisionUnit.cpp` |
| Decision unit PA (psychoanalytic, v38 apparatus) | done | `Psy/PsyDU.cpp` |
| Animate body (ARSIN, REMOTEBOT): stomach, energy, health, stamina, digestion, starvation | done [E] for stomach, [D] for the rest | `Entities.cpp` |
| Sensors: vision sector, eatable area, bump | done [E] names, [D] shape | `Animate::Sense` |
| Actions: TURN, MOVE, EAT, BITE, SLEEP | done [E] names for TURN/MOVE/EAT/BITE, SLEEP [D] | `Animate::DoAction` |
| Consumables CAKE, SCHNITZEL, CAN; regrowing PLANT; STONE | done [E] type names, nutrition values [D] | `Entities.cpp` |
| Scenario loader: SIMPLE_PROPERTY_LOADER v3, entity groups, LIST / RANDOM positions, overwrite / remove keys | done [E] keys | `Scenario/Scenario.cpp` |
| Headless runner with `-config -path -steps -seed -du -memory -log -dump -trace` | done | `GnuSimaCli/main.cpp` |

**Not implemented** (documented but absent, or deferred):

- **Sensors** Acoustic, Olfactoric and the internal Energy sensor (docs 07 §2.3). They are not fed, so they report nothing.
- **Actions** PICKUP and DROP (docs 07 §2.2). No DU emits them.
- **Internal systems** Stamina and Health are present, but Stamina has no effect on actions yet, and rich-body systems (Temperature, messengers) are absent (docs 07 §3.3 only partly specified).
- **Energy gating in DT3** (see 14 §limits). Energy is still not a gate for the psychic apparatus.
- **Memory update after consumption** is handled on the PA side (see 14): the eaten type is forgotten, and the agent goes idle when nothing else satisfies the drive.
- **Scenario editor** and the GUI. Those are the gui-replica phase.

## 2. Simulation loop (as implemented)

Per step, in this order:

1. `Update` for every living entity: digestion (stomach → energy), energy and health change, stamina regain, death when health reaches 0 unless `immortal`.
2. `Sense`: each animate entity builds a `SensorData` from the world. Vision and eatable lists are separate copies of each object. Feedback from the previous step's actions is carried in.
3. `Process`: the decision unit turns `SensorData` into `ActionCommand`s. The PA unit runs one apparatus cycle first (14 §framework).
4. `Execute`: actions are carried out in order. Feedback is stored for the next sense phase.
5. Physics: circle overlaps are resolved, and each entity's contact list is rebuilt.
6. Dead entities are removed; positions are confined to the field; the step counter advances.

The order is fixed and the generator is seeded, so two runs with the same scenario and seed give identical traces (checked by `SimaCheckUC1` and by the CLI runs).

## 3. Decision-unit boundary

The decision unit sees only `SensorData`. It never reads the world. This is the temporal firewall of docs 07 §4 **[E]**; the field names are **[D]**.

- `SensorData`: `step`, `vision` (objects in the sector), `eatable` (objects within reach of EAT), `bump` (ids in contact), `feedback` (previous step's results), `energy`, `stomach` (0..1), `hunger` (1 − stomach), `health`, `stamina`.
- `ActionCommand`: `type` (Turn, Move, Eat, Bite, Sleep), `value` (angle or distance), `target` (object id).
- Object references carry `id`, `type`, `distance` and `bearing` (relative to heading, in (−π, π]).

**PA mapping** (`PsyDU.cpp`, [D] except where noted):

- `hunger` → I0.3 (F01), `stomach` → I0.5 (F12), vision → I0.4 (F10). These interface ids are **[E]** from the module table.
- Head command of F32 (`MOVE_TO X`, `SEARCH_FOR X`, `EAT X`) → ActionCommands:
  - `MOVE_TO X`: turn toward the nearest X in sight and move up to 2 units per step. Complete when X is eatable (within reach), or when X is no longer in sight.
  - `SEARCH_FOR X`: wander with a seeded random turn until X is in sight. Complete when it is.
  - `EAT X`: EAT the X in reach. Complete when the body reports a successful EAT.
- **Completion timing.** The apparatus pops a plan step only when the body reports that same command as complete. Completion is therefore decided from the sensors *before* the apparatus cycle, from the previous step's head command. Setting it after the cycle lost the completion, because the next step cleared it. This is the bug found during the world phase.

## 4. Body parameters

Names and defaults are in `config/personality_parameters/body/default.properties`.

- `STOMACHSYSTEM.STARTLEVEL_STOMACH` (0..7) and `STOMACHSYSTEM.DIGEST_SPEED`, `INTERNAL_SYSTEM.ENERGY_CONSUMPTION_FACTOR` are the documented names **[E]**. Their values in the defaults are **[D]**.
- The VISION, EAT and ACTUATORS keys are **[D]**.
- Scenario files may set body parameters with `body.personality.parameter.file`. That key is **[D]**.

## 5. Design choices (the docs give no value or no algorithm)

These are the choices a later reader should check first.

1. **Circle physics.** Entities are circles of radius `radius`. An overlap is split between the two bodies in proportion to inverse weight; stationary bodies do not move **[D]**. Consequence: a food item with weight 1 is pushed away by an agent that walks into it. In UC1 the agent first pushed the Schnitzel, then ate it once it was within reach. The docs do not describe physics, so this is a design decision that the GUI replica must match or deliberately change.
2. **Eat reach.** An object is eatable if the gap between the two circles is at most `EAT.RANGE` (2 units) **[D]**.
3. **Vision.** A sector of half-angle `VISION.HALF_ANGLE` (1 radian) and range `VISION.RANGE` (60) **[D]**.
4. **Nutrition.** CAKE 2.0, SCHNITZEL 2.8, CAN 1.5 stomach units; PLANT 1.0 units, regrowing by 0.02 per step up to 3.0 **[D]**. The docs give no nutrition values.
5. **Energy and health.** Digestion turns stomach units into energy (0.25 energy per unit). Energy falls by `ENERGY_CONSUMPTION_FACTOR` per step, and by action costs. With no energy, health falls 0.01 per step; otherwise health regains 0.002 per step **[D]**.
6. **Death.** Health 0 removes the entity, unless it is immortal **[E]** for the existence of the flag (scenario key `immortal`), **[D]** for the rule.
7. **Consumed food.** Consumables disappear when eaten; regrowing sources stay **[D]**. The PA unit forgets the eaten type for 4 cycles (14).
8. **Random walk.** DUMB and REACTIVE use `SimRandom`, seeded from the world generator, so a seed fixes the walk **[D]**.
9. **Scenario placement.** `RANDOM` draws position and angle from the world generator, in entity order **[D]**. `LIST` uses the given positions.
10. **Overwrite keys.** Only `immortal` is applied. Any other `overwriteentitydefaults.*` key is reported as a warning and ignored, so no key is silently dropped **[D]**.
11. **PA parameter file** is set per decision unit with `overwritedecisionunitdefaults.processor.psychicapparatus.personality.parameter.file` **[D]**. Empty means the built-in defaults.
12. **Memory file** is the scenario key `memory.file` **[D]**, default `config/memories/default.json`.

## 6. Scenario files

- `config/scenarios/tutorial.properties` is the example from 07 §5.1 **[E]** (the file's free-text description is omitted).
- `config/scenarios/uc1.properties` places Adam (PA) at (40,40) and a Schnitzel at (150,150) in a 200×200 field **[D]**.
- Loader checks: `loader_type` must be `SIMPLE_PROPERTY_LOADER`, `loader_version` must be 3, field sizes must be positive, `positiontype` must be LIST or RANDOM, LIST must have a position for every entity, an entity type must be known, and a PA/REMOTE/DUMB/REACTIVE decision-unit type must be given for an animate entity. Errors are returned as text, never as an empty world.

## 7. Verification

| Check | What it covers | Result |
|---|---|---|
| `SimaCheckWorld` | phase order, removal, torus delta, physics push and contacts | passes |
| `SimaCheckScenario` | parse and error cases, tutorial counts (1 ARSIN, 1 CAKE, 1 STONE), seeded RANDOM placement, unimplemented-key warning | passes |
| `SimaCheckUC1` | UC1 run from the scenario file: eaten once, Schnitzel gone, identical traces on two runs | passes |
| `SimaCheckPsy`, `SimaCheckMemory`, `SimaCheckData`, `SimaCheckProps` | unchanged foundation and apparatus checks | pass |
| `GnuSimaCli -config tutorial.properties -du REACTIVE -steps 300` | runs; the reactive agent eats once | runs |
| `GnuSimaCli -config uc1.properties -steps 400` | eats the Schnitzel at step 124 and is then at stomach 0.10 | runs |

Physics checks in `SimaCheckWorld` and the UC1 numbers are fixed by the seeds used in the tests. A change to physics or to the body changes the UC1 trace, so the trace equality check is the guard.

## 8. Known limitations

- Body-state TPMs such as `STOMACH` have no association, so memory validation reports them (14 §limits).
- Stamina and the Sleep action have no effect on the decision unit.
- Acoustic and olfactory sensors are empty channels; no DU reads them.
- The REMOTE decision unit has a queue but no interface yet; it is only reachable from code and from the scenario loader.
- The body is simple, with no meat or complex-body hierarchy beyond the Animate type (docs 07 §3).
