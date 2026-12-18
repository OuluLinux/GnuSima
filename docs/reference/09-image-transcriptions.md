# 09 Image transcriptions

[← Index](README.md) · Inventory: [01 §5](01-sources-and-provenance.md#5-image-inventory-all-60-unique-wiki-article-images)

This chapter transcribes every information-bearing image in the archive: the 60 unique wiki article images, the 2 archived revisions of one of them, the wiki logo strip, and the ARS v38 site images. The overview raster is covered in [03](03-overview-graph.md).

Conventions:
- Text in quotes is transcribed verbatim **[E]**. Layout descriptions are observations **[E]**. Readings marked **[?]** are uncertain. Interpretations are marked "inferred" / **[I]**.
- "→" means an arrow in the image, in the arrowhead direction.
- OS user names and personal author tags visible in screenshots are replaced with `<username>` / `<user>` / `<author>`.
- Images were inspected at full resolution, and crowded diagrams were also zoomed in (ImageMagick crops).

## A. ARS v38 site images

Resized variants (-300x287, -300x100, -300x142, -300x186, -1024x637) verified as downscales of originals (ImageMagick RMSE 1.4–1.9% after resize) — same content.

### png_1.png

`AIMG:png_1.png` · 1669x1039 px

byte-identical (md5 43d6ed8e…) to web/overview/functional_model_110426_V38e_en_files/png_1_Q-Cq.png → same functional model v38e; see [03-overview-graph.md](03-overview-graph.md).
### ars_level_1.png

`AIMG:ars_level_1.png` · 478x458 px

"Agent Body" thick black ring; inside three circles: Ego (blue, top), Super-Ego (red, bottom-left), Id (green, bottom-right). Grey double arrows between Ego↔Super-Ego (down & up) and Ego↔Id (up & down). Yellow arrows: "Environmental Data" (into Ego, top), "Body Data" (into Ego, top-right), "Motor Control" (out of Ego, top-left), "Homeostatic Data" (into Id, bottom-right).
### ars_level_2.png

`AIMG:ars_level_2.png` · 478x458 px

same ring; yellow boxes outside/edge: "Action" (out, top-left; under "Motor Control"), "Environmental Perception" (under "Environmental Data"), "Body Perception" (under "Body Data"), "Self-preservation Drives" / "Sexual Drives" (at Id, bottom, "Homeostatic Data"). Ego contains dashed arc boundary and blue boxes "Selection of Action Plan/Conscious", "Selection of Desire/ Conscious"; "Defense Mechanisms" box at left between Ego and Super-Ego; Super-Ego red circle labelled "Super-Ego Rules"; diagonal green-blue band from Id to Ego with "Drive Track/Unconscious" and "Perception Track/ Unconscious". Grey arrows Ego↔Super-Ego.
### ars_level_2_loop.png

`AIMG:ars_level_2_loop.png` · 568x191 px

block layout. Left tall orange "Body/ World/ Physics". Orange rows: "Sexual Drives", "Self-preservation Drives", "Environment", "Body", and bottom "Action". Green "Drive Track/Unconscious", "Perception Track/ Unconscious"; red "Super-Ego Rules"; blue tall "Defense Mechanisms"; bottom blue "Selection of Action Plan/ Conscious", "Selection of Desire/ Conscious". Implied flow: inputs left→right top rows, back right→left in bottom row (loop) — direction inferred from layout (no arrows drawn).
### ars_level_3_loop.png

`AIMG:ars_level_3_loop.png` · 606x288 px

Left orange "Body/ World/ Physics"; orange "Sexual Drives", "Self-preservation Drives", "Environment", "Body", "Action". Green: "Libido Accumulation", "Affects", "Memory Traces", "Emer-sion" (row 1); "Emer-sion", "Libido dis-charge", "Affects" (row 2); blue "Memory Traces" (row 2 after Environment/Body); red "Super-Ego Rules"; blue "Defense Mechanisms", "Conversion to Secondary Process", "Selection of Drive-Wish", "Reality Check" (under Selection), "Composition of Action Plan", "Reality Check" (under Composition), "Motility Control" (next to Action). No arrows; loop direction inferred.
These images appear on ARS v38 "The Model" pages (see ars-model page text; Level 1/2/3 descriptions).

## B. Wiki images

### Brain_inspector.png

`IMG:8/86/Brain_inspector.png` · 1024x768 px · wiki page(s): Brain_Inspector

Windows 7 style screenshot. Behind: window "ARSini World V1.3" (menu "File") partially visible top-left. Front window title: "ARSIN_PA_0 (#2) - ARSIN - Brain Inspector" (Java coffee-cup icon; min/max/close).
- Top tab row (5 tabs): "PA-Modules" (selected), "PA-Memory", "Data Logger", "ARSin Overview", "Planning Overview".
- Left pane (~160px, split by draggable divider with grip dots): JTree root "Psychic Apparatus" (folder icon) with children "Modules", "Interfaces" (collapsed, key-style expand handles).
- Right pane: sub-tab row "FM Compact" (selected), "Functional Model", "Interface Data". Full-width button "Update graph...". Below: graph canvas (white) with square nodes (gradient fill) labelled F-numbers in monospace font, arrows with filled arrowheads.
- Node colours: yellow/orange = L1/L2 (F39, F40, F1, F2, F10, F11, F12, F13, F31, F32); green = Id (F41, F43, F3, F4, F48, F57, F49, F54, F37, F45, F18); blue = Ego (F56, F63, F6, F19, F14, F46, F35, F21, F20, F8, F61, F23, F51, F26, F52, F29, F30, F47, F53); red = Super-Ego (F55, F7). (F35, F14 and F46 are drawn blue.)
- Grid layout (rows): r1 F39 F40 F41 F43; r2 F48 F57 F49 F54 F56 … F6; r3 F1 F2 F3 F4 … F63 F55; r4 F10 F11 … F7; r5 F14 F46 F37 F35 F45 F18 … F19; r6 F12 F13; r7 F47 … F21 F20 F8; r8 F32 F31 F30 F29 F52 F26 F61; r9 F53 F51 F23.
- Edges read (direction by arrowhead): F39→F40→F41→F43→F48; F1→F2→F3→F4→F48; F48→F57→F49→F54→F56; F54→F63; F57→F14; F10→F11→F14; F12→F13→F14; F14→F46→F37→F35→F45→F18; F18→F63; F18→F7; F56→F55; F63→F55; F55→F7; F55→F6 [?]; F7→F6 [?]; F55→F19 [?]; F7→F19; F6→F20 (two lines [?]); F6→F8; F19→F21; F19→F20; F21→F20; F8→F20; F21→F61; F20→F26 and F8→F26 [?]; F20 or F8 → F29 (long line) [?]; F8→F51 [?]; F8→F23; F61→F23 [?]; F23→F51; F51→F26; F26→F52; F52→F29; F52→F47; F52→F53; F53→F29; F47→F46; F29→F30; F30→F31→F32. Crossing lines in the F6/F7/F19/F20/F8 area make several edges uncertain.
- NOTE: This module set (F3, F4, F41, F43, F63 present; F64/F65/F71/F69 absent) is an intermediate implementation version, differs from both v38 and paper 2015. Inference: GUI auto-lays out graph from module registry.
- Apparent interactions: tab switching; tree expand; "Update graph..." button refreshes graph.

### Textinspector.png

`IMG:8/81/Textinspector.png` · 750x550 px · wiki page(s): Brain_Inspector

Window title "ModuleF57". Tabs: "State" (selected), "Desc", "Time Chart", "Interface Data", "rcv I4_1", "snd I5_1", "Input vs. Output". Content: monospaced-ish text area with vertical & horizontal scrollbars:
"*** F57_MemoryTracesForDrives - Internal State of Module ***"
"** moDrivesAndTraces_OUT **"
" - |DM::QoA=0.32772:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=STOMACH:Orifice=ORAL_MUCOSA: :Internal=[::AS…"
" - |DM::QoA=0.10740:DComponent=LIBIDINOUS:PartialID=UNDEFINED:Organ=STOMACH:Orifice=ORAL_MUCOSA: :Internal=[::AS…"
" - |DM::QoA=0.00000:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=STAMINA:Orifice=TRACHEA: :Internal=[::ASSOCIATI…"
" - |DM::QoA=0.00000:DComponent=LIBIDINOUS:PartialID=UNDEFINED:Organ=STAMINA:Orifice=TRACHEA: :Internal=[::ASSOCIATI…"
" - |DM::QoA=0.38268:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=RECTUM:Orifice=RECTAL_MUCOSA: :Internal=[::A…"
" - |DM::QoA=0.14645:DComponent=LIBIDINOUS:PartialID=UNDEFINED:Organ=RECTUM:Orifice=RECTAL_MUCOSA: :Internal=[::AS…"
" - |DM::QoA=0.00125:DComponent=LIBIDINOUS:PartialID=ORAL:Organ=LIBIDO:Orifice=ORAL_MUCOSA: :Internal=[::ASSOCIATION…"
"** moDriveCandidates **" followed by the same first six DM lines.
Implementation clues (explicit in screenshot): module class name string "F57_MemoryTracesForDrives"; member names moDrivesAndTraces_OUT, moDriveCandidates (Hungarian "mo" prefix); DM toString format with fields QoA, DComponent (AGGRESSIVE/LIBIDINOUS), PartialID (UNDEFINED/ORAL), Organ (STOMACH, STAMINA, RECTUM, LIBIDO), Orifice (ORAL_MUCOSA, TRACHEA, RECTAL_MUCOSA), Internal=[::ASSOCIATION…]; interface tab names rcv I4_1, snd I5_1 (receive/send interface I4.1 / I5.1). The class string F57_MemoryTracesForDrives matches the v38 name "Memory traces for drives"; the 2015 paper renames F57 "Generation of Drive Representatives".

### Chart.png

`IMG:e/e8/Chart.png` · 750x550 px · wiki page(s): Brain_Inspector

Same "ModuleF57" window, tab "Time Chart" selected. Line chart: y-axis label "0 to 1" (ticks 0, 1), x-axis "Steps" 1..12, dashed vertical grid lines. ~7 series: black flat ≈0.38, purple rising ≈0.32→0.35, light grey flat ≈0.15, cyan rising ≈0.08→0.10, blue/red near 0. Legend row: "A.-.STAMINA", "A.-.STOMACH", "A.-.RECTUM", "L.-.STAMINA", "L.-.RECTUM", "L.O.LIBIDO", "L.-.STOMACH" (A=aggressive, L=libidinous, middle char = partial ("-" none, "O" oral) – inferred). Small dashed boxes at top-left/right corners (plot artefacts).

### Control_buttons.png

`IMG:4/4d/Control_buttons.png` · 380x783 px · wiki page(s): Simulator_GUI

Window "ARSini World V1.3" (menu "File"). Two-row tab header: row 1 "Displays", "Inspectors", "Model", "Eventlog"; row 2 "About" (selected), "Console". About panel: red one-eyed tentacled alien mascot image; heading "ARSin World V 1.0"; "By the ARS-Team..."; hyperlink "ars.ict.tuwien.ac.at"; German body text (same as Simulator_windows). Annotated (red callout labels added for wiki): "next step" → ▶| button, "pause" → green ❚❚ button, "restart simulation" → ■ button; step counter label "3"; right: "Time" combo box (dropdown arrow). Vertical scrollbar on About text.

### Simulator_windows.PNG

`IMG:7/70/Simulator_windows.PNG` · 1014x699 px · wiki page(s): Simulator_GUI

Two windows side by side (Windows 7 Aero frame).
LEFT window title "ARSini V1.3 ARSini World" (MASON Display2D). Top: empty text/status strip; toolbar: [layers icon (stacked lines)] [movie camera icon] [snapshot camera icon] [wrench/options icon] "Scale:" text field "1" with ◄•► spinner; "Skip:" text field "1" with ◄•► spinner. Canvas: world bounded by brick-texture wall border (brown/red bricks) on all four sides; white floor; red thick "Π"-shaped wall structure (two vertical bars + top horizontal bar) centered; green agent (round green blob with eyes = ARSin agent) inside the Π, with a black dot (centre); blue semicircular vision/sensor sector arcs (several concentric radii, pointing right, spanning ~180°, divided by radial lines into sectors); a plate of food (Schnitzel with fries/lemon, round plate) above the structure at top within the arc; two small blue dots right of the agent (other entities/stones? [?]). Horizontal and vertical scrollbars.
RIGHT window title "ARSini World V1.3" (MASON Console, customised): menu "File"; tabs row1 "Displays", "Inspectors", "Model", "Eventlog"; row2 "About" (selected), "Console". About content: mascot, "ARSin World V 1.0", "By the ARS-Team...", link "ars.ict.tuwien.ac.at", German paragraph begins "Eine der groeßten Herausforderungen fuer moderne Computersysteme stellen Anwendungen dar, die in der realen Welt stattfinden. Aktuelle Methoden der Kuenstlichen Intelligenz zeigen immer noch bedeutende Maengel beim Einsatz in solchen Szenarien. Einem bionischen Ansatz folgend, werden im Projekt ARS Modelle der menschlichen Wahrnehmung und Entscheidungsfindung untersucht um aus den Erkenntnissen technische Systeme zu verbessern. Die aktuelle Umsetzung des Modells bildet das ARSi09-Framework zur maschinellen Entscheidungsfindung fuer einen autonomen Agenten. Es ist eine technisch realisierte Spezifikation der Theorie der psychoanalytischen Metapsychologie. Die funktionalen Komponenten der menschlichen Entscheidungsfindung die in einer Top-Down-Analyse herausgearbeitet und spezifiziert wurden, sind dabei durch die eigentlichen Funktionen und durch die Verwendung von Schnittstellendefinitionen beschrieben und in der Entscheidungsfindungseinheit eines autonomen Agenten implementiert. Das aktuelle ARSi09-Framework und die darin umgesetzte psychoanalytische Theorie werden in einem simulierten autonomen Agenten auf die Probe …" (cut off). Bottom bar: ▶| (play/step), green ❚❚ (pause, highlighted), dark ■ (stop), label "At Start"; "Time" combobox.
Interpretation (inferred): MASON 13 Console + Display2D; standard MASON controls (play/pause/stop; Scale/Skip; layers; movie; snapshot; options).

### Agent_inspector.png

`IMG:2/22/Agent_inspector.png` · 381x699 px · wiki page(s): Inspektoren, Simulator_GUI

Window "ARSini World V1.3"; tabs as above with "Inspectors" selected. Top: list (JList with horizontal & vertical scrollbars) of inspected objects: "ARSsim.physics2D.physicalObject.clsMobileObject2D@6e9c…" (selected), "bw.physicalObjects.sensors.clsEntitySensorEngine@465bc…", third line partly hidden "…EntitySensorEngine…" [?]. Split-pane divider (dotted grip). Group "Location" showing "(100.0, 100.0)". Tab "ARS Entity Inspector" (single tab). Properties (bold label, plain value): "ID ARSIN_PA_0 (#2)", "UID 2", "Type ARSIN", "Body COMPLEX", "Mind PA", "Position X 96.00", "Position Y 101.00". Buttons stacked: "Entity Details...", "Body Details...", "Brain Details...", "ARSin Overview". Bottom buttons: "Empty List", "Detatch" [sic]. Bottom control bar: ▶|, green ❚❚, ■, counter "0", "Time" combobox.
Implementation clues (explicit): packages ARSsim.physics2D.physicalObject (class clsMobileObject2D), bw.physicalObjects.sensors (class clsEntitySensorEngine).

### Start_simulation_v1.png

`IMG:d/d4/Start_simulation_v1.png` · 1233x768 px · wiki page(s): Simulator_GUI

Eclipse SDK window "Java - Eclipse SDK"; menus File Edit Navigate Search Project Run Window Help; perspectives Java (active), Git Repository Exploring, Debug; Quick Access field. Project Explorer (tree, all with git decoration "[ARSIN_V01 master]"): DecisionUnitInterface, DecisionUnitMasonInspectors, DecisionUnits, ExtTools, Mason, MasonPhysics2D, Sim (expanded), …, TestApps. Sim/src packages: ARSsim.display, creation, creation.simplePropertyLoader, PropertiesInspector, sim (expanded: clsEntitySelector.java, clsFastEntityAdapter.java, clsMain.java, GetDefaultConfig.java, ScenarioSelector.java (selected), SimulatorMain.java, bubble.png, index.html, package.html), overview.html; then junit, JRE System Library [jre7], j3dcore.jar, j3dutils.jar, mason.jar, mason_physics2D.jar, vecmath.jar (each "- S:\ARSIN_V01\libraries"), folders config, logs. Outline view: "An outline is not available." Console: "<terminated> ScenarioSelector [Java Application] C:\Program Files\Java\jre7\bin\javaw.exe (Oct 18, 2012 11:54:25 AM)"; lines: "reading property file 'S:\ARSIN_V01\Sim\config\SamerUC1_2Playground.properties'" (preceded by partly hidden similar line), "reading property file 'S:\ARSIN_V01\Sim\config\simplePropertyLoader.main.properties'", "Image for scenario not found. Path: S:\ARSIN_V01\Sim\config\images\/World/src/resources/images/cake.gif", "reading property file 'S:\ARSIN_V01\Sim\config\surfer_andi.own.dont.touch.this.world.main.properties'", "Image for scenario not found. Path: S:\ARSIN V01\Sim\config\images\/BW/src/resources/images/ARSIN.png". Status bar "sim.ScenarioSelector.java - Sim/src".
Clues: classes sim.ScenarioSelector, sim.SimulatorMain, sim.clsMain, sim.clsEntitySelector, sim.clsFastEntityAdapter, sim.GetDefaultConfig; packages ARSsim.display, creation, creation.simplePropertyLoader, PropertiesInspector; libraries j3dcore, j3dutils, mason, mason_physics2D, vecmath; JRE 7; config dir Sim/config with *.properties and images; resource paths World/src/resources/images/cake.gif, BW/src/resources/images/ARSIN.png.

### ScenarioSelector.png

`IMG:c/cb/ScenarioSelector.png` · 687x666 px · wiki page(s): Scenario_Selector_GUI

Window title "ARS Scenario Selector - user: <username>" (OS username in title). Group box "Scenario": list with vertical scrollbar, items (bold): "Arscraft vs. Starcraft, ARS Craft: Bubble wars", "Alexander Wendt´s test environment", "PA Usecase: Anouk and Bodo, Alexanders Version", "Alexander Wendts Survival world", "Bite the Carrot UC1", "Clemens' testscenario", "Default Test Scenario for V38", "Isabella's test scenario for UC1", "Isabella's test scenario UC2", "PAUC: Adam, Schnitzel, Bodo 01" (partially cut [?]). Group "Description": label "Scenario Title:" (value empty); left grey image placeholder box (~120x120); short description text area with scrollbar: "short description  asd asd asd as d asd as d assadasd   sad sadasd asdsad   asd asd as ddasdasd"; labels "Field Size:", "Filename:" (values empty); long description area: "long description sadas sad sad asd as d asd as d asd asdasdas dsa d asd asd". Bottom row: checkboxes "impstage" (unchecked), "autostart" (checked), "adaptor" (unchecked); buttons "Start Scenario", "Exit", "Edit".

### RunConfigurationSimulatorMain1.png

`IMG:2/2e/RunConfigurationSimulatorMain1.png` · 795x682 px · wiki page(s): SimulatorMain

Eclipse "Run Configurations" dialog: header "Create, manage, and run configurations" / "Run a Java application" (green run icon). Left toolbar (new, duplicate, delete(red X), collapse, filter▼); filter field "type filter text"; tree: Eclipse Application, Java Applet, Java Application ▸ {GetDefaultConfig, Run Default (selected), ScenarioSelector}, JUnit, JUnit Plug-in Test, OSGi Framework; footer "Filter matched 9 of 9 items". Right: "Name: Run Default"; tabs Main (selected), Arguments, JRE, Classpath, Source, Environment, Common. "Project:" "Sim" [Browse...]; "Main class:" "sim.SimulatorMain" [Search...]; checkboxes (all unchecked): "Include system libraries when searching for a main class", "Include inherited mains when searching for a main class", "Stop in main". Buttons Apply, Revert (disabled), Run, Close; help "?".

### RunConfigurationSimulatorMain2.png

`IMG:e/ec/RunConfigurationSimulatorMain2.png` · 795x682 px · wiki page(s): SimulatorMain

Same dialog, tab "Arguments": Program arguments: "-config default_V38_test.properties" / "-autostart true"; VM arguments empty; Variables... buttons; Working directory: (•) Default: "${workspace_loc:Sim}", ( ) Other: (empty); Workspace..., File System..., Variables... (disabled).

### Console_settings.png

`IMG:a/ac/Console_settings.png` · 1299x56 px · wiki page(s): Selective_Logging

Eclipse view tab strip: Problems, @ Javadoc, Declaration, Search, Console (active, closable ✕), Call Hierarchy, Outline, Debug, Log Viewer; right-side console toolbar icons with a red rectangle highlighting two icons: "Show Console When Standard Out Changes" and "Show Console When Standard Error Changes" (identity inferred from Eclipse UI; tooltips not visible) [?].

### SelectiveAppender_config.png

`IMG:f/f1/SelectiveAppender_config.png` · 332x89 px · wiki page(s): Selective_Logging

Text (log4j properties, syntax-coloured):
"log4j.appender.A3=logger.SelectiveFileAppender"
"log4j.logger.F1=ERROR, A1,A3"
"log4j.logger.F2=ERROR, A1,A3"
Clue: class logger.SelectiveFileAppender; appenders A1, A3; logger names per module F1, F2.

### Clssimplepropertyloader.png

`IMG:6/67/Clssimplepropertyloader.png` · 872x509 px · wiki page(s): Simulator_Composition

UML sequence diagram (Enterprise Architect style, cream background). Lifelines: "SimpleProperty Loader :", "Memory :", "DecisionUnit :", "ARSIN :", "Stone :", "Scheduler :". Messages: SimplePropertyLoader→Memory "create"; Memory⇢SPL "memory" (return, dashed); SPL→DecisionUnit "create(memory)"; DU⇢SPL "decisioinunit" [sic]; SPL→ARSIN "create(decisiionunit)" [sic]; ARSIN→Scheduler "register"; ARSIN⇢SPL "ARSIN"; SPL→Stone "create"; Stone→Scheduler "register"; Stone⇢SPL "Stone"; then vertical ellipsis "• • •" (more entities).

### Scheduler.png

`IMG:d/d3/Scheduler.png` · 441x515 px · wiki page(s): Simulator_Composition

UML sequence: lifelines "Scheduler :", "Entity 1 :", "• • •", "Entity n :". Combined fragment "seq" containing: Scheduler→Entity1 "update"; →Entity n "update"; →Entity1 "sense"; →Entity n "sense"; →Entity1 "process"; →Entity n "process"; →Entity1 "execute"; →Entity n "execute". i.e. each phase is applied to all entities before next phase.

### Body.png

`IMG:e/e9/Body.png` · 940x410 px · wiki page(s): Simulator_Composition

UML class diagram: clsBaseBody (top) ◁— generalization from clsSimpleBody, clsMeatBody, clsComplexBody. clsMeatBody ◆—(composition) 1 clsFlesh. clsComplexBody ◆— composition (multiplicity 1 each) to: clsExternalIO, clsInternalIO (grouped in red dashed box labelled "IO"); clsInternalSystem, clsIntraBodySystem, clsInterBodyWorldSystem (green dashed box labelled "Biosystem", vertical small-caps text); clsBrainSocket (blue dashed box labelled "Brain"). (White rectangle artefacts covering part of image near clsFlesh — possibly erased content [?].)

### Entity_inheritance_hierarchy_.png

`IMG:f/f3/Entity_inheritance_hierarchy_.png` · 1040x474 px · wiki page(s): Entity_Hierarchy, Simulator_Structure

Class hierarchy (blue arrows with hollow-ish arrowheads pointing to parent). Legend: dark-red filled box "...... Abstract class".
- clsEntity (abstract) ← clsMobile (abstract), clsStationary (abstract)
- clsMobile ← clsAnimate (abstract), clsInanimate (abstract)
- clsAnimate ← clsAnimal (abstract), clsARSIN, clsRemotebot, clsFungusEater
- clsAnimal ← clsHare, clsLynx
- clsInanimate ← one box listing: clsApple, clsCan, clsCarrot, clsFungus, clsPlant, clsSchnitzel, clsSelf, clsSmartExcrement, clsStone, clsTomato, clsUnrealHealth, clsUraniumOre
- clsStationary ← clsRectangleStationary, clsBase, clsToilet, clsWallAxis
- clsWallAxis ← "Wall vert", "Wall hor" (labels with spaces; not cls-prefixed — probably instances/variants [?])

### Arsin_schema.png

`IMG:e/ec/Arsin_schema.png` · 985x524 px · wiki page(s): Simulator_Structure

Greyscale drawing of the ARSIN agent (blob body) with callouts: "2 Antennas" (two lines to the two antennae), "1 Eye" (to the large single eye), "6 Tentacles" (lines to bottom tentacles; only some visible).

### Body_diagram.png

`IMG:9/9e/Body_diagram.png` · 378x174 px · wiki page(s): Simulator_Structure

UML: BaseBody ◁— SimpleBody, ComplexBody, MeatBody (no cls prefix; empty attribute/method compartments).

### Sim_internal_systems.png

`IMG:0/0c/Sim_internal_systems.png` · 501x235 px · wiki page(s): Simulator_Structure

Bar chart (grey plot background), y 0–10. Categories (rotated x labels): "Energy", "Stomach Tension", "Intesti…" (truncated), "Health", "Stamina", "Temperature", "Int.Eng.Cons". Each category: upper bound line at 10 (dark grey horizontal), lower bound line (at ~1 for Stomach Tension and Intestine Pressure, 0 others [?]); bars: Energy ≈2 (black) plus lighter ≈1.5; Health ≈7 (two light bars); Temperature small ≈1; others ≈0. Title below "Internal Systems". Legend: ■ Energy, ■ Stomach Tension, ■ Intestine Pressure, ■ Health, ■ Stamina, ■ Temperature, ■ Int.Eng.Cons, ■ Lower Bound, ● Upper Bound. (JFreeChart look.)

### Sim_homeostasis_symbols.png

`IMG:a/ab/Sim_homeostasis_symbols.png` · 1650x800 px · wiki page(s): Simulator_Structure

Gnuplot-style line chart. y "0 to 1" (0..1, ticks 0.2), x "Steps" 0..500 (ticks 25). Legend: Adrenalin, Blood sugar, Health, Intestine pressure, Stamina, Stomach tension, Stomach pain (legend sample colours render inconsistently at full vs cropped resolution → colour mapping uncertain; plausible: Adrenalin red, Blood sugar green, Health blue, Stamina cyan, Stomach tension magenta, Stomach pain yellow). Observed behaviour: Health ~1 until ~250 then slowly declines to ~0.69 at 500; Stamina saw-tooth 0.7–1.0; red & green lines decline from 0.62 linearly, jump up at ~230 and ~343 (eating events); magenta step 0.62 → 0 at ~177, 0.28 from ~230 to ~328, 0 to ~343, 0.28 to end; yellow rises exponentially after ~230, resets at ~290 and ~443 (peak 0.87).

### Sim_drive-quota_of_affect_chart.png

`IMG:d/d4/Sim_drive-quota_of_affect_chart.png` · 1650x800 px · wiki page(s): Simulator_Structure

Line chart y "Quota of Affects" 0..1, x "Steps" 0..500. Legend (colours from crop): Nourish (red), Bite (green), Relax (blue), Sleep (purple), Repress (cyan), Deposit (orange-red). Nourish rises to 1.0 ~step 50 then decreases, jumps back at ~230 and ~343; Bite rises 0.3→0.87 until ~230 then dips; Relax saw-tooth; Sleep small saw-tooth ≤0.22; Repress step 0.92→0 (~177), 0.77 at 230–328 and 343–500; Deposit step 0.69 → 0 at 177, 0.18 later. Drive names Nourish/Bite/Relax/Sleep/Repress/Deposit = older (pre-v38 "drive" set) [explicit labels].

### Sim_stomach_fill_level.png

`IMG:f/f5/Sim_stomach_fill_level.png` · 484x239 px · wiki page(s): Simulator_Structure

Bar chart (JFreeChart look), y 0..5, title/x-axis "Nutritions". Categories: Energy, CARBOHYDRATE, FAT, VITAMIN, MINERAL, PROTEIN, TRACEELEMENT, UNDIGESTABLE, WATER. Energy bar ≈2.1 (black + grey); others small ≈0.3–0.7 with lower bound (dark line ≈0.3) and upper bound (white line ≈1.2); Energy upper ≈5 [?]. Legend: ■ Energy, ■ Nutrition, ■ Lower Bound, ● Upper Bound, △ Max Value. Clue: nutrition enum names CARBOHYDRATE, FAT, VITAMIN, MINERAL, PROTEIN, TRACEELEMENT, UNDIGESTABLE, WATER.

### Sim_sequence.png

`IMG:2/28/Sim_sequence.png` · 2291x2525 px · wiki page(s): Simulator_Structure

UML sequence. Lifelines: "Scheduler", "World Creator", "Entity 1", "…", "Entity n". Scheduler→World Creator "Create"; World Creator→Entity 1 "Create", Entity 1⇢WC "Entity"; WC→Entity n "Create", Entity n⇢WC "Entity"; WC⇢Scheduler "EntityList". Then combined fragment "loop": Scheduler→Entity 1 "update", →Entity n "update"; →E1 "sense", →En "sense"; →E1 "process", →En "process"; →E1 "act", →En "act" (italic). NOTE: last phase named "act" here vs "execute" in Scheduler.png (Simulator_Composition) — naming discrepancy.

### Richbody_uml.png

`IMG:1/1e/Richbody_uml.png` · 3614x1354 px · wiki page(s): Simulator_Structure

UML (viewed in two crops). AbstractBody (italic = abstract) ◁— Rich. Rich ◆— composition to: InterBodyWorldSystem, IntraBodySystem, ReflexSystem, InternalSystem.
- InterBodyWorldSystem ◆— DamageLightning, DamageBump, ConsumeFood
- IntraBodySystem ◆— DamageNutrition, BodyColor, Growth, DamageTemperature
- ReflexSystem ◆— PainReflex
- InternalSystem ◆— Health, FastMessenger, SlowMessenger, Temperature, Flesh, Stomach, EnergyConsumption, Stamina
(No cls prefixes; no multiplicities.) Compare Body.png where complex body = clsComplexBody with clsInternalSystem/clsIntraBodySystem/clsInterBodyWorldSystem, clsExternalIO/clsInternalIO, clsBrainSocket (ReflexSystem absent there).

### Decisionunit_uml.png

`IMG:5/5f/Decisionunit_uml.png` · 3609x1733 px · wiki page(s): Decision_Unit_Framework, Mind

UML with three package frames (tabbed folders): "World", "DUInterface", "DecisionUnit".
- World: "ARSIN Agent".
- DUInterface: "<<interface>> DUInterface"; "SensorData" ◆— (composition) members: abstract SensorExtern ◁— Vision, "…"; abstract SensorIntern ◁— "Fast Messenger", "…" (the subclasses are the composed parts); "ActionCommands" ◆— abstract Command ◁— Move, Turn, "…".
- DecisionUnit: abstract (italic) BaseDecisionUnit ◁— PsychoAnalysis, BDI, Subsumption, "…".
- Relations: ARSIN Agent ◆—— <<interface>> DUInterface (agent composes DU via interface); ARSIN Agent ◆—— SensorData and ActionCommands (shared line, read as composition from agent) [line routing interpretation]; BaseDecisionUnit ◇—— (aggregation) SensorData and ActionCommands (line with jumper arc over the other line) [interpretation]; BaseDecisionUnit - - -▷ DUInterface (dashed realization: BaseDecisionUnit implements DUInterface).

### Pa_uml.png

`IMG:9/94/Pa_uml.png` · 807x316 px · wiki page(s): Complex, Psychoanalytically_Inspired_Decision_Unit

UML: clsBaseDecisioinUnit [sic, typo in image] ◁— "alternative Decision Units", clsPsychoAnalyses [sic? "Analyses"]. clsPsychoAnalyses ◇— (aggregation, diamond at clsPsychoAnalyses) clsProcessor; clsPsychoAnalyses ◇—clsBPsychicApparatus [diamond on line near clsBPsychicApparatus/left side — reading: clsPsychoAnalyses aggregates clsBPsychicApparatus via line from left]; clsBPsychicApparatus ◇— "F01 - F66"; clsBlockedContentStorage, clsShorttermMemory, clsKnowledgeBaseHandler joined by a bracket line to the aggregation diamond at clsBPsychicApparatus left side (i.e. aggregated by clsBPsychicApparatus) [routing interpretation; the diamond at left of clsPsychoAnalyses connects to vertical line that also feeds clsBPsychicApparatus — ambiguous]. Note "clsBPsychicApparatus" with "B" (unknown meaning).

### Pa_example_uml.png

`IMG:a/a6/Pa_example_uml.png` · 3553x1173 px · wiki page(s): Complex, Psychoanalytically_Inspired_Decision_Unit

UML: abstract ModuleBase (italic) ◁— E40_NeurosymbolizationOfLibido, E41_Libidostasis, E43_SeparationIntoPartialSexualDrives, E45_LibidoDischarge. Separate class LibidoBuffer (not under ModuleBase). Each class realises (dashed, hollow triangle) <<interface>> types:
- LibidoBuffer: D1_2_send, D1_4_send, D1_3_recv, D1_1_recv
- E40_NeurosymbolizationOfLibido: I1_8_recv, I1_9_send
- E41_Libidostasis: I1_9_recv, I1_10_send, D1_1_send, D1_2_recv
- E43_SeparationIntoPartialSexualDrives: I1_10_recv, I2_17_send
- E45_LibidoDischarge: I2_8_recv, I2_16_send, D1_3_send, D1_4_recv
Pattern (explicit): interface names <I|D><a>_<b>_<send|recv>; module classes named E<nn>_<CamelCaseName> (older "E" numbering, pre-F); D1_x = data-store interfaces of the libido buffer (D1 ≈ DT1 Libido buffer, inferred).
- Correction to **Pa_uml.png** (above), after 2× zoom: aggregation diamonds are on the LEFT ends of clsPsychoAnalyses and clsBPsychicApparatus; both connect to one shared line bus that also joins clsBlockedContentStorage, clsShorttermMemory, clsKnowledgeBaseHandler. Reading: clsPsychoAnalyses aggregates clsBPsychicApparatus, and clsBPsychicApparatus aggregates the three storage classes (most plausible), but the shared bus is ambiguous [?]. clsPsychoAnalyses ◇— clsProcessor (diamond at right end of clsPsychoAnalyses); clsBPsychicApparatus ◇— "F01 - F66".

### Drive_satisfaction.jpg

`IMG:6/62/Drive_satisfaction.jpg` · 1190x652 px · wiki page(s): Drives

Block diagram (cream group boxes with grey title bars; grey rounded blocks). Groups & members:
- "Action Executors": BEAT, EAT, GIVE, "...".
- "Body Systems": Visiual Information [sic], Erogenous Zones System, Stomach System, "...".
- "Sensor Extern": Sensor Vision, "...".
- "Messanger Systems" [sic]: Fast Messanger, Slow Messanger.
- "Psychic Apparatus": Perception, Psychic Intensity Discharge, Libido, group "Drive Buffer" containing "Drive Buffer Sexual" {Oral Aggr, Oral Lib, Anal Aggr, ...} and "Drive buffer Self Preservation" {Stomach Aggr, Stomach Lib, Rectum Aggr, ...}; Drive Generation; Act Analyses; Action Generation.
Arrows: BEAT→Visiual Information; EAT→Erogenous Zones System; EAT→Stomach System and Visiual Information (branch with vertical line from EAT to both) [?]; Visiual Information→Sensor Vision→Perception→Psychic Intensity Discharge→Drive Buffer; Libido→Drive Buffer Sexual; Erogenous Zones System→Fast Messanger→Drive Buffer (Sexual/boundary); Stomach System→Slow Messanger→Drive buffer Self Preservation; Drive Buffer→Drive Generation→Act Analyses; Act Analyses→Drive Buffer (up); Act Analyses→Action Generation→Action Executors.

### Body_feedback.jpg

`IMG:6/66/Body_feedback.jpg` · 1374x493 px · wiki page(s): Drives

Outer frame titled "1) und 2)". Groups: "Action Executors" {EAT, EXCREMENT, MOVE, ...}; "Body Systems" {Erogenous Zones System, Digestive System, Stamina System, ...}; "Messanger Systems" {Fast Messanger, Slow Messanger}; "Psychische Intensität" {Libido, Sexual, Selbsterhaltung}; block "Action Generation". Arrows: EAT→Erogenous Zones System; EAT→Digestive System; EXCREMENT→Digestive System; MOVE→Stamina System; Erogenous Zones System→Fast Messanger; Digestive System→Slow Messanger; Fast Messanger→Sexual; Fast Messanger→Selbsterhaltung; Slow Messanger→Selbsterhaltung; Stamina System→Selbsterhaltung; "..."(body)→Selbsterhaltung; Libido→Sexual; Action Generation→Action Executors.

### Self_preservation_drives.jpg

`IMG:7/76/Self_preservation_drives.jpg` · 836x521 px · wiki page(s): Drives

"Personality Parmeters" [sic] → "Drive Buffers" group. "Internal Sensors" {Bloodsugar, Rectum Tension, Stamina, Erogenous Zones}. Drive Buffers {Drive Buffer Stomach Aggressiv, Drive Buffer Stomach Libidinous, Drive Buffer Rectum Aggressiv, Drive Buffer Rectum Libidinous, Drive Buffer Stamina Aggressiv, Drive Buffer Stamina Libidinous}. Arrows: Bloodsugar→Stomach Aggressiv & Stomach Libidinous; Rectum Tension→Rectum Aggressiv & Libidinous; Stamina→Stamina Aggressiv & Libidinous; Erogenous Zones→Drive Buffers (group); each buffer→ large block "Generation of Drives".

### Sexual_Drives.png

`IMG:e/ef/Sexual_Drives.png` · 743x592 px · wiki page(s): Drives

Hand-drawn (MS Paint style) hydraulic metaphor: pipe "Libidostream" branching into three pipes filling three containers (blue liquid): "Oral aggressiv", "Oral libidinous", "Anal aggressiv"; each container has a tap/valve at bottom right labelled "erogenous zone oral aggressiv" / "erogenous zone oral libidinous" / "erogenous zone anal aggressiv" with outflow arrow "pleasure". (i.e., libido fills partial-drive buffers; stimulation of erogenous zone discharges → pleasure.)
- Archived revisions images/archive/6/66/20130619095606!Body_feedback.jpg and 20130619095656!Body_feedback.jpg: byte-identical to each other (md5 fdc1aafe…), 1374x493; differ from current only in the second Body Systems box: "Stomach System" (archived) vs "Digestive System" (current). Otherwise same diagram. Unreferenced by pages (file history only).

### Datastructures.jpg

`IMG:7/7b/Datastructures.jpg` · 619x691 px · wiki page(s): Datenstrukturen

UML class diagram (italic = abstract). Fields with visibility (# protected, - private):
- clsDataStructurePA (abstract): #moDS_ID : int; #moDataStructureType : eDataType; #moContentType : string
- clsPrimaryDataStructure (abstract) ◁ clsDataStructurePA
  - clsPhysicalRepresentation (abstract) ◁ clsPrimaryDataStructure
    - clsPhysicalStructureComposition (abstract) ◁ clsPhysicalRepresentation: #moExternalAssociatedContent : ArrayList<clsAssociation>; #moAssociatedContent : ArrayList<clsAssociation>
    - clsThingPresentation ◁ clsPhysicalRepresentation: -moContent : object
    - clsThingPresentationMesh ◁ clsPhysicalStructureComposition: -moContent : string
  - clsHomeostaticRepresentation (abstract) ◁ clsPrimaryDataStructure
    - clsDriveMesh ◁ clsHomeostaticRepresentation: -moContent : string; -mrPleasure : double; -mrCathegoryAnal : double; -mrCathegoryGenital : double; -mrCathegoryOral : double; -mrCathegoryPhalic : double [sic spellings]
- clsAssociation (abstract) ◁ clsDataStructurePA: #mrWeight : double; #moAssociationElementA : clsDataStructurePA; #moAssociationElementB : clsDataStructurePA
  - subclasses: clsAssociationAttribute, clsAssociationPrimary, clsAssociationSecondary (-moPredicate : string), clsAssociationTime, clsAssociationDriveMesh, clsAssociationWordPresentation
- clsSecondaryDataStructure (abstract) ◁ clsDataStructurePA: #moContent : string
  - clsWordPresentation ◁ clsSecondaryDataStructure
  - clsLogicalStructureComposition (abstract) ◁ clsSecondaryDataStructure: #moInternalAssociatedContent : ArrayList<clsAssociation>; #moExternalAssociatedContent : ArrayList<clsAssociation>
    - clsWordPresentationMesh ◁ clsLogicalStructureComposition
Naming convention evidence: prefixes mo (member object), mr (member real/double), e (enum type eDataType), cls (class).

### Desexualization.jpeg

`IMG:e/e6/Desexualization.jpeg` · 1036x817 px · wiki page(s): F56_–_Desexualization/Neutralization

Flow diagram with three large pale-yellow circles numbered "1", "2", "3" (grey big digits) marking phases. Cloud "Drive Tension" ⇒ (double arrow) into rounded box "F56: Desexualization/ Neutralization" with dash-dot parameter boxes "Intensity Reduction Rate" (on input) and "Libido Generation Rate". Arrows from F56 to note-shaped method boxes: "convertDriveTensionToFreePsychicIntensity()" (phase 1), "checkConsumedIntensity()" (phase 3), "generateLibido()" (phase 3) → arrow to "F48: Accumulation of Quota of Affects for Drives"; "divideIntensity()" and "allocateIntensity()" (phase 2). F56 — "Neutralized Intensity" (param box) — cylinder "DT3 Psychic Intensity Storage" (inside a rectangle with F56); DT3 ⇒ F48 (double arrow); DT3 ⇒ "Module 1", "Module 2", "Module 3", "Module n" (double arrows) labelled "Intensity to Allocate". Box around Module 1 with dash-dot attribute boxes: "Module  Number", "Module Strenght" [sic], "Psychic Intensity Request", "Consumed Psychic Intensity".
Clues: methods convertDriveTensionToFreePsychicIntensity(), divideIntensity(), allocateIntensity(), checkConsumedIntensity(), generateLibido() (wiki text names divideFreePsychicIntensity() — name discrepancy with "divideIntensity()" in image); per-module fields module number, module strength, psychic intensity request, consumed psychic intensity.

### bubbles.png

`IMG:bubbles.png` · 135x29 px · wiki page(s): not referenced by article content (wiki skin/logo asset)

Row of six small alien "bubble" mascots (one-eyed, antennae) in colours red, green, blue, red, green, blue. Likely the wiki logo strip (ARSIN agent colour variants).

### DecisonMaking.png

`IMG:d/d5/DecisonMaking.png` · 577x459 px · wiki page(s): Selection_track

Two halves. "a) Component Model": stacked blue rounded blocks: "Extraction of Goals", "Preparation of goals", "Decision Making – Selection of Need", "Preparation of Action Plans", "Decision Making - Evaluation of Reachable Goals". "b) Process Model": vertical flow with steps: "1a) Extract possible, reachable goals"; parallel inputs "1b) Extract Feelings", "1c) Extract Drives"; "2a) Initialize new goals / 2b) process continued goal"; "3) Select one need and all applicable, reachable goals" (1b, 1c join here); "4a) Generate plans for each reachable goals / 4b) Calculate effort for each goal"; "5) Select one reachable goal to execute" → output arrow; feedback loop "6) Provide selected, reachable goal to 2b)" back to step 2.

### DecisonMaking2.png

`IMG:b/b5/DecisonMaking2.png` · 537x851 px · wiki page(s): Selection_track

Data-flow: blue boxes (rect = Ego function; rounded = ?): "F21: Conversion to secondary process for perception" —"Perceived Image, Acts"→ "Fxx: Extraction of reachable goals" —"Perceived Image, Reachable Goals"→ "F23: External perception (focused)" (rounded) —"Reduced Perceived Image, Reachable Goals"→ "F51: Reality check wish fulfillment" —"Initialized Reachable Goals"→ "F26: Decision making". "F20: Inner perception (affects)" (rounded) —"Feeling Goals"→ F26; "F8: Conversion to secondary process for drive-wishes" —"Drive Goals"→ F26. F26 —"Reduced Reachable Goals"→ "F52: Generation of imaginary actions" → "F53: Reality check action planning" → "F29: Evaluation of imaginary actions" (rounded) → "Action". Two vertical side bars: green "Short Term Memory" (outer) and blue "Environmental Image" (inner). STM→F23 "Previous Action"; STM→F51 "Previous Goal, Previous Action"; F51→EnvImage "Reduced Perceived Image"; EnvImage→F51 "Environmental Image"; STM→F26 "All Previous, Reachable Goals"; F26→STM "Selected Drive Goal/Feeling Goal"; EnvImage→F52 and →F53 "Environmental Image"; F29→STM "Selected Reachable Goal, Action". ("Fxx" = then-unnumbered function, later F69 Extraction of possible goals — inference.)

### Position_and_orientation.jpg

`IMG:8/8e/Position_and_orientation.jpg` · 990x782 px · wiki page(s): Position_and_Orientation

World with brick border; axes: origin "0" top-left, "X" arrow right along top, "Y" arrow down along left (screen coordinates, y downward). Centered agent (green) with axis cross labelled angles: right "0", down "π/2", left "π", up "3π/2" (angles increase clockwise on screen). Blue vision semicircle (three radii arcs, radial lines) facing up (towards 3π/2).

### Eclipse-projects.png

`IMG:f/f8/Eclipse-projects.png` · 945x709 px · wiki page(s): Eclipse_projects

Project dependency diagram; coloured rounded group outlines with legend: grey-blue "DecisionUnitInterface", green "DecisionUnit", light grey "Simulation", red "DecisionUnitMasonInspectors", brown "MASON, MASONPhysics2D, ExtTools", olive/gold "World".
Nodes: DecisionUnitMasonInspectors (red group); DecisionUnits, ARSMemory, AlternativeDecisionUnits (green group); DecisionUnitInterface (blue-grey group); EntityBase-Body-ARSIN, BodyEntityMasonInspectors, Entities (gold "World" group, L-shaped); Simulation (light grey); Mason (brown); GeneralTools (standalone box with many incoming arrows from all sides = used by everything).
Arrows (dependency "uses", read from arrowheads; dense curves → some uncertain [?]): DecisionUnitMasonInspectors→DecisionUnitInterface; DecisionUnitMasonInspectors→DecisionUnits; DecisionUnitMasonInspectors→AlternativeDecisionUnits; DecisionUnits→DecisionUnitInterface; ARSMemory→DecisionUnits (arrow up into DecisionUnits); AlternativeDecisionUnits→DecisionUnitInterface; EntityBase-Body-ARSIN→DecisionUnitInterface; EntityBase-Body-ARSIN→DecisionUnits; EntityBase-Body-ARSIN→ARSMemory; EntityBase-Body-ARSIN→AlternativeDecisionUnits; BodyEntityMasonInspectors→EntityBase-Body-ARSIN; BodyEntityMasonInspectors→Entities; BodyEntityMasonInspectors→Mason; BodyEntityMasonInspectors→DecisionUnitMasonInspectors (curve up); BodyEntityMasonInspectors→DecisionUnitInterface [?]; Entities→EntityBase-Body-ARSIN; Entities→AlternativeDecisionUnits; Entities→DecisionUnitInterface (curve) [?]; Simulation→Entities; Simulation→EntityBase-Body-ARSIN; Simulation→DecisionUnitInterface; Simulation→Mason; Simulation→DecisionUnits/ARSMemory/AlternativeDecisionUnits (long curves around left) [?].

### Git_repo_view.png

`IMG:6/61/Git_repo_view.png` · 1684x1008 px · wiki page(s): Clone_the_ARSIN_V01_Repository

Eclipse "Git Repository Exploring - Eclipse SDK". Git Repositories view: "ARSIN_V01 [master ↑6] - S:\ARSIN_V01\.git" with Branches, Tags, References, Remotes, "Working Directory - S:\…" (selected) and context menu: "Add to Index", "Import Projects..." (highlighted), "Copy Path to Clipboard  Ctrl+C", "Paste Repository Path or URI  Ctrl+V". Console tab (others: Properties, History, Synchronize, Git Staging, Git Reflog): "<terminated> ScenarioSelector [Java Application] C:\Program Files\Java\jre7\bin\javaw.exe (Oct 25, 2012 10:15:08 AM)" then log lines:
"EXTERNAL ASSOCIATED CONTENT: PHI:ENTITY2IMAGE" / "INTERNAL ASSOCIATED CONTENT" / "ENTITY:CAKE(null:null)," / "EXTERNAL ASSOCIATED CONTENT" / "::TP::-1:PHANTASYFLAG:TRUE,,::WP::-1:PHANTASYFLAG:TRUE," /
"(clsCodeletHandler.java:342) - Execute action codelets: [clsAC_EXECUTE_EXTERNAL_ACTION, Preconditions: [IS_DRIVE_SOURCE, NEED_SEARCH_INFO, SET_FOCUS_MOVEMENT, SET_INTERNAL_INFO…" /
"(F52_GenerationOfImaginaryActions.java:206) - Decided Action[::WP::-1:ACTION:SEARCH1]" /
"(F47_ConversionToPrimaryProcess.java:114) - Phantasy image: []" /
"(F31_NeuroDeSymbolizationActionCommands.java:210) - LastAction: FOCUS_MOVE_FORWARD, LastRealAction: NULLOBJECT, ThisAction: SEARCH1, UsedAction: SEARCH1, mnCounter: 0" /
"(F31_NeuroDeSymbolizationActionCommands.java:359) - === END OF SECONDARY PROCESS ===". Status "1 items selected".
Clues (explicit): source files clsCodeletHandler.java, F52_GenerationOfImaginaryActions.java, F47_ConversionToPrimaryProcess.java, F31_NeuroDeSymbolizationActionCommands.java; codelet class clsAC_EXECUTE_EXTERNAL_ACTION; precondition constants IS_DRIVE_SOURCE, NEED_SEARCH_INFO, SET_FOCUS_MOVEMENT, SET_INTERNAL_INFO; action names SEARCH1, FOCUS_MOVE_FORWARD, NULLOBJECT; field mnCounter (mn = member int prefix, inferred); toString formats "::TP::-1:…", "::WP::-1:ACTION:SEARCH1", "PHI:ENTITY2IMAGE", PHANTASYFLAG.

### After_import.png

`IMG:2/29/After_import.png` · 1233x768 px · wiki page(s): Clone_the_ARSIN_V01_Repository

"Java - Eclipse SDK", Project Explorer after import: DecisionUnitInterface, DecisionUnitMasonInspectors, DecisionUnits, ExtTools, Mason, MasonPhysics2D, Sim, TestApps, "> World" (">" = has uncommitted changes), all "[ARSIN_V01 master]". Outline: "An outline is not available." Console: "No consoles to display at this time."

### ImportSelect.png

`IMG:1/1e/ImportSelect.png` · 525x552 px · wiki page(s): Clone_the_ARSIN_V01_Repository

Eclipse "Import" wizard page "Select": "Create new projects from an archive file or directory."; "Select an import source:" filter "type filter text"; tree General{Archive File, Existing Projects into Workspace (selected), File System, Preferences}, CVS, Git, Install, Plug-in Development, Run/Debug, Tasks, Team; buttons ?, < Back (disabled), Next >, Finish (disabled), Cancel.

### SelectProjects.png

`IMG:c/cd/SelectProjects.png` · 650x731 px · wiki page(s): Clone_the_ARSIN_V01_Repository

"Import Projects": "Select a directory to search for existing Eclipse projects." (•) Select root directory: "C:\ARSIN_V01" [Browse...]; ( ) Select archive file. Projects (all checked): DecisionUnitInterface, DecisionUnitMasonInspectors, DecisionUnits, ExtTools, Mason, MasonPhysics2D, Sim, TestApps, World (each "(C:\ARSIN_V01\<name>)"). Buttons Select All, Deselect All, Refresh. [ ] Copy projects into workspace; Working sets: [ ] Add project to working sets; Finish.

### Git_clone_repo.png

`IMG:b/bc/Git_clone_repo.png` · 821x436 px · wiki page(s): EGIT

"Git Repository Exploring - Eclipse": empty "Git Repositories" view; red hand-drawn circle highlights the toolbar icon "Clone a Git Repository" (identity inferred from EGit; 2nd of three GIT icons). Properties view (Property | Value). Status "0 items selected".

### Git_repo_expl_view.png

`IMG:f/f2/Git_repo_expl_view.png` · 821x436 px · wiki page(s): EGIT

Same as above without red circle (empty Git Repositories view).

### Git_view_working.png

`IMG:b/b6/Git_view_working.png` · 816x436 px · wiki page(s): EGIT

Git Repositories view: "ARSIN_V01 - C:\Users\<user>\GIT\ARSIN_V01\.git [master]" with Branches, Tags, References, Remotes, "Working directory - C:\Users\<user>\GIT\ARSIN_V01" (selected). Status "1 items selected".

### Tortoise_git_clone.png

`IMG:1/15/Tortoise_git_clone.png` · 419x332 px · wiki page(s): TortoiseGIT

"Git clone - TortoiseGit" dialog. Clone Existing Repository: URL "ssh://USERNAME@vesta.ict.tuwien.ac.at/home/pr…" (truncated; placeholder USERNAME) [Web▼]; Directory "S:\ARSIN_V01" [Browse]; [ ] depth (0), [ ] Recursive, [ ] Clone into Bare Repo, [ ] Branch, [ ] No Checkout; [x] Load Putty Key (empty combo, "..."); From SVN Repository section (disabled): Trunk "trunk", Tags "tags", Branch "branches", From "0", Username. OK/Cancel/Help. Clue: repository host vesta.ict.tuwien.ac.at over ssh (path truncated — unknown).

### Git_commit.png

`IMG:d/d9/Git_commit.png` · 779x626 px · wiki page(s): TortoiseGIT

"S:\ARSIN_V01 - Commit - TortoiseGit": Commit to: master; [ ] new branch; Message "enter commit message" (counter 1/21); [ ] Amend Last Commit; [ ] Set commit date; [Add Signed-off-by]; Changes made: Check: All None Unversioned Versioned Added Deleted Modified Files Submodules; table Path | Extension | Status | Line… | L…: [x] "Sim/config/scenarios/BiteTheCarrot.properties" .properties Modified 1 0; [x] "Sim/config/scenarios/LH_entityTest" Modified 1 0; "2 files selected, 2 files total"; [x] Show Unversioned Files; [ ] Do not autoselect submodules; View Patch>>; [x] Whole Project; [ ] Message only; OK/Cancel/Help. Clue: scenario files live in Sim/config/scenarios/ (BiteTheCarrot.properties, LH_entityTest).

### Tortoise_git_commands.png

`IMG:e/ea/Tortoise_git_commands.png` · 506x902 px · wiki page(s): TortoiseGIT

Windows Explorer context menu: Open; Open in new window; Git Add all files now; Git Commit Tool; Git History; Git Gui; Git Branch ▸; Git Bash; Scan with Sophos Anti-Virus; Share with ▸; Git Sync...; Git Commit -> "master"...; TortoiseGit ▸ (expanded submenu: Pull..., Fetch..., Push..., Diff, Diff with previous version, Show log, Repo-browser, Check for modifications, Rebase..., Stash Save, Bisect start, Resolve..., Revert..., Clean up..., Switch/Checkout..., Merge..., Create Branch..., Create Tag..., Export..., Add..., Submodule Add, Create Patch Serial..., Apply Patch Serial..., Settings, Help, About); Shared Folder Synchronization ▸; Restore previous versions; Combine supported files in Acrobat...; Include in library ▸; Send to ▸; Cut; Copy; Create shortcut; Delete; Rename; Properties.

### Git_rebase.PNG

`IMG:1/13/Git_rebase.PNG` · 464x438 px · wiki page(s): GIT_Branches

Three stacked commit graphs (blue = master commits, red = branch commits; arrows point to parent). (1) V1←V2←V3←V6 (label "master" → V6); branch V4←V5 with V4→V2 ("function xy" → V5). (2) after rebase: V1←V2←V3←V6←V4'←V5'; "function xy"→V5', "master"→V6. (3) fast-forward: same chain; both "function xy" and "master" → V5'.

### Git_merge.PNG

`IMG:a/aa/Git_merge.PNG` · 676x122 px · wiki page(s): GIT_Branches

V1←V2←V3←V6←V7 and V2←V4←V5←V7 (V7 merge commit with two parents V6 and V5). Legend: red box "function xy - brunch" [sic], blue box "master - brunch" [sic].

### Git_version_control.PNG

`IMG:2/2a/Git_version_control.PNG` · 470x234 px · wiki page(s): GIT_Background

Snapshot table: columns Commit 1, Commit2, Commit3; rows File A (A v1, A v2, A v3 — all blue = changed), File B (B v1 blue; B v1 grey; B v1 grey = unchanged link), File C (C v1 blue; C v1 grey; C v2 blue).

### Dvcs.PNG

`IMG:4/4e/Dvcs.PNG` · 788x516 px · wiki page(s): GIT_Background

"Server" box with green "Remote repository"; three "Client 1/2/3" boxes each with "local repository" ↕ "Workspace"; double-headed arrows between each local repository and the remote repository.

### Git_workflow.PNG

`IMG:8/84/Git_workflow.PNG` · 678x380 px · wiki page(s): GIT_Commands

Four vertical lanes: workspace, index, local repository, remote repository. Grey arrows: "add" workspace→index; "commit" index→local repository; "commit -a" workspace→local repository; "push" local→remote; "fetch" remote→local; "pull" remote→workspace.

### Checkstyle_Eclipse page images (7 images)

- 8/80/Eclipse_plugin_step_1.PNG (337x358): Eclipse Help menu open: Welcome; Help Contents; Search; Dynamic Help; Key Assist... Ctrl+Shift+L; Tips and Tricks...; Report Bug or Enhancement...; Cheat Sheets...; Register Obeo; Check for Updates; Install New Software...; Eclipse Marketplace... (highlighted); About Eclipse.
- e/ee/Eclipse_plugin_step_2.PNG (634x820): "Eclipse Marketplace" dialog; tabs Search/Recent/Popular/Installed; Find: "checkstyle" (red underline, red hand-drawn "1" arrow), All Markets, All Categories, Go. Results: "Checkstyle Plug-in" (red "2" arrow; "The eclipse-cs Checkstyle plug-in integrates the well-known source code analyzer Checkstyle into today's leading IDE - Eclipse. Checkstyle is a development tool…", by David Schneider, Lars Koedderitzsch, LGPL; Uninstall, Update(disabled); tags static analysis, Favorite, validator, coding style), JDeodorant (Install), Sonar (Install; tags mylyn java quality findbugs QA), FindBugs Eclipse Plugin. Buttons < Back, Next >, Finish (disabled), Cancel.
- 1/12/Eclipse_plugin_step_3.PNG (381x488): File menu: New Alt+Shift+N ▸; Open File...; Close Ctrl+W; Close All Ctrl+Shift+W; Save Ctrl+S (disabled); Save As...; Save All Ctrl+Shift+S; Revert; Move...; Rename... F2; Refresh F5; Convert Line Delimiters To ▸; Print... Ctrl+P; Switch Workspace ▸; Restart; Import...; Export...; Properties Alt+Enter (highlighted).
- 8/81/Eclipse_plugin_step_4.PNG (906x610): "Properties for DecisionUnits"; left list incl. Checkstyle (red "1"); page "Checkstyle", tabs Main / Local Check Configurations (red "2"); text "Use this page to set up check configurations that are local to this project. The check configurations data will be stored with the .checkstyle file…"; buttons New... (red "3"), Properties..., Configure..., Copy..., Remove, Export...; modal "Check Configuration Properties": Type "Project Relative Configuration" (disabled), Name "cs DecisionUnits", Location "/DecisionUnits/checkstyle.xml" (red "4") [Browse...], Description, Advanced options [ ] Protect Checkstyle configuration file, Additional properties..., OK, Cancel. eclipse-cs logo.
- 8/87/Eclipse_plugin_use_1.PNG (636x146): project context menu Checkstyle ▸ {Configure project(s) from blueprint..., Activate Checkstyle, Deactivate Checkstyle, Check Code with Checkstyle, Clear Checkstyle violations, Create Formatter-Profile}; also Configure ▸, Traceability ▸, Properties Alt+Enter.
- 9/96/Eclipse_plugin_use_2.PNG (308x436): "Show View" dialog; tree General, Acceleo Model to Text, Ant, API Tools, ATL Profiler, Checkstyle {Checkstyle violations (selected), Checkstyle violations chart, Duplicated Code}, CVS, Data Management, Debug, EMF Compare, FindBugs, Git.
- 5/50/Eclipse_plugin_use_3.PNG (1103x241): Package Explorer files: D3_5_receive.java, D3_5_send.java, D3_6_send.java, D3_7_send.java, D4_1_receive.java, D4_1_send.java, DummyInterface.java (error marker), eInterfaces.java, I0_1_receive.java, I0_2_receive.java, I0_3_receive.java, I0_4_receive.java. Editor tabs: checkstyle.xml, checkstyle-supressio[ns…], clsConcept.java, clsDataStructureConv[…], D2_3_receive.java, Du[mmyInterface.java]. Code: " * CHANGELOG"; "package pa._v38.interfaces.modules;"; "/** * DOCUMENT (<author>) - insert description * * @author <author> * 17.02.2013, 15:48:04 * */"; "public interface DummyInterface {" "}". Checkstyle tooltip (German): "'DummyInterface' entspricht nicht dem Muster '(itf[A-Z][a-zA-Z0-9]*$)|(([ID][0-9]_[0-9]*_(receive)|(send))'."
  Clues (explicit): package pa._v38.interfaces.modules; interface naming regex; interface files I<a>_<b>_receive / _send, D<a>_<b>_receive/_send (v38 uses "receive", older UML uses "recv"); enum eInterfaces; classes clsConcept, clsDataStructureConv… (truncated).

### Functional_model.png

`IMG:1/1d/Functional_model.png` · 1669x1039 px · wiki page(s): ARSModell

Byte-identical (cmp) to web/overview/functional_model_110426_V38e_en_files/png_1_Q-Cq.png and ARS png_1.png → functional model v38e; full transcription in [03-overview-graph.md](03-overview-graph.md).
