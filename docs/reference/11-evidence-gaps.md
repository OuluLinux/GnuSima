# 11 Evidence gaps, source failures and contradictions

[← Index](README.md)

This chapter lists what could **not** be established from the archive. Nothing was re-fetched: per the goal, there were no retry storms, and genuine 404s and unarchived items are simply recorded.

## 1. Missing or unarchived sources

| # | Item | Where referenced | Effect |
|---|---|---|---|
| 1 | `png_1.htm`, the interactive Visio figure, and its parent frameset with `arrow.gif` | ARS root page (`http://sima.ict.tuwien.ac.at/new/wp-content/uploads/2012/04/png_1.htm`); overview JS calls `parent.OnShapeClick`, `UpdateTooltip`, `CViewMgr` | The local overview HTML is a frame child. Tool-tips and click navigation do not work. **[I]** The local overview HTML is the same Visio export |
| 2 | Four per-page RSS feed URLs returned **404** during the crawl | `web/SOURCES.txt` | No content loss: the model pages were fetched; all 81 archived feeds have 0 items |
| 3 | `File:Bachelor_AI_V16_120405.pdf` | W:ARS_Ansatz@786 | Not archived |
| 4 | `File:Persönlichkeits-_und_Körperparameter.pdf` | W:Parameter_Concept@535 | Not archived; full parameter semantics unknown |
| 5 | MASON manual (`cs.gmu.edu/~eclab/projects/mason/manual.pdf`) | W:Link_Collection | External; not needed for SiMA specifics |
| 6 | arsini.org: concept downloads `download/49` (data structures) and `download/58` (ARS approach), old DokuWiki pages (`ars:egit`, `ars:svn_subst`, `arsinsim:standardmodul`, `def:stm:toc-definitions`, …), Javadoc site `arsini.org/javadoc/...` | W:Datenstrukturen, W:ARS_Ansatz, W:Welcome, W:Welcome_Students, W:Documentation_guidelines | Not archived (outside scope) |
| 7 | `data_flow_diagram_110412_v30b_en6.png` (arsini.org DokuWiki media) | W:Welcome / W:Welcome_Students | Not archived. Model v30b data-flow diagram unseen |
| 8 | Images of the W:Test page (`:Arsinsim:platform:entity uml.png`, `sim sequence.png`, **`sim uml.png`** (packages figure, *not* in the MediaWiki version), `bodies uml.png`, …) | W:Test@657 | DokuWiki references kept as text only; no files. The "sim uml" packages figure is unseen |
| 9 | Full NPyG glossary (Excel download on the SiMA site) | P:168 | Only the paper's excerpt is available; Table 2 is truncated at "Computer system" |
| 10 | Contents of the ARS memory pages DS08…DS62, DT1–DT3, and DP pages DP1–DP14 | `A:top-down-level-4/memory/*`, `…/personality-parameters/*` | Titles only; database contents unknown |
| 11 | Wiki Forum | W:Forum | Only the `Special:WikiForum` tag; no posts |
| 12 | Old ARS wiki `ars.ict.tuwien.ac.at/wiki/index.php/ARS_Simulator` | W:ARSSimulation@378 | External, not archived |
| 13 | Red links "Java" and "Test_driven_development" | W:ARS_Simulator | Not existing articles (`web/SOURCES.txt`) |
| 14 | Source code of ARSIN/SiMA | — | Not part of the archive; intentionally not used |
| 15 | Paper references [Bru 13], [Sch 13], [Deu 11], [Muc 13], [SEL 13] etc. | Paper | Cited works not archived |

**Retrieval integrity.** The TLS certificate chain could not be verified, so the pages were fetched with `--no-check-certificate` (`web/SOURCES.txt`). Content has not been checked against the live site.

## 2. Unreadable or partially readable content

| Item | Problem |
|---|---|
| `IMG:8/86/Brain_inspector.png` | Crossing edges around F6/F7/F19/F20/F8; several edge directions marked [?] in [09](09-image-transcriptions.md#brain_inspectorpng) |
| `IMG:c/cb/ScenarioSelector.png` | Last list row cut off ("PAUC: Adam, Schnitzel, Bodo 01" [?]) |
| `IMG:7/70/Simulator_windows.PNG` | About text cut off at "…auf die Probe"; small blue dots in the world are unidentified |
| `IMG:2/22/Agent_inspector.png` | Third row of the object list hidden |
| `IMG:a/ab/Sim_homeostasis_symbols.png` | Legend colours render inconsistently at full vs cropped size; the colour→series mapping is uncertain |
| `IMG:0/0c/Sim_internal_systems.png` | Truncated label "Intesti…"; lower-bound values uncertain |
| `IMG:f/f5/Sim_stomach_fill_level.png` | Energy upper bound ≈5 [?] |
| `IMG:e/e9/Body.png` | White rectangles near clsFlesh, possibly erased content [?] |
| `IMG:9/94/Pa_uml.png` | Shared aggregation line ("bus") is ambiguous |
| `IMG:5/5f/Decisionunit_uml.png` | Composition vs aggregation endpoints read from line routing |
| `IMG:f/f8/Eclipse-projects.png` | Dense curves; several dependency edges [?] |
| `IMG:6/62/Drive_satisfaction.jpg` | EAT branch to Stomach System / Visual Information ambiguous |
| `IMG:a/ac/Console_settings.png` | Icon identities inferred (tooltips not visible) |
| `IMG:b/bc/Git_clone_repo.png` | Circled icon identity inferred |
| `IMG:1/15/Tortoise_git_clone.png` | URL truncated ("…/home/pr…") |
| Overview PNG (O) | I5.16/I5.17 labels near F20 partly occluded ("I5 6"); I6.2 line hop near F52; faint background watermark unidentified |
| `IMG:f/f3/Entity_inheritance_hierarchy_.png` | "Wall vert" / "Wall hor": subclasses or variants? |
| Paper PDF | Text extraction is complete. Figures were checked against rendered pages; figure-internal text in low-resolution figures (e.g. Fig 5.13 small labels) was not exhaustively transcribed |

No file in the archive failed to open.

## 3. Contradictions between or within sources

| # | Topic | Statement A | Statement B | Handling |
|---|---|---|---|---|
| 1 | Model version | v38 / v38e (ARS, overview, wiki) | Paper "v38r" adds F63–F71, DT4, DP15/16/20 | Both documented ([04 §3](04-module-catalogue.md#3-model-versions)) |
| 2 | Brain Inspector module set | F3, F4, F41, F43 **and** F63 | v38 has no F63; paper has no F3/F4/F41/F43 | Intermediate implementation version [I] |
| 3 | Parameter keys F63/F64/F65 | Used in W:Personality_Parameters / W:Configure_Drive_Track | Not in the v38 module list | Wiki documents a later code state [I] |
| 4 | F06/F19 → F20 (I5.16/I5.17) | Senders: F06→I5.17, F19→I5.16 | F20 page: I5.16 from F06, I5.17 from F19 | Senders followed |
| 5 | F29 inputs | Senders: F52→I6.9, F53→I6.10 | F29 page: I6.9 from F53, I6.10 from F52 | Senders followed |
| 6 | F01 output | List: I1.2 | "Ausgänge": I1.1 | I1.2 |
| 7 | F21 localization | List: F61 | Text: "(F62)" | F61 |
| 8 | Old numbering remnants | F06 "E20", F39 "E39", F10 "E10" | — | Recorded |
| 9 | Paper F64 | Section F64 | Text "In function F65" | Typo |
| 10 | Paper F6 output | "repressed content DT3", DP9 | v38: DT2, DP12 | Typo/version difference |
| 11 | Paper F51/F26/F52 outputs | All printed "I6.13" | Consumers expect I6.7/I6.8/I6.9 | Inferred ([?] in the .puml) |
| 12 | Paper F12 | Output "I1.3" | F13 input I1.4 | Typo |
| 13 | Paper I5.21 | Output of F63 and of F71 | F55 and F20 inputs | Ambiguous [?] |
| 14 | Paper F21 arithmetic | "(25-1)! = 623 relations" | 24! ≈ 6.2·10²³ | Recorded |
| 15 | Paper Ch. 7 | Title "F1 to F66" | Text: 45 functions; wiki: 44 module classes | Recorded |
| 16 | Paper Fig 6.8 | Figure "partOf" | Text "hasPart" | Recorded |
| 17 | Paper glossary | "SiMA: Abbreviation for Artificial Recognition System" | P:12: SiMA = Simulation of the Mental Apparatus & Applications | Stale entry |
| 18 | F56 method | Text `divideFreePsychicIntensity()` | Image `divideIntensity()` (+ `allocateIntensity()`) | Both listed |
| 19 | F56 rates | Wiki: `mrIntensityReductionRate*` | Parameter file: `ENERGY_REDUCTION_RATE_*` | Both listed |
| 20 | Scheduler last phase | "execute" (Scheduler.png, DU framework) | "act" (Sim_sequence.png) | Both listed |
| 21 | Body_feedback.jpg | Archived revisions: "Stomach System" | Current: "Digestive System" | Current used |
| 22 | InterBodyWorldSystem parts | Text: DamageBite | Image: DamageBump | Both listed |
| 23 | Plant | Thesis text: Plant is Animate | Image: clsPlant under clsInanimate | Both listed |
| 24 | Project names | Diagram: Simulation, Entities, EntityBase-Body-ARSIN, ARSMemory, … | Workspace: Sim, World, Mason, MasonPhysics2D, … | Both listed |
| 25 | Parameter keys | F39 `IMPACT_FACTOR`; F65 `HOMOEOSTASIS_IMPACT_FACTOR_*`; DP7 = F37/F49 (v38) | `LIBIDO_IMPACT_FACTOR`; `IMPACT_FACTOR_*`; F48 "DP7" (Configure_Drive_Track) | Both listed |
| 26 | Parameter folder | `personality_parameters/decision_unit/default.properties` | `personality_parameter/default.properties`, `personality _parameter` (Parameter_Concept) | Both listed |
| 27 | Scenario folder | `Sim/config/scenarios` | Selector lists `S:\ARSIN_V01\Sim\config` | Both listed |
| 28 | Basic-emotion names | P:102: anger, sadness, satiation happiness, elation happiness, anxiety, joy | Ch. 6: anxiety, anger, love-elation, love-saturation, mourning, joy; F63: happiness, fear, sadness, anger, satiation, elation | Synonyms [I] |
| 29 | DM data structure | Datastructures.jpg: four category doubles + pleasure | Paper / Textinspector: component + partial ID + QoA | Different generations [I] |
| 30 | Interface suffix | `recv` (UML) | `receive` (v38 files, Checkstyle) | Version difference |
| 31 | Debug Action | Listed as an inspector command | No such button in Agent_inspector.png | Version difference [I] |
| 32 | Personality-parameter tab | "personality parameter" tab (Parameter_Concept) | Not among the Brain Inspector tabs in the screenshot | Version difference [I] |
| 33 | ARS memory fields | F35/F45/F54 list DT entries under "Personality parameters" | — | Mis-filed [I] |
| 34 | DP8 | Absent everywhere | — | Unknown [U] |

## 4. Unknowns relevant for a re-implementation

See also [10 §8](10-implementation-contract.md#8-unknown-must-be-designed-by-a-re-implementation) and [08 §8](08-gui-reference.md#8-replica-checklist-derived-i).

- Processor call order and "eleven groups" membership (only the "Defense mechanisms" group is named). **[U]**
- Exact algorithms of the defense selection, F63 thresholds, F56 division, F26 and F29 scoring. **[U]**
- Memory/ontology file format (Protégé Frames project?). **[U]**
- GUI windows not shown: Scenario editor, adaptor, Body/Entity detail inspectors, PA-Memory, Data Logger, ARSin Overview, Planning Overview, Debug Action, the "File" menus. **[U]**

## 5. Privacy and handling decisions

- Credentials present on W:Welcome, W:Welcome_Students and W:Documentation_guidelines are **not** reproduced.
- OS user names and personal author tags in screenshots are replaced with `<username>` / `<user>` / `<author>`.
- `web/` was not modified and is not published. These documents quote it briefly, for reference.

## Audit record

Audit run on 2026-12-18 (task `audit-reference-documents`). The checks are scripted (scratch script, not kept in the repo); each result was reproduced at least once.

| Check | Result |
|---|---|
| Output location | All 13 Markdown files and 19 `.puml` files are under `docs/reference/` (and `docs/reference/diagrams/`) |
| PlantUML | 19/19 diagrams render without errors (PlantUML 1.2026.1, `-tsvg -failfast2`, `PLANTUML_LIMIT_SIZE=16384`). Rendered images were inspected visually for the large graphs. Package names with dots required `set separator none` |
| Internal links and anchors | 0 broken relative links, 0 missing anchors (GitHub-style heading slugs) across all Markdown files |
| Wiki citations | 52 distinct `W:Title@oldid` citations; every title exists in `allpages.json` and every oldid matches the archived page revision |
| Image citations | Every `IMG:` / `IMG:archive/` / `AIMG:` key resolves to an archived file (the only hit, `AIMG:name` in the README key table, is a placeholder) |
| ARS citations | Every `A:` path resolves to an archived `index.html` |
| Wiki coverage | 115/115 API-listed titles are present in [13](13-wiki-page-catalogue.md), each with oldid, file and summary |
| Image coverage | 60/60 unique wiki article images are in the inventory ([01 §5](01-sources-and-provenance.md#5-image-inventory-all-60-unique-wiki-article-images)) and transcribed in [09](09-image-transcriptions.md); also the 2 archived revisions, `bubbles.png`, the 5 ARS images and the SiMA logo |
| Paper citations | Page references spot-checked against the page markers in the `.txt` extraction (for example P:82, P:92, P:102, P:124, P:142, P:144, P:150, P:156, P:160, P:161, P:163, P:165, P:168); 3 page references and 1 misquoted phrase were corrected during the audit |
| Evidence labels | Every document uses [E]/[I]/[U]/[?] labels or states the evidence class per table/section; source-copied tables (13, 01) are explicit by construction |
| `web/` untouched | No file under `web/` is newer than `web/SOURCES.txt`; `web/` stays git-ignored (`git status --ignored` → `!! web/`) |
| Privacy | No credentials reproduced; OS user names in screenshots redacted |
