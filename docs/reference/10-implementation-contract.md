# 10 Implementation contract (evidence from documentation only)

[← Index](README.md)

This chapter collects every implementation name that is **visible in the archived documentation**. It is a set of constraints and clues for a compatible re-implementation. It is **not** the original source code, and nothing here was read from code.

Each row gives the evidence class and the source:
- **[E]** the name appears exactly so in the source;
- **[I]** inferred (the reasoning is given);
- **[U]** unknown.

## 1. Naming conventions

Source: W:Coding_guidelines@453, W:Coding_guideline@362, W:Documentation_guidelines@328.

| Rule | Detail | Ev. |
|---|---|---|
| Style | Camel case + "reduced Hungarian" notation | [E] |
| 1st prefix letter (scope) | `m` member, `p` method parameter, `i` interface parameter, `s` static; no letter for function scope | [E] |
| 2nd prefix letter (type) | `b` boolean, `e` enum, `n` integer/long, `r` real, `o` object/string, `g` generic | [E] |
| Examples | `clsHeimoZeilinger`, `mnCountOfHeimos`; observed `moDS_ID`, `mrWeight`, `poPattern`, `prThreshold`, `pnLevel`, `mnCounter`, `moDrivesAndTraces_OUT` | [E] |
| File / type prefixes | `clsXYZ` class; `XYZ` main class; `itfXYZ` interface; `tstXYZ` JUnit test; `tssXYZ` test suite; enums `eXYZ` (e.g. `eDataType`, `eContentType`, `eEntityType`, `eInterfaces`) | [E] (enum prefix: [I] from examples) |
| Files | One file, one class; no wildcard imports | [E] |
| Interfaces between modules | `I<a>_<b>_receive` / `I<a>_<b>_send`; data-store interfaces `D<a>_<b>_receive/_send`; older `…_recv` | [E] Checkstyle regex `(itf[A-Z][a-zA-Z0-9]*$)\|(([ID][0-9]_[0-9]*_(receive)\|(send))` (IMG:5/50/Eclipse_plugin_use_3.PNG); IMG:a/a6/Pa_example_uml.png |
| Module classes | `F<nn>_<CamelCaseName>`, e.g. `F57_MemoryTracesForDrives`; older `E<nn>_<Name>` | [E] |
| Javadoc | Templates `CHANGELOG` and `DOCUMENT (${user}) - insert description`, `@author`, date line `17.02.2013, 15:48:04`; ALT+SHIFT+J; tags TODO / FIXME / XXX; generated with `S:\ARSIN_V01\javadoc\gen_javadoc.bat` | [E] |
| Checkstyle | `checkstyle.xml` per project (e.g. `/DecisionUnits/checkstyle.xml`), suppressions file `checkstyle-supressio…` [sic, truncated] | [E] |

## 2. Packages and classes

| Name | Kind / role | Ev. | Source |
|---|---|---|---|
| `sim.ScenarioSelector` | Scenario selector GUI (main) | [E] | W:Scenario_Selector_GUI, Start_simulation_v1.png |
| `sim.SimulatorMain` | GUI entry point, MASON GUI | [E] | W:SimulatorMain |
| `sim.clsMain` | Non-graphical simulation | [E] | Start_simulation_v1.png, W:Simulator_Composition |
| `sim.clsEntitySelector`, `sim.clsFastEntityAdapter` | Adaptor windows [I] | [E] names | Start_simulation_v1.png |
| `sim.GetDefaultConfig` | Writes default properties to `Sim/config/default_not_in_use/` | [E] | W:Scenario_file |
| `clsSimulatorMain`, `clsScenarioSelector` | Names used by W:Eclipse_projects (differ from the `sim.*` files) | [E] | W:Eclipse_projects |
| packages `ARSsim.display`, `creation`, `creation.simplePropertyLoader`, `PropertiesInspector` | Sim project packages | [E] | Start_simulation_v1.png |
| `clsSimplePropertyLoader` | Scenario loader (`loader_type=SIMPLE_PROPERTY_LOADER`, `loader_version=3`) | [E] | W:Simulator_Composition |
| `clsProperties` (`writeProperties`, `getPropertyString`, `setProperty`) | Property container | [E] | W:Scenario_Selector_GUI, W:Static_Configuration_Parameter |
| `clsPropertiesInspector.propertyFilename` | Scenario editor | [E] | W:Scenario_Selector_GUI |
| `ARSsim.physics2D.physicalObject.clsMobileObject2D` | Physical object | [E] | Agent_inspector.png |
| `bw.physicalObjects.sensors.clsEntitySensorEngine` | Sensor engine | [E] | Agent_inspector.png |
| `bw.body.io.actuators.actionProxies` | Package of action-proxy interfaces | [E] | W:Entity_Creation |
| `clsEntityFactor.fillEntityMap()` [sic] | Entity factory | [E] | W:Entity_Creation |
| `entities.base` | Package of entity base classes | [E] | W:Eclipse_projects |
| `clsEntity`, `clsMobile`, `clsStationary`, `clsAnimate`, `clsInanimate`, `clsAnimal`, `clsARSIN`, `clsRemotebot`, `clsWallAxis`, + entity list of [07 §2.1](07-simulator-platform.md#21-implemented-entity-classes-e) | Entities | [E] | Entity_inheritance_hierarchy_.png, W:Simulator_Composition |
| `getDefaultProperties(String poPrefix)` (public static, returns `clsProperties`), `applyProperties(...)`, `getEntityType()` | Entity/DU configuration contract | [E] | W:Scenario_file, W:Entity_Creation |
| `P_DEBUG_LEVEL = "debuglevel"`, `moDebugLevel` | Static config example | [E] | W:Static_Configuration_Parameter |
| `clsBaseBody`, `clsSimpleBody`, `clsMeatBody`, `clsComplexBody`, `clsFlesh`, `clsExternalIO`, `clsInternalIO`, `clsInternalSystem`, `clsIntraBodySystem`, `clsInterBodyWorldSystem`, `clsBrainSocket` | Bodies | [E] | Body.png |
| `clsBaseDecisionUnit` / `BaseDecisionUnit` (abstract), `clsPsychoAnalysis` / `PsychoAnalysis`, `BDI`, `Subsumption`, `DUInterface` (`update`, `process`), `SensorData`, `SensorExtern`, `SensorIntern`, `ActionCommands`, `Command`, `Move`, `Turn` | DU framework | [E] | W:Decision_Unit_Framework, W:Eclipse_projects |
| `clsBaseDecisioinUnit` [sic], `clsPsychoAnalyses` [sic], `clsProcessor`, `clsBPsychicApparatus`, `clsBlockedContentStorage`, `clsShorttermMemory`, `clsKnowledgeBaseHandler` | Psychoanalytic DU (ARSi10/11) | [E] | Pa_uml.png |
| `ModuleBase` (abstract), `E40_NeurosymbolizationOfLibido`, `E41_Libidostasis`, `E43_SeparationIntoPartialSexualDrives`, `E45_LibidoDischarge`, `LibidoBuffer` | Modules (old numbering) | [E] | Pa_example_uml.png |
| `send_I1_9`, `recv_I1_9` | Module communication methods | [E] | W:Complex |
| package `pa._v38.modules` with `F46_MemoryTracesForPerception`, `F21_ConversionToSecondaryProcessForPerception`, `F23_ExternalPerception_focused`, `F51_RealityCheckWishFulfillment`, `F26_DecisionMaking`, `F52_GenerationOfImaginaryActions`, `F29_EvaluationOfImaginaryActions` | v38 module classes | [E] | W:Logging |
| `F47_ConversionToPrimaryProcess`, `F31_NeuroDeSymbolizationActionCommands` (`.java` files) | v38 module classes | [E] | Git_repo_view.png |
| `F57_MemoryTracesForDrives` | Module class | [E] | Textinspector.png |
| `F56_Desexualization_Neutralization` | Module class | [E] | W:F56 |
| Module classes for the other F-numbers | Follow the same pattern | [I] | Pattern above; exact names unknown [U] |
| package `pa._v38.interfaces.modules`; files `I0_1_receive.java` … `I0_4_receive.java`, `D2_3_receive.java`, `D3_5_receive.java`, `D3_5_send.java`, `D3_6_send.java`, `D3_7_send.java`, `D4_1_receive.java`, `D4_1_send.java`, `DummyInterface.java`, `eInterfaces.java` | Interface types | [E] | Eclipse_plugin_use_3.PNG |
| `clsConcept`, `clsDataStructureConv…` (truncated) | Classes open in the editor | [E] | Eclipse_plugin_use_3.PNG |
| package `pa._v38.decisionpreparation` | Logger name / package | [E] | W:Logging |
| `pa._v38.logger.clsLogger.specifyLoggers()` | Logging set-up | [E] | W:Logging |
| `logger.SelectiveFileAppender`; `commontools.Logger.JAnsiColorConsoleAppender`; `com.colorlog.log4j.AnsiColorConsoleAppender` | log4j appenders | [E] | W:Selective_Logging, W:Logging |
| `clsGetARSPath` (`GeneralTools/statictools/`) | Path resolution | [E] | W:Clone_the_ARSIN_V01_Repository, W:Eclipse_projects |
| `clsCodeletHandler`, `clsAC_EXECUTE_EXTERNAL_ACTION` | Codelets | [E] | Git_repo_view.png |
| Precondition constants `IS_DRIVE_SOURCE`, `NEED_SEARCH_INFO`, `SET_FOCUS_MOVEMENT`, `SET_INTERNAL_INFO` | Codelet preconditions | [E] | Git_repo_view.png |
| Action names `SEARCH1`, `FOCUS_MOVE_FORWARD`, `NULLOBJECT` | Actions | [E] | Git_repo_view.png |
| Log line formats `Decided Action[::WP::-1:ACTION:SEARCH1]`, `Phantasy image: []`, `LastAction: …, LastRealAction: …, ThisAction: …, UsedAction: …, mnCounter: 0`, `=== END OF SECONDARY PROCESS ===`, `Execute action codelets: [...]` | Runtime logging | [E] | Git_repo_view.png |
| `clsAffect`, `clsGoalTools`, `clsWordPresentationMeshGoal extends clsWordPresentationMesh` | Data structures (2012 tasks) | [E] | W:AufgabenVSVTWS2012 |

## 3. Interfaces

| Interface | Members | Ev. |
|---|---|---|
| `itfModuleMemoryAccess` | Six methods; full signatures in [05 §4](05-data-structures-and-memory.md#4-long-term-memory-access-api-wiki) | [E] |
| `itfSearchSpaceAccess` | Database-layer access | [E] name; members [U] |
| `DUInterface` | `update`, `process` | [E] |
| `I<a>_<b>_send` / `I<a>_<b>_receive` | One pair per v38 interface (list in [04 §1](04-module-catalogue.md#1-v38-module-table)) | [E] pattern; [I] that every v38 interface has such a pair |
| `D<a>_<b>_send` / `_receive` | Data-store interfaces | [E] pattern; numbering semantics [U] |

## 4. Data-structure classes

See [05 §2](05-data-structures-and-memory.md#2-implementation-class-tree-wiki) and [data-structures.puml](diagrams/data-structures.puml). All names there are [E].

Memory-related classes:

| Name | Ev. |
|---|---|
| `clsLongTermMemoryHandler` (implements `itfModuleMemoryAccess`) | [E] |
| `clsSearchSpaceManager` | [E] |
| `clsPsychicSpreadActivation.startSpreadActivation(...)` | [E] |
| `clsPsychicSpreadActivationNode` | [E] |
| `clsModuleBaseKB` | [E] |
| `clsDataStructureContainer` | [E] |
| `clsPair` | [E] |
| `DT3_PsychicIntensityStorage` | [E] |
| `DT1_LibidoBuffer` | [E] |

## 5. Enumerations and value sets (observed)

| Set | Values | Ev. | Source |
|---|---|---|---|
| Drive component | AGGRESSIVE, LIBIDINOUS | [E] | Textinspector.png |
| Partial drive id | UNDEFINED, ORAL (+ ANAL, PHALLIC, GENITAL from the parameter names) | [E]/[I] | Textinspector.png, W:Personality_Parameters |
| Organ (drive source) | STOMACH, STAMINA, RECTUM, LIBIDO | [E] | Textinspector.png |
| Orifice | ORAL_MUCOSA, TRACHEA, RECTAL_MUCOSA | [E] | Textinspector.png |
| Nutrition | CARBOHYDRATE, FAT, VITAMIN, MINERAL, PROTEIN, TRACEELEMENT, UNDIGESTABLE, WATER | [E] | Sim_stomach_fill_level.png |
| Entity type keys | ARSIN, REMOTEBOT, PLANT, CAN, CAKE, STONE | [E] | tutorial.properties |
| Entity Inspector values | Type ARSIN; Body COMPLEX; Mind PA | [E] | Agent_inspector.png |
| DU type keys | PA, REMOTE | [E] | tutorial.properties |
| Position type | RANDOM, LIST | [E] | W:Scenario_file |
| Loader | SIMPLE_PROPERTY_LOADER (version 3) | [E] | W:Scenario_file |
| Basic emotions | happiness/joy, anxiety, sadness, anger, satiation, elation (paper); inspector emotions anxiety, anger, elation, joy (W:Eclipse_projects) | [E] | P:142, W:Eclipse_projects |
| Old drive names (chart) | Nourish, Bite, Relax, Sleep, Repress, Deposit | [E] | Sim_drive-quota_of_affect_chart.png |
| SP predicates | hasNext, hasSuper, hasPart / partOf, PHI:ENTITY2IMAGE, PHANTASYFLAG, ACTION | [E] | paper Fig 6.8/6.9, Git_repo_view.png |
| Logger levels | TRACE, DEBUG, INFO, WARN, ERROR, FATAL | [E] (TRACE…FATAL range) | W:Logging |

## 6. Configuration files and keys

| Item | Ev. |
|---|---|
| `Sim/config/scenarios/*.properties` (scenario files), `Sim/config/images/` (scenario images) | [E] |
| `Sim/config/personality_parameters/decision_unit/default.properties`, `Sim/config/personality_parameters/body/default.properties` | [E] |
| Key `F<nn>.<NAME>.value` / `.description` | [E] |
| Scenario keys: see [07 §5.1](07-simulator-platform.md#51-scenario-files-e) | [E] |
| `entitygroups.<n>.overwritedecisionunitdefaults.processor.psychicapparatus.personality.parameter.file` | [E] |
| `body.personality.parameter.file` | [E] |
| `entitygroups.<n>.overwriteentitydefaults.immortal=TRUE`, `…shape.shape_fresh.image_path=…` | [E] |
| `log4j_[USERNAME].properties` (project Simulation); `log4j.properties` | [E] |
| `imp_basic` implementation-stage file (`-impstages`) | [E] name; format [U] |
| Resource paths `/World/src/resources/images/carrot_grayscale.png`, `/World/src/resources/images/cake.gif`, `/BW/src/resources/images/ARSIN.png` | [E] |
| Agent memory files edited in Protégé 3.4.4 (Frames) | [E] tool; file names/format [U] |

## 7. Behavioural contracts (from the text)

| Contract | Ev. | Source |
|---|---|---|
| World step = update → sense → process → execute, each phase over all entities | [E] | W:Simulator_Composition |
| The DU sees only `SensorData` and returns `ActionCommands` (temporal firewall) | [E] | W:Decision_Unit_Framework |
| Each psychic function runs once per cycle, in a fixed order | [E] | P:92/74, W:Complex |
| `recv_*` deep-copies its input and stores it until `process`; sending is centralised in ModuleBase and triggered by the processor | [E] | W:Complex |
| Each module has three process variants (dummy, development, final), selected by configuration | [E] | W:Complex |
| F21 increments the STM time each cycle | [E] | P:150 |
| DT3 allocation: demand from t−1…t−5; priority = strength × demand; allocation at t+1 | [E] | W:F56 |
| Personality parameters are constant during a run (no learning) | [E] | P:70–75, P:98–101 |
| L1/L2 are pass-through dummies | [E] | P:82/64 |

## 8. Unknown (must be designed by a re-implementation)

- Exact class names for most module classes, interface payload types, and the processor's group order. **[U]**
- The data format of the memory (ontology) files. **[U]**
- The numeric details of the F63 thresholds, the F56 division, and the defense selection. **[U]**
- The formats of the `imp_basic` file and the Data Logger output. **[U]**

## 9. Implemented names (psy-v38)

Added with the psy-v38 phase; behaviour and design choices are in [14](14-v38-design.md).

- **Packages.** `Sima/Psy` (`Psy.h`, `Psy.cpp`, `V38.cpp`, `Agent.h`, `Agent.cpp`). Documented names only: module ids `F01`…`F62` (42), interface ids `I<a>.<b>` (61 edges), store names `DT1`, `DT2`, `DT3`.
- **Classes (design names, not from the archive).** `Payload` (one interface's rows), `Module` (one F-module: id, name, activation function, inbox), `Processor` (registry, routing, cycle), `PsyContext` (stores, memory, parameters, body commands), `Repressed` (one DT2 entry), `ArsinAgent` (the agent entity, a `WorldEntity`).
- **Functions.** `BuildV38` (registers the 42 modules and the 61 edges), `BuildUc1` (the UC1 world), `DefaultDecisionUnitParameters`.
- **Parameter keys read by the modules** (all listed in `config/personality_parameters/decision_unit/default.properties`). Documented in 07 §5.2: `F07.SUPER_EGO_STRENGTH`, `F07.PSYCHIC_ENERGY_THRESHOLD`, `F07.PSYCHIC_ENERGY_PRIORITY`, `F56.ENERGY_REDUCTION_RATE_SEXUAL`, `F56.ENERGY_REDUCTION_RATE_SELF_PRESERV`, `F26.NUMBER_OF_GOALS_TO_PASS`, `F26.AFFECT_THRESHOLD`, `F45.PERCEPTION_REDUCE_FACTOR`, `F46.MATCH_THRESHOLD`, `F48.SPLITFACTOR_STOMACH`, `F64.SPLITFACTOR_*`, `F39.IMPACT_FACTOR`. Design names with no value in the archive: `F03.HOMEOSTASIS_STOMACH`, `F06.REPRESSION_THRESHOLD`, `F19.REPRESSION_THRESHOLD`, `F23.FOCUS_COUNT`, `F55.RULE_THRESHOLD`, `F56.LIBIDO_GENERATION_RATE`.
- **Seed data.** `config/memories/uc1-seed.json` gained the association `SATISFIES` between the SCHNITZEL TPM (id 3) and the stomach drive mesh (id 8), in both directions. This link is inferred **[I]**: the archive shows no link of this kind.
