# 07 Simulator platform (ARSIN / "ARSini World")

[← Index](README.md) · Diagrams: [entity-hierarchy](diagrams/entity-hierarchy.puml), [entity-hierarchy-thesis](diagrams/entity-hierarchy-thesis.puml), [body-hierarchy](diagrams/body-hierarchy.puml), [simulation-sequence](diagrams/simulation-sequence.puml), [decision-unit-framework](diagrams/decision-unit-framework.puml), [pa-decision-unit](diagrams/pa-decision-unit.puml), [eclipse-projects](diagrams/eclipse-projects.puml), [drive-cycle](diagrams/drive-cycle.puml)

## 1. Concept

Source: W:Simulator_Structure@725, a text taken from Ch. 4 of T. Deutsch's PhD "Human Bionically Inspired Decision Unit". All points **[E]**.

- **A-Life world** (Langton 1991) containing:
  - objects: obstacles, landmarks, stones usable as tools;
  - energy sources that regrow;
  - animals;
  - ARSIN agents.
- **MASON version 13.** The 2D world is projected onto a **torus**: the x and y ends are connected.
- **Physics.** The 2D rigid-body engine MasonPhysics, not ODE.
- **Food cycle.** Consumables implement `Flesh`. Its single method returns (a list of nutrition fractions per unit, the amount withdrawn). When A eats B, B's flesh goes into A's stomach; B's fate is decided in B's own update.
- **ARSIN agent** (Arsin_schema.png): an alien with **6 tentacles, 2 antennas and 1 eye**.
- **Coordinates** (W:Position_and_Orientation@564, IMG:8/8e/Position_and_orientation.jpg):
  - the origin (0,0) is at the top-left, x grows to the right and y grows downward;
  - angles run from 0 to 2π: 0 = right, π/2 = down, π = left, 3π/2 = up (clockwise on screen);
  - the default field is 200×200 (scenario keys `field_width`, `field_height`);
  - in the tutorial scenario the agent starts at (100,100).
- **Units** (W:Units@218): colour RGB (Java); pain VAS; °C; dB; rad; odor; pheromon; olf; m; kg; s; J (described as "work per second in joule" [sic]); N; µg/l (hormone, printed "myg/l"); l; µm roughness (printed "mym"); W.

**Torus vs walls [I].** The wiki says the world is a torus (W:Simulator_Structure). The screenshots instead show a brick wall around the world, from the scenario key `worldboundarywalls=true`. Both can hold: the walls hide the wrap-around.

## 2. Entities

### 2.1 Implemented entity classes [E]

| Source | Classes |
|---|---|
| W:Simulator_Composition@784 (table) | clsApple, clsAppleGreen, clsBase, clsCake, clsCan, clsCarrot, clsFungus, clsFungusEater, clsHare, clsLamp, clsLynx, clsPlant, clsRectangleStationary, clsRemoteBot, clsRemoteBotOrientationTest, clsSchnitzel, clsSchnitzl, clsSelf, clsSmartExcrement, clsSprout, clsSpeech, clsStone, clsToilet, clsTomato, clsUnrealHealth, clsUraniumOre, clsWallAxisAlign, clsWallHorizontal, clsWallVertical |
| W:Eclipse_projects@783 (project Entities) | clsApple, clsAppleGreen, clsCake, clsCan, clsCarrot, clsFungus, clsFungusEater, clsHare, clsLamp, clsLynx, clsPlant, clsRectangleStationary, clsRemoteBotOrientationTest, clsSchnitzel, clsSchnitzl, clsSelf, clsSprout, clsStone, clsToilet, clsTomato, clsUnrealHealth, clsWallAxisAlign, clsWallHorizontal, clsWallVertical; base classes in package `entities.base`. ARSIN, clsSmartExcrement and clsSpeech are in project EntityBase-Body-ARSIN |
| IMG:f/f3/Entity_inheritance_hierarchy_.png | see [entity-hierarchy.puml](diagrams/entity-hierarchy.puml) (adds clsARSIN, clsRemotebot, clsAnimal, clsWallAxis) |

### 2.2 Hierarchy semantics [E]

Source: W:Entity_Hierarchy@489.

- `clsEntity` is the base of every object in ArsinWorld. It holds a MASON `PhysicalObject2D` and redirects positioning and shape to it.
- `clsMobile` has an inventory.
- `clsStationary` has `structural_weight = DOUBLE.MAX_VALUE`.
- `clsAnimate` has a decision unit.
- `clsInanimate` objects are "dead".
- The thesis text describes a slightly different conceptual tree, with interfaces Mobile, Stationary, Body, DecisionUnit and Flesh, and with Plant as an Animate (it regrows and can be carried). See [entity-hierarchy-thesis.puml](diagrams/entity-hierarchy-thesis.puml).
  - The image instead places clsPlant under clsInanimate **[E]**. This conflicts with the thesis text **[I]**.

### 2.3 Creating a new entity type [E]

Source: W:Entity_Creation@326.

1. Choose a super-type.
2. Add the type to the enum `eEntityType`.
3. Create the class.
4. Add action-proxy interfaces (package `bw.body.io.actuators.actionProxies`).
5. Implement `getDefaultProperties()` (calls super), `applyProperties()` and `getEntityType()`.
6. Register the class in the entity factory, `clsEntityFactor.fillEntityMap()` [sic: "clsEntityFactor"].

### 2.4 Entity type keys used in scenario files [E]

`ARSIN`, `REMOTEBOT`, `PLANT`, `CAN`, `CAKE`, `STONE` (tutorial.properties, W:Scenario_Selector_GUI@346).

The full set of `eEntityType` values is unknown **[U]**.

## 3. Bodies, sensors and actions

### 3.1 Body hierarchies [E]

- **Implementation** (IMG:e/e9/Body.png, W:Simulator_Composition@784): `clsBaseBody` with subclasses:
  - `clsSimpleBody`: no sensors or actuators;
  - `clsMeatBody`: flesh, weight, consumable; composed with `clsFlesh`;
  - `clsComplexBody`: internal and external IO, biological system, brain. Composed of:
    - `clsExternalIO`, `clsInternalIO` (group "IO");
    - `clsInternalSystem`, `clsIntraBodySystem`, `clsInterBodyWorldSystem` (group "Biosystem");
    - `clsBrainSocket` (group "Brain").
- Every entity has a body member of type `clsBaseBody`.
- **Thesis** (Body_diagram.png, Richbody_uml.png): AbstractBody → Meat, Simple, Rich. Rich ◆ InterBodyWorldSystem, IntraBodySystem, ReflexSystem, InternalSystem.

### 3.2 Simple body [E]

- 5 actions: Move, Turn, Eat, Attack Bite, Attack Lightning. Each has an energy demand.
- 5 external sensors: Acoustic, Bump, Eatable Area, Olfactoric, Vision.
- 2 internal sensors: Energy, Energy Consumption.
- Reference: [Doenz2009].

### 3.3 Rich (complex) body of the ARSIN agent [E]

**Subsystems:**

| Subsystem | Phase | Parts |
|---|---|---|
| InternalSystem | update phase | A facade over: Stomach, EnergyConsumption, Stamina, Flesh, Temperature, SlowMessenger (hormone-like: aim value, slow decay), FastMessenger (nervous-system-like), Health (1 = full, 0 = death) |
| ReflexSystem | process phase | PainReflex ("ouch") |
| InterBodyWorldSystem | asynchronous | DamageBite (text) / DamageBump (image), DamageLightning, ConsumeFood |
| IntraBodySystem | — | DamageNutrition, DamageTemperature, BodyColor, Growth |

**8 internal sensors:**
- Health;
- Fast Messenger [source, intensity list];
- Slow Messenger [all types with amount];
- Stamina;
- Heart Beat [stamina reduction in the last step];
- Stomach [aggregated potential energy; a missing important nutrient has above-average impact];
- Stomach Tension [normalized units];
- Temperature.

**3 extra external sensors:** Acceleration, Manipulateable Area, Tactile.

**Actions:**
- Say (symbols/concepts; energy ∝ loudness);
- Kiss;
- Sleep;
- Excrete (creates an entity);
- Body Color (RGB, no energy cost);
- Facial Expression (antenna positions, pupil size and shape);
- Pick Up (one object; cost depends on weight; carrying costs energy each step);
- Drop;
- To Inventory, From Inventory;
- Cultivate.

**Further names seen elsewhere [E]:**
- Action executors: BEAT, EAT, GIVE, EXCREMENT, MOVE (Drive_satisfaction.jpg, Body_feedback.jpg).
- Action words in the decision-unit log: SEARCH1, FOCUS_MOVE_FORWARD (Git_repo_view.png).
- Command classes: Move, Turn (Decisionunit_uml.png).
- Nutrition types: CARBOHYDRATE, FAT, VITAMIN, MINERAL, PROTEIN, TRACEELEMENT, UNDIGESTABLE, WATER (IMG:f/f5/Sim_stomach_fill_level.png).
- Homeostatic symbols: Adrenalin, Blood sugar, Health, Intestine pressure, Stamina, Stomach tension, Stomach pain (IMG:a/ab/Sim_homeostasis_symbols.png).

### 3.4 Body parameters [E]

File: `Sim/config/personality_parameters/body/default.properties` (W:Body_Parameters@739). Parameters that need no per-agent value are hard-coded in Java.

| Subsystem | Name | Range | Meaning |
|---|---|---|---|
| STOMACHSYSTEM | STARTLEVEL_STOMACH | [0.0,7.0] | Stomach fill level at start-up; divided equally into 7 ingredients |
| | STARTLEVEL_RECTUM | [0.0,1.0] | Rectum fill level at start-up |
| | DIGEST_SPEED | [0.0,…] | Digestive speed in food/step |
| INTERNAL_SYSTEM | ENERGY_CONSUMPTION_FACTOR | [0.0,…] | Scales the energy consumed by the body (how fast the agent gets hungry again) |

The scenario key for a body file is `body.personality.parameter.file=<filename>`; the files live in the sub-folder `body` (W:Parameter_Concept@535).

## 4. Simulation loop

Sources: W:Simulator_Composition@784, W:Simulator_Structure@725, IMG:d/d3/Scheduler.png, IMG:2/28/Sim_sequence.png, IMG:6/67/Clssimplepropertyloader.png. See [simulation-sequence.puml](diagrams/simulation-sequence.puml).

1. The scenario file is selected in `sim.ScenarioSelector`. "Start Scenario" calls `SimulatorMain` (GUI), which calls `clsMain` (non-graphical). Both extend MASON modules **[E]**. **[I]** Probably GUIState and SimState.
2. The MASON scheduler calls the start procedure in `clsMain`, which runs `clsSimplePropertyLoader` **[E]**. For each entity group:
   1. if ARSIN, create the memory (`clsSearchSpaceManager`, `clsLongTermMemoryHandler`);
   2. create the decision unit (type from the scenario) and pass it the memory handlers;
   3. create the entity and pass it the DU;
   4. register the entity with the scheduler.

   The real code uses factories **[E]**.
3. **Each step** the scheduler calls four procedures on every registered object, finishing each phase for all entities before the next phase starts **[E]**:

   | Phase | Purpose |
   |---|---|
   | `update` | Internal state: plants grow, animals digest, ARSIN internal systems run |
   | `sense` | Sensors read the world. The DU's sensor list is written |
   | `process` | Control: the decision unit runs and writes the action list |
   | `execute` / `act` | Actions change the world. This is the only phase that "takes time" |

   - All entities see the same world state ("fairness"), and the scheme is parallelizable **[E]**.
   - Example given: a lighthouse **[E]**.
   - The phase is called "execute" in Scheduler.png and W:Decision_Unit_Framework, and "act" in Sim_sequence.png **[E]**.

## 5. Configuration

There are four channels (W:Configuration@547) **[E]**:
1. simulation environment (scenario file);
2. internal state (body parameters);
3. personality parameters;
4. memory.

### 5.1 Scenario files [E]

Source: W:Scenario_file.

- **Location and syntax.** Scenario files live in `Sim/config/scenarios/` (also written "sim/config/scenarios"; the selector reads `S:\ARSIN_V01\Sim\config`). Each line is `key=value` or `key:value`.
- **Mandatory keys:**
  - `title` (shown in the selector list);
  - `short_description` (printed "short_ description");
  - `description`;
  - `field_height` [real], `field_width` [real];
  - `worldboundarywalls` [bool];
  - `usedefaults` [bool, recommended true];
  - `loader_type=SIMPLE_PROPERTY_LOADER`;
  - `loader_version=3`.
- **Optional key:** `image` (path to a screenshot).
- **Entity groups:**
  - `entitygroups.numentitygroups=<n>`;
  - per group `entitygroups.<id>.`: `groupentitytype`, `groupdecisionunittype`, `numentities`, `positions.positiontype=RANDOM|LIST`;
  - per position `positions.<k>.pos_angle` (radians), `pos_x`, `pos_y` (top-left is 0/0).
- **Overrides:** keywords `overwriteentitydefaults`, `removeentitydefaults`, `overwritedecisionunitdefaults`, `removedecisionunitdefaults`.
  - Example: `entitygroups.1.overwriteentitydefaults.shape.shape_fresh.image_path=/World/src/resources/images/carrot_grayscale.png`.
- **Discovering keys.** Every class has `public static clsProperties getDefaultProperties(String poPrefix)`. Running `Sim/src/sim/GetDefaultConfig.java` writes the defaults for each entity and DU to `Sim/config/default_not_in_use/`.
- **Example file** `tutorial.properties` (W:Scenario_Selector_GUI@346):

```properties
#Sun Jul 26 15:07:41 CEST 2009
entitygroups.0.groupentitytype=ARSIN
entitygroups.0.groupdecisionunittype=PA
entitygroups.0.numentities=1
entitygroups.0.positions.0.pos_angle=0
entitygroups.0.positions.0.pos_x=100
entitygroups.0.positions.0.pos_y=100
entitygroups.0.positions.positiontype=LIST
entitygroups.0.overwriteentitydefaults.immortal=TRUE
entitygroups.1.groupentitytype=REMOTEBOT
entitygroups.1.groupdecisionunittype=REMOTE
entitygroups.1.numentities=0
entitygroups.1.positions.0.pos_angle=0
entitygroups.1.positions.0.pos_x=80
entitygroups.1.positions.0.pos_y=80
entitygroups.1.positions.positiontype=LIST
entitygroups.2.groupentitytype=PLANT
entitygroups.2.numentities=0
entitygroups.2.positions.positiontype=RANDOM
entitygroups.3.groupentitytype=CAN
entitygroups.3.numentities=0
entitygroups.3.positions.positiontype=RANDOM
entitygroups.4.groupentitytype=CAKE
entitygroups.4.numentities=1
entitygroups.4.positions.positiontype=RANDOM
entitygroups.5.groupentitytype=STONE
entitygroups.5.numentities=1
entitygroups.5.positions.positiontype=RANDOM
loader_type=SIMPLE_PROPERTY_LOADER
loader_version=3
short_description=Clemens' main test world setup for temp development purposes
description=(German free text, omitted)
field_height=200.0
field_width=200.0
image=Clemens_01.png
entitygroups.numentitygroups=6
title=Clemens' testscenario
worldboundarywalls=true
usedefaults=true
```

- **Scenario files seen in screenshots [E]:**
  - `SamerUC1_2Playground.properties`, `simplePropertyLoader.main.properties`, `surfer_andi.own.dont.touch.this.world.main.properties` (console log, Start_simulation_v1.png);
  - `default_V38_test.properties` (run configuration);
  - `Sim/config/scenarios/BiteTheCarrot.properties`, `Sim/config/scenarios/LH_entityTest` (Git_commit.png).
- **Scenario titles** are listed in [08 §2](08-gui-reference.md#2-ars-scenario-selector).

### 5.2 Personality parameters [E]

Sources: W:Parameter_Concept@535, W:Personality_Parameters@781, W:Configure_Drive_Track@490.

- **Default file.** `Sim/config/personality_parameters/decision_unit/default.properties`. Parameter_Concept calls the folder `Sim/config/personality_parameter` and the file `…/default.properties`.
- **Format.** Two lines per parameter: `F<module>.<NAME>.value=` and `F<module>.<NAME>.description=`. Example: `F07.SUPER_EGO_STRENGTH.value=0.5`.
- **Per-agent override.** `entitygroups.<n>.overwritedecisionunitdefaults.processor.psychicapparatus.personality.parameter.file=<file_name>`. The defaults are loaded first, then overwritten.
- **Code access.** Module constructors receive a "pesonalityParameterContainer" [sic]. Example call: `moPersonalityParameterContainer.getPersonalityParameter("F03","HOMEOSTASIS_RECTUM").getParameterDouble()`.
- **GUI.** Brain Details → tab "personality parameter" shows all parameters grouped by module.

**Drive track**

| Module | Name | Range | Meaning (as printed) |
|---|---|---|---|
| F39 | IMPACT_FACTOR | [0.0,1.0] | Multiplication factor for the libido stream, setting the importance of the sexual drives |
| F64 | SPLITFACTOR_ORAL / _ANAL / _GENITAL / _PHALLIC | [0.0,1.0] | Share of incoming libido shifted to each partial drive (should sum to 1.0) |
| F64 | PERSONALITY_SPLIT_ORAL / _ANAL / _GENITAL / _PHALLIC | [0.0,1.0] | Aggressive/libidinous split; 0.0 = all libidinous, 1.0 = all aggressive |
| F64 | IMPACT_FACTOR_ORAL / _ANAL / _GENITAL / _PHALLIC | [0.0,…] | Impact of erogenous zones on drive satisfaction; 0.0 = none |
| F65 | HOMOEOSTASIS_IMPACT_FACTOR_STOMACH / _RECTUM / _STAMINA | [0.0,1.0] | Scale factor for the homeostatic input |
| F65 | EROGENOUS_ZONES_IMPACT_STOMACH / _RECTUM / _STAMINA | [0.0,1.0] | Impact of erogenous zones on satisfaction |
| F65 | PERSONALITY_SPLIT_STOMACH / _RECTUM / _STAMINA | [0.0,1.0] | Aggressive/libidinous split (text copied from the oral row) |
| F65 | PERSONALITY_SPLIT_IMPACT_STOMACH / _RECTUM / _STAMINA | [0.0,1.0] | How strongly the personality split competes with the erogenous-zone impact |
| F65 | DRIFT_IMPACT_STOMACH / _RECTUM / _STAMINA | [0.0,1.0] | Impact of the dynamic shift function: high (aggressive) tension shifts the split toward aggressive |
| F57 | THRESHOLD_MATCH_FACTOR, THRESHOLD_PLEASURE_FACTOR | [0.0,1.0] | (no text) |

**Perception**

| Module | Name | Range | Meaning |
|---|---|---|---|
| F37 | ACTIVATION_THRESHOLD | [0.0,1.0] | Minimum match factor for a repressed drive to be activated |
| F37 | ACTIVATION_LIMIT | [1,…] | Maximum number of activated repressed drives |
| F45 | MATCH_THRESHOLD | [0.0,1.0] | Threshold for image matching |
| F45 | PERCEPTION_REDUCE_FACTOR / MEMORY_REDUCE_FACTOR / FANTASY_REDUCE_FACTOR | [0.0,1.0] | Importance of perception / memory / fantasy |
| F46 | MATCH_THRESHOLD | [0.0,1.0] | Threshold for image matching |

**Defense mechanism and Super-Ego**

| Module | Name | Range | Meaning |
|---|---|---|---|
| F07 | SUPER_EGO_STRENGTH | [0.0,1.0] | Strength of the Super-Ego |
| F07 | PSYCHIC_ENERGY_THRESHOLD | [0.0,…] | Energy needed for the internalized rules |
| F07 | PSYCHIC_ENERGY_PRIORITY | [0.0,1.0] | Priority of the module when psychic energy is shared out |
| F56 | ENERGY_REDUCTION_RATE_SEXUAL / _SELF_PRESERV | [0.0,1.0] | How much energy is taken from sexual / self-preservation drives |
| F63 | RELATIV_THRESHOLD | [0.0,1.0] | When an emotion counts as dominating |
| F63 | THRESHOLD_RANGE | [0.0,1.0] | (no text) |
| F63 | PERCEPTION_PLEASURE_IMPACT_FACTOR / PERCEPTION_UNPLEASURE_IMPACT_FACTOR | [0.0,1.0] | "Perceiving an object should trigger less emotions than the bodily needs" |

**Transformation track**

| Module | Name | Range | Meaning |
|---|---|---|---|
| F21 | INFLUENCE_FACTOR_FEELINGS | [0.0,…] | Impact of feelings on the combined feelings/drive importance |
| F21 | INFLUENCE_FACTOR_DRIVEDEMAND | [0.0,…] | Impact of drive demand on the combined importance |

**Secondary process**

| Module | Name | Range | Meaning |
|---|---|---|---|
| F26 | NUMBER_OF_GOALS_TO_PASS | [1,…] | Number of goals forwarded |
| F26 | AFFECT_THRESHOLD | [0.0,1.0] | Threshold for letting drive goals through |
| F26 | AVOID_INTENSITY | [0.0,1.0] | "Not in use now" |
| F51 | MOMENT_ACTIVATION_THRESHOLD, MOMENT_MIN_RELEVANCE, REDUCEFACTOR_FOR_DRIVES | [0.0,1.0] | (no text) |
| F51 | CONFIRMATION_PARTS | [1,…] | (no text) |
| F51 | AFFECT_THRESHOLD | [] (blank) | (no text) |

**Configure_Drive_Track** gives an older, partly different naming:

| Module | Model parameter | Keys |
|---|---|---|
| F39 | DP1 | LIBIDO_IMPACT_FACTOR |
| F64 | DP15 | SPLITFACTOR_ORAL/ANAL/GENITAL/PHALLIC; IMPACT_FACTOR_ORAL/ANAL/GENITAL/PHALLIC ("errogenous" [sic] zones) |
| F65 | DP16 | IMPACT_FACTOR_STOMACH/RECTUM/STAMINA |
| F48 | DP7 | SPLITFACTOR_STOMACH/RECTUM/STAMINA/ORAL/ANAL/GENITAL/PHALLIC (> 0.5 = more aggressive, < 0.5 = more libidinous) |

Example key from Parameter_Concept: `F03 HOMEOSTASIS_RECTUM`.

Contradictions (see [11](11-evidence-gaps.md)):
- F39 IMPACT_FACTOR vs LIBIDO_IMPACT_FACTOR;
- F65 HOMOEOSTASIS_IMPACT_FACTOR_* vs IMPACT_FACTOR_*;
- F48 DP7 here vs v38 DP7 = F37/F49.

### 5.3 Static configuration parameters [E]

Source: W:Static_Configuration_Parameter@549.

```java
public static final String P_DEBUG_LEVEL = "debuglevel";
// getDefaultProperties():
oProp.setProperty(pre + P_DEBUG_LEVEL, "DEBUG");
// applyProperties():
moDebugLevel = poProp.getPropertyString(pre + P_DEBUG_LEVEL);
```

### 5.4 Command line of `sim.SimulatorMain` [E]

Source: W:SimulatorMain@531.

| Argument | Meaning | Default |
|---|---|---|
| `-config filename` | Scenario file | — |
| `-impstages filename` | Implementation-stage file | `imp_basic` |
| `-adapter true\|false` | Use the fast entity adapter (`sim.clsFastEntityAdapter`) | false |
| `-path directory` | Property file directory | path from `clsGetARSPath` |
| `-autostart true\|false` | Start and pause at step 0 | false |

Example run configuration: project `Sim`, main class `sim.SimulatorMain`, arguments `-config default_V38_test.properties -autostart true`, working directory `${workspace_loc:Sim}` (RunConfigurationSimulatorMain1/2.png).

The format of the `imp_basic` implementation-stage file is unknown **[U]**. **[I]** It probably selects the dummy/development/final process variant per module (W:Complex).

## 6. Decision units

See [02 §5](02-architecture.md#5-decision-unit-software-architecture).

- **Decision-unit type keys [E]:** `PA` (psychoanalytic), `REMOTE`.
- **AlternativeDecisionUnits [E]:** dumbmind, reactive, remotecontrol, rulebased.
- **Fungus-eater and hunter/prey scenarios [E]:** Subsumption and BDI (W:Decision_Unit_Framework).

## 7. Logging [E]

Sources: W:Logging@762, W:Selective_Logging@768.

- **log4j, with SLF4J planned.**
  - `pa._v38.logger.clsLogger.specifyLoggers()` sets levels for loggers named after module classes: `pa._v38.modules.F46_MemoryTracesForPerception`, `F21_ConversionToSecondaryProcessForPerception`, `F23_ExternalPerception_focused`, `F51_RealityCheckWishFulfillment`, `F26_DecisionMaking`, `F52_GenerationOfImaginaryActions`, `F29_EvaluationOfImaginaryActions`.
  - There is also the logger `pa._v38.decisionpreparation`.
  - Levels: TRACE … FATAL.
- **Coloured console output:** `commontools.Logger.JAnsiColorConsoleAppender`, `com.colorlog.log4j.AnsiColorConsoleAppender`.
- **Per-user configuration.**
  - Each user needs `log4j_[USERNAME].properties` in project "Simulation"; otherwise an exception is raised.
  - The setup instructions say to copy `log4j_wendt.properties` and rename it (W:Code_repository_and_Eclipse).
  - The logger class lives in project "GeneralTools", package "logger". `System.out` is not to be used.
- **Selective logging.**
  - `logger.SelectiveFileAppender` writes one file per agent plus a general file, in `Simulation/logging`.
  - Configuration: `log4j.appender.A3=logger.SelectiveFileAppender`, `log4j.logger.F1=ERROR, A1,A3` (SelectiveAppender_config.png).
  - Reading: Eclipse "Log Viewer" plug-in. Disable "Show Console When Standard Out/Error Changes".

## 8. Eclipse projects

Sources: W:Eclipse_projects@783 (current), W:Eclipse_Projekte@114 (older), IMG:f/f8/Eclipse-projects.png, [eclipse-projects.puml](diagrams/eclipse-projects.puml).

| Project (diagram name) | Role | Workspace folder in screenshots |
|---|---|---|
| Simulation | Starting point; MASON; clsSimulatorMain, clsScenarioSelector, clsSimplePropertyLoader | `Sim` |
| MASON | GMU library | `Mason`, `MasonPhysics2D` |
| Entities | Concrete entities (see §2.1) | inside `World` [I] |
| EntityBase-Body-ARSIN | Entity base, bodies, sensors, actuators, attributes, enums/tools; ARSIN, clsSmartExcrement, clsSpeech | inside `World`; packages `bw.*` [I] |
| BodyEntityMasonInspectors | Inspectors for health, energy, position, id | inside `World` [I] |
| DecisionUnitInterface | clsBaseDecisionUnit | `DecisionUnitInterface` |
| DecisionUnits | clsPsychoAnalysis extends clsBaseDecisionUnit; psychic apparatus | `DecisionUnits` |
| ARSMemory | Memory instance | unknown [U] |
| AlternativeDecisionUnits | dumbmind, reactive, remotecontrol, rulebased | unknown [U] |
| DecisionUnitMasonInspectors | DU inspectors (emotions: anxiety, anger, elation, joy) | `DecisionUnitMasonInspectors` |
| GeneralTools | clsGetARSPath, logger | unknown [U] |
| ExtTools, TestApps | — | `ExtTools`, `TestApps` |
| BW | Has documentation templates (W:Documentation_guidelines) | not in screenshots [U] |

- **Screenshot vs diagram [E].** The imported workspace in the screenshots (2012) has nine projects: DecisionUnitInterface, DecisionUnitMasonInspectors, DecisionUnits, ExtTools, Mason, MasonPhysics2D, Sim, TestApps, World. The diagram names are a later or logical reorganisation **[I]**.
- **Path override [E].** `GeneralTools/statictools/clsGetARSPath` can be overridden locally, but the change must not be pushed (W:Clone_the_ARSIN_V01_Repository).

## 9. Development environment [E]

**Repository.**
- `ssh://USERNAME@vesta.ict.tuwien.ac.at/home/prj/ARS/GITRoot/ARSIN_V01` (W:EGIT@396). Branches: `CB`, `master`.
- An older Assembla repository: `git@git.assembla.com:arsini.git` (W:Link_Collection@497).
- Clone with EGit or TortoiseGit. The workspace folder is `S:\ARSIN_V01` on a `subst`-mapped S: drive (W:S_Drive@566).
- Import with File → Import → General → Existing Projects into Workspace.

**Tools and libraries.**
- Java 7 JRE (`jre7`); Eclipse.
- Java 3D 1.5.1 (`java3d-1_5_1-windows-amd64.exe`, `j3dcore-ogl.dll`). A red "…java3d missing…" message is normal.
- Libraries in `S:\ARSIN_V01\libraries`: `j3dcore.jar`, `j3dutils.jar`, `mason.jar`, `mason_physics2D.jar`, `vecmath.jar`, `junit`.
- Protégé 3.4.4 (Frames) for memories.
- Start Eclipse with `eclipse.exe -vm …\jre7\bin -data <workspace>` (W:Starting_Eclipse_with_Selected_Workspace@772).

**Debugging.** The Eclipse debug perspective (Debug, Variables, Code, Breakpoints, Console) (W:Debugging_Tutorial@110).

**Version-control practice.** Commit, pull, then push (W:Umgang_mit_Git@432). The Git background pages are summarised in [09](09-image-transcriptions.md#git_rebasepng).
