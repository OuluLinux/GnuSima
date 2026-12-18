# 03 Overview graph: functional model v38e

[← Index](README.md) · PlantUML reconstruction: [diagrams/overview-functional-model-v38.puml](diagrams/overview-functional-model-v38.puml) · Later revision: [diagrams/paper-functional-model-2015.puml](diagrams/paper-functional-model-2015.puml)

Sources:
- `O` = `web/overview/functional_model_110426_V38e_en.html` and its raster `png_1_Q-Cq.png` (1669×1039). The raster is byte-identical to `IMG:1/1d/Functional_model.png` and `AIMG:png_1.png`.
- The 42 ARS v38 module pages (`A:top-down-level-4/f*/`).

## 1. The HTML page

- **Type [E].** A Visio "Save as Web Page" child frame. `<title>functional_model_110426_V38e_en</title>`. The image `alt` is "The ARS modell". It uses `usemap="#visImageMap"` with **128 `<area>` polygons**; some are degenerate 2-point areas at connector ends.
- **Script [E].** `png_1_Q-Cq.js` defines `ViewMgrSetRasterLocation(pageID, shapeID, pinX, pinY)`. This scrolls to a shape and flashes `arrow.gif`. It calls frameset functions (`parent.OnShapeClick`, `UpdateTooltip`, `CViewMgr`) that belong to a parent frameset which is **not archived**, and `arrow.gif` is missing too. The interactive features therefore do not work standalone.
- **Drawing extent [E].** `viewMgr.visBBox` = Left 0.051019, Right 17.422926, Bottom 0.196850, Top 11.009082 (Visio inches, about 17.4 × 11 in, landscape).
- **Area links [E]:**
  - F-module areas → `http://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/<slug>/`.
  - DP tabs → `…/personality-parameters/dpN/`.
  - Legend items → `https://sima.ict.tuwien.ac.at/new/wp-content/uploads/2012/v38%5C{Body,Id,Ego,Super-Ego,Personality_Parameter,Memory,Primary_Process,Secondary_Process}`. These use a backslash-encoded path; **[I]** probably broken links.
  - One F62 area (shape 252) links to `…/uploads/2012/f48`; **[I]** wrong target.
- **Visible title in the drawing [E]:** `functional_model_110426_V38e_en.vsd` (top right).

## 2. Layout of the figure (for a faithful redraw)

- **Columns, left to right [E]:**
  - "World/Body/Physics" (vertical label);
  - "Neural Layer";
  - "Neuro-symbolic Layer";
  - "Mental Layer".
  - Dashed vertical separators sit between the columns, and a double-headed arrow line spans the layer headers.
- **Mental layer, two horizontal regions [E]:**
  - upper: "Primary process (thing presentations, unconscious)", labelled above a long-dash line with "Pleasure principle";
  - lower: "Secondary process (thing + word presentations, (pre)conscious)", labelled below the line with "Principle of reality".
- **Background [E/U].** A faint pink/red swirl watermark (logo-like). It could not be identified **[U]**.
- **Bottom-left colour legend [E]:**
  - orange = "Organs for perception & action, neural and neurosymbolic information processing";
  - green = "Id: unconscious: thing presentations and affects";
  - blue = "Ego: partly unconscious, mostly pre- and conscious: thing + word presentations";
  - red = "Super-Ego: unconscious, internalized rules".
- **Right legend [E]:**
  - rounded shape with a black tab = "Access to parameter's data base";
  - rectangle = "Access to static data base";
  - solid arrow = "Interface between functions";
  - dashed arrow = "Interface to temporal data base".
- **Paper legend for the same figure [E]** (P:98–101/80–83):
  - black arrows Ix.y carry current data;
  - dotted coloured arrows carry data that change less often (psychic intensity, repressed content);
  - heavy-bordered DPx squares are personality parameters (constant, no learning);
  - rectangles are memory accesses (constant; learning not modelled).

### 2.1 Node shapes and colours [E]

| Property | Modules |
|---|---|
| Rectangle (static DB access) | F14, F46, F62, F57, F21, F08, F61, F30, F52, F26, F53, F51 |
| Rounded (stadium) | all others |
| Orange | F39, F01, F10, F12, F40, F02, F11, F13, F32, F31 |
| Green (Id) | F41, F43, F03, F04, F48, F62, F57, F49, F54, F37, F35, F45, F18 |
| Blue (Ego) | F14, F46, F56, F06, F19, F47, F21, F20, F08, F30, F29, F52, F26, F61, F53, F51, F23 |
| Red (Super-Ego) | F55, F07 |

The rectangle set matches exactly the modules whose ARS page lists a `DSnn` memory **[E cross-check]**.

### 2.2 Personality-parameter tabs [E]

| Tab | Module(s) |
|---|---|
| DP1 | F39 |
| DP2 | F01 |
| DP3 | F10 |
| DP4 | F12 |
| DP5 | F32 |
| DP6 | F43 |
| DP7 | F37, F49 |
| DP9 | F56 |
| DP10 | F55 (red tab) |
| DP11 | F07 (red tab) |
| DP12 | F06 |
| DP13 | F19 |
| DP14 | F20 |

DP8 does not appear anywhere **[E]**; **[U]** why.

## 3. Reading of the graph (text interpretation)

**Overall flow [E].** Information enters from World/Body/Physics on the left as five inputs:
- I0.1, constant libido source (hollow arrow with a red circular-arrow icon);
- I0.2, erogenous zones;
- I0.3, metabolism;
- I0.4, environment;
- I0.5, body.

These run through four parallel sensor/neurosymbolization chains into the mental layer, down through Id, Super-Ego and defense, then through the secondary process, and back out through I0.6 to the world.

1. **Sexual drive chain [E].** F39 –I1.1→ F40 –I2.1→ F41 Libidostasis –I3.1→ F43 Separation into partial sexual drives –I3.3→ F48.
2. **Self-preservation chain [E].** F01 –I1.2→ F02 –I2.2→ F03 –I3.2→ F04 –I3.4→ F48.
3. **Drive representatives [E].**
   - F48 Accumulation of affects for drives –I4.1→ F62 Drive objects and actions –I5.20→ F57 Memory traces for drives (and F46).
   - F57 –I5.1→ F49 Primal repression for drives –I5.2→ F54 Emersion of blocked drive content –I5.3→ F56 Desexualization/Neutralization –I5.4→ F55 Super-Ego proactive.
4. **Perception chain [E].**
   - F10 –I1.3→ F11 –I2.3→ F14, and F12 –I1.4→ F13 –I2.4→ F14.
   - F14 External perception –I2.6→ F46 Fusion with memory traces –I5.6→ F37 Primal repression for perception (and F57).
   - F37 –I5.7→ F35 Emersion of blocked content –I5.8→ F45 Libido discharge –I5.9→ F18 Composition of affects for perception –I5.10→ F07 Super-Ego reactive.
5. **Super-Ego and defense [E].**
   - F55 sends I5.5 → F06, I5.12 → F07 and I5.14 → F19.
   - F07 sends I5.13 → F06 and I5.11 → F19.
   - F06 Defense mechanisms for drives sends I5.18 → F08 and affects to F20.
   - F19 Defense mechanisms for perception sends I5.15 → F21 and affects to F20.
6. **Secondary process [E].**
   - F21 sends I6.1 → F61 Localization and I6.4 → F20.
   - F08 sends I6.3 → F23 and I6.5 → F20.
   - F61 –I6.12→ F23 External perception (focused) –I6.6→ F51 Reality check wish fulfillment –I6.7→ F26 Decision making –I6.8→ F52 Generation of imaginary actions.
   - F20 Inner perception (affects) –I6.2→ F26 and F29.
7. **Planning loop [E].**
   - F52 sends I6.9 → F29, F53 and F47.
   - F53 –I6.10→ F29.
   - F29 sends I6.11 → F30 and back to F52.
   - F30 Motility control sends I2.5 → F31 and back to F52.
   - F31 –I1.5→ F32 Actuators –I0.6→ World.
8. **Imagination [E].** F47 Conversion to primary process –I5.19→ F46. Plans re-enter perception.
9. **Temporal databases** (dashed lines, colour-coded) **[E lines; colour → DT identity I]:**
   - purple = DT1 Libido buffer: out of F43, into F56 and F45;
   - green = DT2 Repressed content: out of F06 and F19, into F35 and F54;
   - black = DT3 Psychic energy: out of F56, into F55, F07, F21, F20, F08, F26, F52, F29, F30, F61, F23, plus short dashed arrows toward F51 and F53.

   Cross-check: the ARS memory lists give DT3 for F07, F08, F20, F21, F23, F26, F29, F30, F51, F52, F53, F55, F56, F61; this matches **[E cross-check]**. DT1 is listed for F43, F45, F56, and DT2 for F06, F19, F35, F54 **[E]**.

**Interpretation [I].** The figure is one synchronous pipeline with two feedback paths: the planning loop (F29/F30 → F52) and the imagination loop (F52 → F47 → F46). Because every function runs once per cycle (P:92/74), a feedback value reaches its target in the **next** cycle. A re-implementation should therefore buffer inter-module data per cycle, which matches the wiki's "recv stores until process" design (W:Complex@718).

## 4. Interface table (v38, from the ARS pages)

The full table with breakdown, memory and parameters for each module is in [04 §1](04-module-catalogue.md#1-v38-module-table). The PlantUML file encodes every edge of this list.

## 5. Discrepancies between the image and the ARS pages

| # | Item | Image (O) | ARS page | Decision in the .puml |
|---|---|---|---|---|
| 1 | Which of F06/F19 → F20 carries I5.16 or I5.17 | Two lines labelled "I5.17" and "I5 6" (partly hidden by a dashed arrow); the assignment is visually ambiguous [?] | F06 outputs I5.17, F19 outputs I5.16 (module pages); **but** F20's page lists "I5.16 from F06; I5.17 from F19" (swapped) [E] | Follow the senders' Outputs lists |
| 2 | F20 → F26/F29 (I6.2) | The line goes down-left to a junction; it also seems to touch F52 via a line hop [?] | I6.2 to F26 and F29 [E] | F26 and F29 |
| 3 | F61 → F23 and F08 → F23 | Lines are unlabelled [E] | I6.12 and I6.3 [E] | Labels from ARS |
| 4 | F51 → F26 | Solid line up; the "I6.7" label stands next to a dashed F26→F51 arrow [E] | I6.7 [E] | I6.7 |
| 5 | Sources of F29's inputs | F52 –I6.9→ F29, F53 –I6.10→ F29 | F29's page says "I6.9 from F53; I6.10 from F52" (swapped against F52's and F53's outputs) [E] | Follow the senders |
| 6 | F01 output | I1.2 | F01 list says I1.2, its German "Ausgänge" says I1.1 [E] | I1.2 |
| 7 | F21 → localization | I6.1 to F61 | F21 German text says "Lokalisierung (F62)" [E] | F61 |
| 8 | F47 input | I6.9 from F52 | I6.9 from F52 [E] | consistent |
| 9 | F30/F29 back to F52 | Junctions feed the bottom of F52 | F29: I6.11 to F30 and F52; F30: I2.5 to F31 and F52 [E] | consistent |
| 10 | F57 output typo | — | "I5.1to F49" [E] | — |
| 11 | DT3 page title | — | "DT3 – Psychich energy" [sic] [E] | — |

## 6. Comparison with later and earlier versions

- **Paper Fig 5.13 "v38r_eng"** (P:101/83). Differences **[E]**:
  - F41/F43 → F64; F03/F04 → F65;
  - F48 renamed "Generation of Drive Components";
  - F57 renamed "Generation of Drive Representatives";
  - new F63 (emotions), F71 (extended emotion), F69 (extraction of possible goals), F67 (bodily emotion reaction), F68 (glands);
  - F20 renamed "Composition of Feelings";
  - DT4 pleasure; DP15, DP16, DP20.

  See [diagrams/paper-functional-model-2015.puml](diagrams/paper-functional-model-2015.puml).
- **Brain Inspector graph** (`IMG:8/86/Brain_inspector.png`). An intermediate implementation set **[E]**: it contains F3, F4, F41, F43 *and* F63, but not F64/F65/F69/F71. See [09](09-image-transcriptions.md#brain_inspectorpng).
- **Older E-numbering** (E39, E40, E41, E43, E45 …) appears in `Pa_example_uml.png` and in ARS text remnants ("E20", "E39", "E10") **[E]**.
