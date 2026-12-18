# 08 GUI reference (replica guide)

[← Index](README.md) · Navigation diagram: [diagrams/gui-navigation.puml](diagrams/gui-navigation.puml) · Full image transcriptions: [09](09-image-transcriptions.md)

This chapter describes every user-facing window of the ARSIN simulator and its development workflow. The aim is that a re-implementation can match the original **functionally and visually**.

- Pixel sizes are those of the archived screenshots. They are approximate, because window chrome is included.
- All screenshots show Java Swing with the **Windows (7) look-and-feel** **[I]**: Aero frames, a Windows-style tabbed pane, the Tahoma-like default font, and bold group titles with etched borders.
- Simulator windows are built on **MASON** `Console` and `Display2D` (MASON 13) **[E]** (W:Simulator_Structure@725). Their layout follows the MASON defaults **[I]**.

## 1. Application map

| # | Window | Title (exact) | Opened by | Sources |
|---|---|---|---|---|
| 1 | Scenario Selector | `ARS Scenario Selector - user: <username>` | Run `sim.ScenarioSelector` | W:Scenario_Selector_GUI@346, IMG:c/cb/ScenarioSelector.png |
| 2 | Scenario editor | unknown [U] | "Edit" in 1 | W:Scenario_Selector_GUI@346 (text only) |
| 3 | Adaptor window | unknown [U] | "Start Scenario" with "adaptor" checked | W:Scenario_Selector_GUI@346 (text only) |
| 4 | World display (Display2D) | `ARSini V1.3 ARSini World` | Scenario start | IMG:7/70/Simulator_windows.PNG |
| 5 | Simulation console | `ARSini World V1.3` | Scenario start | IMG:7/70/Simulator_windows.PNG, IMG:4/4d/Control_buttons.png, IMG:2/22/Agent_inspector.png |
| 6 | Entity inspector (ARS Entity Inspector tab) | inside 5, tab "Inspectors" | Double-click an agent in 4 | IMG:2/22/Agent_inspector.png |
| 7 | Body inspector(s) | unknown [U] | "Body Details..." | W:Simulator_Structure@725 (charts) |
| 8 | Brain Inspector | `<entity id> - ARSIN - Brain Inspector`, e.g. `ARSIN_PA_0 (#2) - ARSIN - Brain Inspector` | "Brain Details..." | IMG:8/86/Brain_inspector.png |
| 9 | Module inspector | `ModuleF57` (i.e. `Module<Fnn>`) | Double-click a module in 8 | IMG:8/81/Textinspector.png, IMG:e/e8/Chart.png |
| 10 | ARSin Overview | unknown [U] | "ARSin Overview" button or tab | W:Inspektoren@274 |
| 11 | Debug Action | unknown [U] | "Debug Action" (listed in text; **no button with this label in the screenshot**) | W:Inspektoren@274, W:Simulator_GUI@521 |

## 2. ARS Scenario Selector

Screenshot: 687×666 px. Class `sim.ScenarioSelector` **[E]**.

**Layout, top to bottom [E]:**

1. **Title bar.** Java icon, then `ARS Scenario Selector - user: <username>`. The OS login name is appended **[E]**; redacted here.
2. **Group "Scenario"** (titled etched border, full width, about 200 px high).
   - A single-selection list with a vertical scrollbar. Items are in **bold**.
   - Items visible in the screenshot, in order:
     - "Arscraft vs. Starcraft, ARS Craft: Bubble wars"
     - "Alexander Wendt´s test environment"
     - "PA Usecase: Anouk and Bodo, Alexanders Version"
     - "Alexander Wendts Survival world"
     - "Bite the Carrot UC1"
     - "Clemens' testscenario"
     - "Default Test Scenario for V38"
     - "Isabella's test scenario for UC1"
     - "Isabella's test scenario UC2"
     - "PAUC: Adam, Schnitzel, Bodo 01" (last row partly cut off [?])
   - Each item is a scenario file's `title`. The list holds every `*.properties` file in `S:\ARSIN_V01\Sim\config` **[E]**.
   - The order is not alphabetical. **[I]** Probably directory order.
3. **Group "Description"** (about 330 px high).
   - Label **"Scenario Title:"** (bold), followed by the value.
   - Left: a grey image box of about 123×123 px (the scenario `image`, i.e. the "Icon").
   - Right: a read-only, wrapped text area with a vertical scrollbar for the **short description** (about 400×60 px).
   - Bold labels **"Field Size:"** and **"Filename:"** with values on the same line.
   - Below: a large text area for the **long description** (full width, about 145 px).
   - In the screenshot the title, field size and filename values are empty while the description areas hold placeholder text. **[I]** The screenshot was taken before any item was selected, or with a placeholder entry.
4. **Bottom row, right-aligned:**
   - check boxes **"impstage"** (unchecked), **"autostart"** (checked), **"adaptor"** (unchecked);
   - buttons **"Start Scenario"**, **"Exit"**, **"Edit"**.

**Behaviour [E]:**
- Selecting a list item fills in the Description group.
- **autostart**: load all entities and pause at step 0. Otherwise the loading must be started explicitly in the next window. Needed only for debugging the loading process.
- **adaptor**: after "Start Scenario", show an extra window in which the number of entities can be changed, only for entity types that already exist in the scenario.
- **impstage**: not explained in the text **[U]**. **[I]** It corresponds to the `-impstages` argument of SimulatorMain.
- **Start Scenario**: pass the selection to `SimulatorMain` and close the selector. Two simulator windows then appear (W:First_steps_in_the_simulator@403).
- **Exit**: close. **Edit**: open the scenario editor.

**Console messages while scanning scenarios [E]** (IMG:d/d4/Start_simulation_v1.png):
- `reading property file '<path>'`
- `Image for scenario not found. Path: <config>\images\<image>`

## 3. Scenario editor

From the text only; there is no screenshot **[E text; layout U]**.

- **Content.** A `JTree` of the property keys, split at "." **[I]**. Leaves carry values.
- **Menu "File":**
  - "Open …": `JFileChooser.showOpenDialog`, then display the file.
  - "Save": confirm overwrite, then `clsProperties.writeProperties`. If the file name is unknown, fall back to Save as.
  - "Save as …": `showSaveDialog`. Stores the name in `clsPropertiesInspector.propertyFilename` and as the tree's root node.
- **Menu "View":**
  - "Expand subtree": recursive expansion of the selected node, or of the whole tree if nothing is selected.
  - Double-clicking an expanded node collapses it (standard JTree).
- **Menu "Edit":**
  - "Copy subtree": into the buffers `bufferPropertylabels[]` / `bufferPropertyvalues[]`.
  - "Cut subtree"; "Delete subtree".
  - "New node …": the editing area changes to two fields, name and value, with buttons **Add** / **Cancel**. If the target leaf has a value, the user is asked to confirm.
  - "Paste": insert the buffer below the selected node, with the same confirmation rule.
  - "Paste renamed": one field for the new root label, with buttons **Proceed** / **Cancel**.
- **Popup.** Edit and View are also available as a right-click popup menu.
- **Package.** The Sim project has a package `PropertiesInspector` **[E]** (Start_simulation_v1.png).

## 4. Simulator windows

After "Start Scenario" **two windows** open side by side: the world on the left and the control window on the right **[E]** (W:Simulator_GUI@521).

### 4.1 World display: `ARSini V1.3 ARSini World`

About 500×700 px in the screenshot. A MASON Display2D **[E]**.

- **Header.** An empty status strip, then a toolbar:
  - icon buttons: **layers** (stacked lines), **movie camera** (record), **photo camera** (snapshot), **wrench** (options);
  - **"Scale:"** text field `1` with a ◄•► spinner;
  - **"Skip:"** text field `1` with a ◄•► spinner.
- **Canvas.** The world square has a **brick-textured border wall** on all four sides (brown/red bricks) and a white floor. Scrollbars appear on both axes.
- **Objects visible [E]:**
  - a thick red "Π"-shaped wall structure;
  - the **ARSIN agent**: a green round blob with eyes and a black centre dot;
  - the agent's **vision sensor**: blue concentric semicircular arcs (several radii) split into sectors by radial lines, spanning about 180° in the facing direction;
  - a **Schnitzel plate** (round plate with fries and lemon) inside the vision area;
  - small blue dots [?: other entities].
- **Orientation convention** (Position_and_orientation.jpg): agent angle 0 faces right; the vision arcs open toward the facing direction.
- **Interaction [E].** Double-clicking an agent opens its inspector in the console's **Inspectors** tab. The Welcome page's workflow is: pause first, then click.

### 4.2 Control window: `ARSini World V1.3`

About 380×780 px. A customised MASON Console **[E]**.

- **Menu bar:** "File" (items unknown [U]).
- **Tabbed pane with two rows [E]:**
  - row 1: **Displays**, **Inspectors**, **Model**, **Eventlog**;
  - row 2: **About**, **Console**.
  - The two-row wrapping is the standard Swing look for six tabs in a narrow window **[I]**.
- **About tab [E].**
  - A centred picture of the red one-eyed, tentacled alien mascot.
  - Heading **"ARSin World V 1.0"**, then "By the ARS-Team...", then the hyperlink **ars.ict.tuwien.ac.at**.
  - A scrollable German paragraph that begins "Eine der groeßten Herausforderungen fuer moderne Computersysteme stellen Anwendungen dar, die in der realen Welt stattfinden. …" and describes ARS, the ARSi09 framework and psychoanalytic metapsychology. Full text: [09](09-image-transcriptions.md#simulator_windowspng).
- **Displays, Model, Eventlog, Console tabs.** Not shown. **[I]** These are the MASON defaults: list of displays, model properties inspector, event log, console output.
- **Bottom control bar [E]**, left to right:

  | Control | Look | Function (wiki labels) |
  |---|---|---|
  | ▶\| | play/step icon | "next step" (Control_buttons.png), also play |
  | ❚❚ | green pause icon, shown highlighted when paused | "pause" |
  | ■ | dark stop square | "restart simulation" |
  | status label | `At Start`, or the step number (`0`, `3`) | current step |
  | `Time` | combo box (drop-down), right-aligned | selects what the label shows [I: MASON "Time/Steps/Rate"] |

- **First-steps workflow [E].** Press "Pause/Play" once and the agent starts roaming (W:First_steps_in_the_simulator@403). With `-autostart true` the simulation is loaded and paused at step 0.

### 4.3 Inspectors tab: ARS Entity Inspector

Screenshot: 381×699 px.

**Layout, top to bottom [E]:**

1. **Inspected objects list** (with scrollbars). Example rows:
   - `ARSsim.physics2D.physicalObject.clsMobileObject2D@6e9c…` (selected)
   - `bw.physicalObjects.sensors.clsEntitySensorEngine@465bc…`
   - a third row, partly hidden [?].
2. A **split-pane divider** with a dotted grip.
3. Group **"Location"** showing `(100.0, 100.0)`.
4. A tab with a single page: **"ARS Entity Inspector"**.
5. **Property rows**, bold label + plain value:

   | Label | Example value |
   |---|---|
   | ID | `ARSIN_PA_0 (#2)` |
   | UID | `2` |
   | Type | `ARSIN` |
   | Body | `COMPLEX` |
   | Mind | `PA` |
   | Position X | `96.00` |
   | Position Y | `101.00` |

6. **Vertically stacked buttons:** **"Entity Details..."**, **"Body Details..."**, **"Brain Details..."**, **"ARSin Overview"**.
7. **Bottom buttons:** **"Empty List"**, **"Detatch"** [sic], then the control bar.

**Notes:**
- **ID format [I].** `<TYPE>_<DUType>_<index> (#<uid>)`.
- **Commands listed in the wiki text [E]** (W:Inspektoren@274, W:Simulator_GUI@521):
  1. Entity Details → Entity Inspector;
  2. Body Details → Body Inspector;
  3. Brain Details → Brain Inspector;
  4. ARSin Overview;
  5. Debug Action.
- "Debug Action" is not visible in the screenshot **[E]**. **[I]** It belongs to a newer version.

### 4.4 Body inspectors (charts)

Sources: W:Simulator_Structure@725 (figures 6–9). Built with MASON and **JGraphx** [JGRAPHX2011] **[E]**. The bar charts look like **JFreeChart** **[I]**.

**Probes [E]:**
- **Attributes.**
- **Fast Messengers**: source, destination, intensity.
- **Flesh.**
- **Internal Energy Consumption**: the last ten steps in full detail, older values as grouped averages.
- **Slow Messengers**: time-line graph.
- **Stomach**: nutrition types. Other types are grouped into an "undigestible" column; the left column shows potential energy.
- **Internal Systems**: single values.

**Visual specs [E]:**

| Figure | Chart type | Axes | Series / categories | Legend |
|---|---|---|---|---|
| Sim_internal_systems.png "Internal Systems" | Bar chart, grey plot background | y 0–10 | Energy, Stomach Tension, Intestine Pressure (label truncated "Intesti…"), Health, Stamina, Temperature, Int.Eng.Cons | ■ per series, ■ Lower Bound, ● Upper Bound |
| Sim_stomach_fill_level.png | Bar chart | y 0–5; title/x "Nutritions" | Energy, CARBOHYDRATE, FAT, VITAMIN, MINERAL, PROTEIN, TRACEELEMENT, UNDIGESTABLE, WATER | ■ Energy, ■ Nutrition, ■ Lower Bound, ● Upper Bound, △ Max Value |
| Sim_homeostasis_symbols.png "homeostatic symbols" | Line chart (gnuplot-like) | y "0 to 1" (0..1, step 0.2), x "Steps" 0..500 (step 25) | Adrenalin, Blood sugar, Health, Intestine pressure, Stamina, Stomach tension, Stomach pain | coloured lines; colour mapping uncertain [?] |
| Sim_drive-quota_of_affect_chart.png "drives" | Line chart | y "Quota of Affects" 0..1, x "Steps" 0..500 | Nourish (red), Bite (green), Relax (blue), Sleep (purple), Repress (cyan), Deposit (orange-red) | coloured lines |

The legend names in the drive chart (Nourish, Bite, Relax, Sleep, Repress, Deposit) come from an older drive model, from before v38 **[I]**.

## 5. Brain Inspector

Screenshot: 1024×768 px (the window fills the screen).

**Window [E].** Title `ARSIN_PA_0 (#2) - ARSIN - Brain Inspector`. The console window "ARSini World V1.3" is partly visible behind it.

**Top tab row [E]**, five tabs:
1. **PA-Modules** (selected);
2. **PA-Memory**;
3. **Data Logger**;
4. **ARSin Overview**;
5. **Planning Overview**.

W:Parameter_Concept@535 mentions a further tab **"personality parameter"** that lists all parameters grouped by module **[E]**. It is not in this screenshot **[I: a newer version]**.

**PA-Modules tab [E].**
- **Left pane** (about 160 px wide, resizable split with a grip):
  - a JTree with root **"Psychic Apparatus"** (folder icon);
  - children **"Modules"** and **"Interfaces"** (collapsed; key-style expand handles).
  - **[I]** Expanding them lists every module and every interface, and selecting one opens its inspector.
- **Right pane:**
  - sub-tabs **"FM Compact"** (selected), **"Functional Model"**, **"Interface Data"**;
  - a full-width button **"Update graph..."**;
  - below it, a white graph canvas.
- **FM Compact graph [E].**
  - Square nodes of about 30×30 px with a vertical gradient fill. Labels are F-numbers in a monospace font (`F39`, `F1`, …).
  - Arrows are straight lines with filled arrowheads.
  - Node colours:
    - yellow/orange: F39, F40, F1, F2, F10, F11, F12, F13, F31, F32;
    - green: F41, F43, F3, F4, F48, F57, F49, F54, F37, F45, F18;
    - blue: F56, F63, F6, F19, F14, F46, F35, F21, F20, F8, F61, F23, F51, F26, F52, F29, F30, F47, F53;
    - red: F55, F7.
  - Grid of about 45 px; node centres in rows (left → right, gaps marked …):

    | Row | Nodes |
    |---|---|
    | 1 | F39 F40 F41 F43 |
    | 2 | … F48 F57 F49 F54 F56 … F6 |
    | 3 | F1 F2 F3 F4 … F63 F55 |
    | 4 | F10 F11 … F7 |
    | 5 | … F14 F46 F37 F35 F45 F18 … F19 |
    | 6 | F12 F13 |
    | 7 | … F47 … F21 F20 F8 |
    | 8 | F32 F31 … F30 F29 F52 F26 F61 |
    | 9 | … F53 … F51 F23 |

  - The edge list is in [09](09-image-transcriptions.md#brain_inspectorpng).
- **"Functional Model" sub-tab [U].** Contents unknown. **[I]** Probably a layout like the full v38 figure.
- **"Interface Data" sub-tab [U].** Contents unknown.

**Interaction [E]** (W:Brain_Inspector@268):
- **Double-click** a module node → module inspector window, in text, chart or graph form.
- **ALT + double-click** → each inspector opens in a new window.
- **Workflow** (W:Welcome@12): start the simulation → Pause → click an ARSin → tab "Inspectors" → "Brain Details …" → double-click a module → resume the simulation.

**Other tabs [U].** The contents of PA-Memory, Data Logger, ARSin Overview and Planning Overview are not documented. W:AufgabenVSVTWS2012 asks for a "Data logger for statistics" **[E]**.

## 6. Module inspector (`Module<Fnn>`)

Screenshot: 750×550 px.

- **Title [E].** `ModuleF57`.
- **Tabs [E]**, in order:
  1. **State** (selected in Textinspector.png);
  2. **Desc**;
  3. **Time Chart** (selected in Chart.png);
  4. **Interface Data**;
  5. **rcv I4_1**;
  6. **snd I5_1**;
  7. **Input vs. Output**.

  **[I]** One `rcv`/`snd` tab is generated for each interface the module implements.
- **State tab [E].** A monospaced text area with both scrollbars:

  ```text
  *** F57_MemoryTracesForDrives - Internal State of Module ***
  ** moDrivesAndTraces_OUT **
   - |DM::QoA=0.32772:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=STOMACH:Orifice=ORAL_MUCOSA: :Internal=[::AS…
   - |DM::QoA=0.10740:DComponent=LIBIDINOUS:PartialID=UNDEFINED:Organ=STOMACH:Orifice=ORAL_MUCOSA: :Internal=[::AS…
   - |DM::QoA=0.00000:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=STAMINA:Orifice=TRACHEA: :Internal=[::ASSOCIATI…
   - |DM::QoA=0.00000:DComponent=LIBIDINOUS:PartialID=UNDEFINED:Organ=STAMINA:Orifice=TRACHEA: :Internal=[::ASSOCIATI…
   - |DM::QoA=0.38268:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=RECTUM:Orifice=RECTAL_MUCOSA: :Internal=[::A…
   - |DM::QoA=0.14645:DComponent=LIBIDINOUS:PartialID=UNDEFINED:Organ=RECTUM:Orifice=RECTAL_MUCOSA: :Internal=[::AS…
   - |DM::QoA=0.00125:DComponent=LIBIDINOUS:PartialID=ORAL:Organ=LIBIDO:Orifice=ORAL_MUCOSA: :Internal=[::ASSOCIATION…
  ** moDriveCandidates **
   (the first six DM lines again)
  ```

  **[I]** The format is `*** <class name> - Internal State of Module ***`, then one `** <member name> **` heading per member, with one ` - <toString>` line per list element.
- **Time Chart tab [E].**
  - A line chart with y-axis label "0 to 1" (ticks 0, 1), x-axis "Steps" (1..12) and dashed vertical grid lines.
  - About 7 series, with legend `A.-.STAMINA`, `A.-.STOMACH`, `A.-.RECTUM`, `L.-.STAMINA`, `L.-.RECTUM`, `L.O.LIBIDO`, `L.-.STOMACH`.
  - Small dashed boxes in the top corners (plot artefacts).
- **Desc, Interface Data, rcv/snd, Input vs. Output tabs [U].** Not shown. **[I]** Desc shows the module description, as on the ARS pages; rcv/snd show the data last received or sent on that interface.

## 7. Development-tool GUIs used in the workflows

These are third-party GUIs (Eclipse, EGit, TortoiseGit, eclipse-cs). They need no replicating, but the workflows depend on them. Full transcriptions are in [09](09-image-transcriptions.md).

### 7.1 Start the simulator from Eclipse [E]

Source: W:Simulator_GUI@521, W:First_steps_in_the_simulator@403, IMG:d/d4/Start_simulation_v1.png.

1. Java perspective → Project Explorer → `Sim/src/sim/ScenarioSelector.java` → right-click → **Run As → Java Application**.
2. The Scenario Selector opens. Choose a scenario → **Start Scenario**.
3. Two windows open. Press **Pause/Play** once and the ARSIN agent roams its world.
4. Alternative: the run configuration "Run Default" (project `Sim`, main class `sim.SimulatorMain`, arguments `-config default_V38_test.properties -autostart true`, working directory `${workspace_loc:Sim}`). Other configurations: `GetDefaultConfig`, `ScenarioSelector`.

### 7.2 Get the code [E]

Sources: W:EGIT@396, W:TortoiseGIT@430, W:Clone_the_ARSIN_V01_Repository@570.

**With EGit:**
1. Git Repository Exploring perspective → "Clone a Git Repository" (toolbar icon).
2. URL `ssh://USERNAME@vesta.ict.tuwien.ac.at/home/prj/ARS/GITRoot/ARSIN_V01`; branches CB, master; destination `S:\ARSIN_V01`.
3. In the Git Repositories view, right-click "Working Directory" → **Import Projects...** → Import Existing Projects → Next.
4. Select all projects → Finish.

**With TortoiseGit:** Explorer context menu → Git Clone… (dialog in Tortoise_git_clone.png); commit via "Git Commit -> "master"..." (Git_commit.png).

**Alternative:** copy the workspace from a medium, then File → Import → General → Existing Projects into Workspace (W:Kopieren_der_Files_von_Datenträger@568).

### 7.3 Checkstyle [E]

Source: W:Checkstyle_Eclipse@470.

1. Help → Eclipse Marketplace… → search "checkstyle" → install "Checkstyle Plug-in" (eclipse-cs).
2. File → Properties (project, e.g. DecisionUnits) → Checkstyle → tab **Local Check Configurations** → **New...**.
3. In the new configuration, set Type "Project Relative Configuration", Name `cs DecisionUnits`, Location `/DecisionUnits/checkstyle.xml`.
4. Project context menu Checkstyle ▸ Activate Checkstyle / Check Code with Checkstyle.
5. Window → Show View → Checkstyle → **Checkstyle violations**.
6. Violations appear as editor markers. Example tooltip (German): `'DummyInterface' entspricht nicht dem Muster '(itf[A-Z][a-zA-Z0-9]*$)|(([ID][0-9]_[0-9]*_(receive)|(send))'.`

### 7.4 Logging set-up [E]

Source: W:Selective_Logging@768. In the Eclipse Console view, switch off "Show Console When Standard Out Changes" and "…Standard Error Changes" (the two highlighted icons in Console_settings.png). Read the logs with the "Log Viewer" plug-in.

## 8. Replica checklist (derived) [I]

1. **Scenario Selector.** Same three-region layout, bold list items, image box, the three check boxes and three buttons; the title bar shows the user name.
2. **Two-window simulator.**
   - A world view with Scale/Skip spinners, layers/movie/snapshot/options buttons, a brick border, the torus world, the agent sprite and vision arcs.
   - A control window with six tabs in two rows, the About page (mascot, "ARSin World V 1.0", link, German text) and the play/pause/stop bar with step label and Time combo.
3. **Inspectors tab.** Object list, Location, the "ARS Entity Inspector" property sheet (ID, UID, Type, Body, Mind, Position X/Y), four detail buttons, and "Empty List" / "Detatch".
4. **Brain Inspector.**
   - Five tabs plus the newer "personality parameter" tab.
   - A tree (Psychic Apparatus → Modules / Interfaces).
   - Sub-tabs FM Compact / Functional Model / Interface Data with an "Update graph..." button.
   - A colour-coded module graph using the layout grid of §5.
   - Double-click opens a module inspector; ALT + double-click opens it in a new window.
5. **Module inspector.** Tabs State / Desc / Time Chart / Interface Data / rcv… / snd… / Input vs. Output; a state dump in the documented text format; a time chart with "0 to 1" and "Steps" axes and legend codes `A.-.STOMACH` etc.
6. **Body inspector charts** as in §4.4.
7. **Unknown and still to be designed:** Scenario editor layout, adaptor window, Display2D options dialog, menus, the PA-Memory / Data Logger / ARSin Overview / Planning Overview tabs, and Debug Action. See [11](11-evidence-gaps.md).
