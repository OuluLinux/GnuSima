# 02 Architecture

[← Index](README.md) · Diagrams: [layers-and-levels](diagrams/layers-and-levels.puml), [tracks-level3](diagrams/tracks-level3.puml), [overview-functional-model-v38](diagrams/overview-functional-model-v38.puml), [decision-unit-framework](diagrams/decision-unit-framework.puml), [pa-decision-unit](diagrams/pa-decision-unit.puml)

## 1. System context

| Part | Description | Evidence |
|---|---|---|
| SiMA model | Functional model of the human psyche, built top-down from Freud's metapsychology. It is the "decision unit" of an autonomous agent. | [E] P:4, P:19–21/1–3 |
| Name history | ARS (Artificial Recognition System) was renamed SiMA on 10.02.2015. | [E] W:Main_Page@785, P:19/1 |
| Framework generations | ARSi09 (About text of the simulator), ARSi10 (hierarchical PsychicApparatus), ARSi11 (each module one class in a single container), ARSi12 (perception framework, Muchitsch). The naming "ARSiNN" follows the thesis number. | [E] IMG:7/70/Simulator_windows.PNG; W:Complex@718; P:33–35/15–17 |
| Simulator | **ARSIN** ("ARSini World V1.3"): Java, MASON multi-agent toolkit (version 13), MasonPhysics2D rigid-body physics, Java 3D libraries, Eclipse workspace. The world is 2D and projected onto a torus. | [E] W:Simulator_Structure@725, IMG:d/d4/Start_simulation_v1.png |
| Agents | ARSIN agents (plural ARSINI; ARSINO male, ARSINA female, ARSINS group). The paper uses Simano/Simana and the concrete agents Adam and Bodo. | [E] W:ARSIN_Naming_Conventions@61, P:66/48 |

## 2. Three functional layers

From P:80–83/62–65 (Fig 5.2–5.4) **[E]**:

| Layer | Content | In the simulator |
|---|---|---|
| Layer 1 | Neurons / hardware: sensors, actuators, reflex arcs | Dummy. "In the simulation program, the data are mostly passed directly through Layer 2, as is currently also the case for Layer 1" (P:82/64) [E]. Ch. 7 says layers 1 and 2 are implemented as dummies, one function per track per layer (P:120/102) [E] |
| Layer 2 | Neurosymbolization: sub-unimodal → unimodal → multimodal symbols (Velik). No full model exists | Dummy pass-through [E] |
| Layer 3 | Psyche (mental apparatus), distributed | The implemented part |

- Interface 1 lies between L1 and L2, Interface 2 between L2 and L3 **[E]** (P:81/63).
- Symbols cross from L2 to L3 **without valuations** **[E]** (paper Ch. 6, P:105/87).
- The v38e figure has the column headers "Neural Layer", "Neuro-symbolic Layer" and "Mental Layer" **[E]** (O).
- The wiki ARSModell page assigns modules to layers as follows **[E]** (W:ARSModell@486):
  - Neural: F01, F10, F12, F32, F39.
  - Neurosymbolic: F02, F11, F13, F31, F40.
  - Mental: all other modules.

## 3. Abstraction levels of layer 3 (top-down)

Layer 3 is split into five levels **[E]** (P:82–104/64–86). The ARS v38 site numbers them in the opposite direction **[I]**: its "Level 1" is the paper's Level 4.

| Paper level | ARS site level | Content |
|---|---|---|
| 5 | — | Whole psyche: "keep the process operating as efficiently as possible and regulate it appropriately" [E] |
| 4 | Top-down level 1 | Id, Ego, Super-Ego (second topographical model) [E] |
| 3 | Top-down level 2 | Tracks: drive track/unconscious, perception track/unconscious, Super-Ego rules, defense mechanisms, selection of desire/conscious, selection of action plan/conscious [E] (`AIMG:ars_level_2.png`) |
| 2 | Top-down level 3 | Sub-tracks: libido accumulation, affects, memory traces, emersion, libido discharge, conversion to secondary process, selection of drive-wish, reality check, composition of action plan, motility control [E] (`AIMG:ars_level_3_loop.png`) |
| 1 | Top-down level 4 | The individual functions F01…F71 [E] |

### 3.1 Level 4 (Id / Ego / Super-Ego)

Sources: A:top-down-level-1, `AIMG:ars_level_1.png`, P:83–90/65–72.

- **Id** — drive demands, pleasure principle, primary process **[E]**. ARS modules: "Input handler" (drives and perceptions become thing presentations from sensor values) and "Affect generator" **[E]**.
- **Ego** — synthesizes and mediates **[E]**. ARS modules **[E]**:
  - "Primary decision": defense mechanisms, a "collecting pond" for repressed content, prioritization.
  - "Secondary decision": bidirectional interaction with the environment; triggers sensors and actuators.
- **Super-Ego** — prohibitions, imperatives and gratifications; internalized rules **[E]**. ARS modules: "Primary advisor" and "Secondary advisor"; the latter is for safety-critical rules **[E]**.
- **Data flow in `ars_level_1.png` [E]**:
  - Environmental Data and Body Data → Ego.
  - Homeostatic Data → Id.
  - Ego → Motor Control.
  - Grey double arrows Ego ⇄ Super-Ego and Ego ⇄ Id.
- **Three principles [E]** (P:86/68):
  - topographic;
  - dynamic (conflict);
  - economic (psychic energy, renamed "psychic intensity").
- **Psychic intensity [E]** = sexual tension (libido) + homeostatic tension (self-preservation) (Fig 5.6).

### 3.2 Tracks

From P:90–98/72–80 (Fig 5.8, 5.9, 5.11) **[E]**:

1. **Inputs.** Four grey inputs enter via the orange L1/L2 functions: sexual drives, self-preservation drives, environment and body.
2. **Drive track** (green) and **perception track** (green-blue). A drive influences perception, not the other way round.
3. **Defense track** (blue-red). Super-Ego plus the synthetic-integrative ego functions. Defense *modifies* content; it is not a filter.
4. **Primary–secondary transformation track.** Word presentations are attached; time and causality are respected in the secondary process.
5. **Reasoning track.** Picks the most important demand under social rules (first reality check).
6. **Action selection track.** Picks the plan with the greatest pleasure gain within the planning horizon (second reality check).
7. **Imagination track.** Plans that were not chosen stay as fantasies. They are converted back to the primary process (word presentations detached) and re-enter the perception track.
8. **Actuator track.** Back down through L2 to L1: muscles and glands.

Level-2 track names in the paper **[E]**:
- sexual drive track;
- self-preservation drive track;
- applied drive track;
- perception track;
- defense track;
- transformation track;
- reasoning track;
- selection track;
- action track;
- imagination track.

The paper's Ch. 7 groups the functions by these tracks; see [04](04-module-catalogue.md).

Feedback loops and bypasses are explicitly **not** considered in the first modelling step **[E]** (P:90/72).

## 4. Synchronous processing cycle

- The model is synchronous: every function is activated once per cycle, "from top-left to bottom-left" in the level-1 figure **[E]** (P:92/74, Fig 5.10).
- Cycle frequency must be ≥10× the speed of the controlled process (a control-engineering argument) **[E]**. The paper equates one cycle with ≤0.3 s of real time, 10× faster than short-term memory **[E]** (P:117–119/99–101).
- Internal feedback loops (imagination) are a known instability risk **[E]**.
- Cyclic storage (DT1–DT4) carries values from one cycle to the next. It has no biological counterpart **[E]**. See [05](05-data-structures-and-memory.md).
- Wiki text **[E]**: the processor calls the modules in a predefined order arranged in "eleven groups". In the older E-numbering, E6, E7, E9, E19 and E36 formed the group "Defense mechanisms" (W:Complex@718).
- Sending is centralized in ModuleBase and triggered by the processor **[E]** (W:Complex@718).

The simulator itself runs on a separate **4-phase world step**:
1. update;
2. sense;
3. process;
4. execute (called "act" in one figure).

One full psychic cycle runs inside each agent's `process` phase **[I]**: the DU framework text says actions are produced "at the end of the process phase" (W:Decision_Unit_Framework@724). See [07 §4](07-simulator-platform.md#4-simulation-loop).

## 5. Decision-unit software architecture

### 5.1 Decision Unit framework

Source: W:Decision_Unit_Framework@724, W:Mind@729, IMG:5/5f/Decisionunit_uml.png.

- **Temporal firewall [E].** Sensor data and actuator commands pass through a "temporal firewall". The decision unit has no direct access to simulator objects.
- **Two projects [E]:** DUInterface and Decision Unit.
  - `<<interface>> DUInterface` has the methods `update` and `process`.
  - `SensorData` is composed of `SensorExtern` (e.g. Vision) and `SensorIntern` (e.g. Fast Messenger).
  - `ActionCommands` is composed of `Command` (Move, Turn, …).
- **BaseDecisionUnit [E].**
  - Abstract `BaseDecisionUnit` implements DUInterface.
  - It holds two lists: current sensor data (written by the ARSIN agent in the sense phase) and current actions (written at the end of the process phase, executed by the agent in the execute phase).
  - Subclasses: PsychoAnalysis, BDI (via Jadex), Subsumption (Toda's Fungus-Eater, Brooks 1986).
  - There is no AGI reference implementation.
- **Alternative decision units [E]** (W:Eclipse_projects@783): project AlternativeDecisionUnits contains dumbmind, reactive, remotecontrol and rulebased.

### 5.2 Psychoanalytic decision unit

Source: W:Complex@718 = W:Psychoanalytically_Inspired_Decision_Unit, IMG:9/94/Pa_uml.png, IMG:a/a6/Pa_example_uml.png. All points **[E]**:

- **ARSi10 vs ARSi11.** ARSi10 was hierarchical (PsychicApparatus contained Id, …). ARSi11 makes each module one class inside a single container.
- **Purposes of the PsychoAnalysis class:**
  - communicate with the body through the DU interfaces before and after processing;
  - create the PsychicApparatus with all modules and memory;
  - instantiate the processor;
  - choose the version (ARSi10/ARSi11).
- **Memory objects:**
  - KnowledgeBaseHandler: a facade to psychoanalytic memory (Zeilinger 2010, pp. 88–109);
  - ShortTermMemory;
  - BlockedContentStorage.
- **Modules.** 44 module classes (F01–F66) derive from abstract `ModuleBase`.
  - Receive methods deep-copy their input.
  - Three process variants exist: dummy (forwards data or sends an empty package), development, and final. A configuration file selects the variant.
- **Body modules.** F01, F02, F10, F11, F12, F31, F32, F39 and F40 are also in the PsychicApparatus composition.
- **Interfaces.** Each interface is a pair of Java interfaces `<I|D><a>_<b>_<send|recv>`. The sending module calls the receiver's `recv` method, and the receiver stores the data until `process`.
  - Example: E40 implements `I1_8_recv` and `I1_9_send`; `send_I1_9` calls `recv_I1_9` of E41.
  - In v38 the files are named `…_receive`/`…_send` (IMG:5/50/Eclipse_plugin_use_3.PNG).
- **Buffers.** Buffers such as `LibidoBuffer` are reached through `D` interfaces (D1_1…D1_4).
- **Not implemented:** reproduction and communication.

### 5.3 Valuation and energy flow (cross-cutting)

- **Five valuation quotas [E]** (P:8, P:88–89/70–71). They are listed in the order of the preface:
  1. quota of affect;
  2. basic emotion;
  3. extended emotion;
  4. neutralized psychic intensity;
  5. feeling.
- **Distribution of neutralized intensity [E].** F56 converts part of the drive quota of affect into neutralized psychic intensity. It distributes this through DT3 to all secondary-process and defense functions. The intensity limits how much "thinking" each function can do (P:102/84, P:143–144/125–126).

## 6. Software layering seen from the project structure

| Project / package | Role | Evidence |
|---|---|---|
| Sim / Simulation | Entry points (`sim.ScenarioSelector`, `sim.SimulatorMain`, `sim.clsMain`), scenario loading (`creation.simplePropertyLoader`), properties inspector | [E] IMG:d/d4/Start_simulation_v1.png, W:Eclipse_projects@783 |
| World / Entities / EntityBase-Body-ARSIN | Entities, bodies, sensors, actuators, body inspectors | [E] W:Eclipse_projects@783, W:Simulator_Structure@725 |
| DecisionUnitInterface | `clsBaseDecisionUnit`, sensor/action data classes | [E] W:Eclipse_projects@783 |
| DecisionUnits | `clsPsychoAnalysis` and the psychic apparatus (`pa._v38.*`) | [E] W:Eclipse_projects@783, W:Logging@762 |
| ARSMemory | Memory instance created at set-up; memory access interfaces live in DecisionUnits | [E] W:Eclipse_projects@783 |
| DecisionUnitMasonInspectors | Inspectors for decision units | [E] |
| Mason, MasonPhysics2D, ExtTools | Third-party libraries | [E] |
| GeneralTools | `clsGetARSPath`, logger | [E] |

The dependency graph is in [eclipse-projects.puml](diagrams/eclipse-projects.puml); details are in [07](07-simulator-platform.md#8-eclipse-projects).
