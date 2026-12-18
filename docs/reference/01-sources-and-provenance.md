# 01 Sources and provenance

[← Index](README.md)

## 1. What the archive contains

The source material is `web/SOURCES.txt` **[E]**. It is local-only, excluded from git by `/web/`, and not relicensed.

| Part | Local path | Contents | Read status |
|---|---|---|---|
| Wiki | `web/wiki/sima.ict.tuwien.ac.at/wiki/` | All 115 main-namespace article titles listed by the MediaWiki API (`web/wiki/allpages.json`), each saved once as `index.php?title=<Title>.html`, plus page-requisite images | All 115 pages read; see [13](13-wiki-page-catalogue.md) |
| Wiki images | `…/wiki/images/` | 60 unique article images, 2 archived revisions of `Body_feedback.jpg`, the skin logo `bubbles.png`, MediaWiki skin icons | All article images analysed; see [09](09-image-transcriptions.md) |
| ARS v38 model site | `web/ars-model/sima.ict.tuwien.ac.at/ars-model/v38/` | WordPress site "SiMA – Simulation of Mental Apparatus & Applications": 163 HTML-named files, of which 81 are `feed/index.html` RSS endpoints (all with 0 items). Pages: The Model (root), top-down levels 1–4, 42 F-module pages, Memory (DS08…DS62, DT1–DT3), Personality parameters (DP1–DP14 without DP8) | All read |
| ARS images | `web/ars-model/sima.ict.tuwien.ac.at/new/wp-content/uploads/2012/04/` | `ars_level_1.png`, `ars_level_2.png`, `ars_level_2_loop.png`, `ars_level_3_loop.png`, `png_1.png` and resized variants; theme images incl. `sima_logo_transparent_for_web.png` | All analysed |
| Overview | `web/overview/functional_model_110426_V38e_en.html` + `functional_model_110426_V38e_en_files/{png_1_Q-Cq.png, png_1_Q-Cq.js, visio_Q-Cq.css}` | Visio "Save as Web Page" export of the v38e functional model (one raster image + image map with 128 areas) | Read and analysed; see [03](03-overview-graph.md) |
| Scientific report | `web/SiMA - SciRe III_eV005.0_151029.pdf` (182 pages) and `.txt` (pypdf extraction with page markers) | "Natural Scientific, Psychoanalytical Model of the Psyche for Simulation and Emulation – Scientific Report III", SiMA Team, ICT TU Wien, version eV005, 1 October 2015 | Read in full; figures checked against the rendered PDF pages; see [06](06-paper-theory.md) |

Retrieval caveat **[E]** (`web/SOURCES.txt`): the site certificate could not be verified, so the pages were fetched with `--no-check-certificate`. The archive should therefore be treated as unverified until it is compared with the live site.

## 2. How the sources relate

- The wiki image `IMG:1/1d/Functional_model.png`, the ARS image `AIMG:png_1.png` and the overview raster `png_1_Q-Cq.png` are **byte-identical** (same md5) **[E]**. The model figure is therefore the same v38e drawing in all three places.
- The resized ARS variants (`-300x287`, `-300x100`, `-300x142`, `-300x186`, `-1024x637`) are down-scales of the originals. ImageMagick comparison gives 1.4–1.9 % RMSE, i.e. the same content **[E]**.
- The wiki F-module pages mirror the German ARS v38 module texts **[E]**. Small differences: older pages (F41, F43, F48, F49, F54, F57, F62) use "von"/"zu" in their input lists, and the wiki F56 page adds an English implementation section **[E]**.
- The 2015 paper describes a **later model revision** ("v38r", Fig 5.12/5.13, P:100–101/82–83). It adds F63, F64, F65, F67, F68, F69, F71 and DT4, and renames several functions **[E]**. See [04](04-module-catalogue.md#3-model-versions).
- The ARS root page itself says that the interactive figure "does not represent the latest version of the model" **[E]** (`A:` root page).

## 3. ARS v38 page inventory

| Group | Pages (`A:` path) | Content |
|---|---|---|
| Root | `ars-model/v38/` | Model intro; link to interactive figure `png_1.htm` (not archived) |
| Level 1 | `top-down-level-1/` | Id/Ego/Super-Ego text + `ars_level_1.png` |
| Level 2 | `top-down-level-2/` + `/body`, `/ego`, `/id`, `/super-ego` | `ars_level_2.png`, `ars_level_2_loop.png`; the sub-pages contain only a title (empty) |
| Level 3 | `top-down-level-3/` | `ars_level_3_loop.png` |
| Level 4 | `top-down-level-4/` + 42 module pages `f01…f62` | `png_1-1024x637.png`; each module has Inputs, Outputs, Top-down breakdown, Memory, Personality parameters, and German "Technische Beschreibung", "Inhaltliche Beschreibung", "Eingänge", "Ausgänge" |
| Memory | `top-down-level-4/memory/` + `ds08 ds14 ds21 ds26 ds30 ds46 ds51 ds52 ds53 ds57 ds61 ds62`, `dt1-libido-buffer`, `dt2-repressed-content`, `dt3-psychich-energy` | Title only (empty bodies). A duplicate file `dt1-libido-buffer/".html` is identical to its `index.html` |
| Personality parameters | `top-down-level-4/personality-parameters/` + `dp1 … dp7, dp9 … dp14` | Title only (empty) |

## 4. Wiki pages

All 115 titles, with their revision ids, are listed in [13-wiki-page-catalogue.md](13-wiki-page-catalogue.md).

## 5. Image inventory (all 60 unique wiki article images)

Each image is transcribed in [09-image-transcriptions.md](09-image-transcriptions.md).

| # | Image (`IMG:` key) | Size (px) | Used on wiki page(s) | Kind |
|---|---|---|---|---|
| 1 | `2/29/After_import.png` | 1233x768 | Clone_the_ARSIN_V01_Repository | screenshot |
| 2 | `2/22/Agent_inspector.png` | 381x699 | Inspektoren Simulator_GUI | screenshot |
| 3 | `e/ec/Arsin_schema.png` | 985x524 | Simulator_Structure | diagram/drawing |
| 4 | `e/e9/Body.png` | 940x410 | Simulator_Composition | diagram/drawing |
| 5 | `9/9e/Body_diagram.png` | 378x174 | Simulator_Structure | diagram/drawing |
| 6 | `6/66/Body_feedback.jpg` | 1374x493 | Drives | diagram/drawing |
| 7 | `8/86/Brain_inspector.png` | 1024x768 | Brain_Inspector | screenshot |
| 8 | `e/e8/Chart.png` | 750x550 | Brain_Inspector | chart (simulator inspector) |
| 9 | `6/67/Clssimplepropertyloader.png` | 872x509 | Simulator_Composition | diagram/drawing |
| 10 | `a/ac/Console_settings.png` | 1299x56 | Selective_Logging | screenshot |
| 11 | `4/4d/Control_buttons.png` | 380x783 | Simulator_GUI | screenshot |
| 12 | `7/7b/Datastructures.jpg` | 619x691 | Datenstrukturen | diagram/drawing |
| 13 | `5/5f/Decisionunit_uml.png` | 3609x1733 | Decision_Unit_Framework Mind | diagram/drawing |
| 14 | `d/d5/DecisonMaking.png` | 577x459 | Selection_track | diagram/drawing |
| 15 | `b/b5/DecisonMaking2.png` | 537x851 | Selection_track | diagram/drawing |
| 16 | `e/e6/Desexualization.jpeg` | 1036x817 | F56_–_Desexualization%2FNeutralization | diagram/drawing |
| 17 | `6/62/Drive_satisfaction.jpg` | 1190x652 | Drives | diagram/drawing |
| 18 | `4/4e/Dvcs.PNG` | 788x516 | GIT_Background | diagram/drawing |
| 19 | `f/f8/Eclipse-projects.png` | 945x709 | Eclipse_projects | diagram/drawing |
| 20 | `8/80/Eclipse_plugin_step_1.PNG` | 337x358 | Checkstyle_Eclipse | screenshot |
| 21 | `e/ee/Eclipse_plugin_step_2.PNG` | 634x820 | Checkstyle_Eclipse | screenshot |
| 22 | `1/12/Eclipse_plugin_step_3.PNG` | 381x488 | Checkstyle_Eclipse | screenshot |
| 23 | `8/81/Eclipse_plugin_step_4.PNG` | 906x610 | Checkstyle_Eclipse | screenshot |
| 24 | `8/87/Eclipse_plugin_use_1.PNG` | 636x146 | Checkstyle_Eclipse | screenshot |
| 25 | `9/96/Eclipse_plugin_use_2.PNG` | 308x436 | Checkstyle_Eclipse | screenshot |
| 26 | `5/50/Eclipse_plugin_use_3.PNG` | 1103x241 | Checkstyle_Eclipse | screenshot |
| 27 | `f/f3/Entity_inheritance_hierarchy_.png` | 1040x474 | Entity_Hierarchy Simulator_Structure | diagram/drawing |
| 28 | `1/1d/Functional_model.png` | 1669x1039 | ARSModell | diagram/drawing |
| 29 | `b/bc/Git_clone_repo.png` | 821x436 | EGIT | screenshot |
| 30 | `d/d9/Git_commit.png` | 779x626 | TortoiseGIT | screenshot |
| 31 | `a/aa/Git_merge.PNG` | 676x122 | GIT_Branches | diagram/drawing |
| 32 | `1/13/Git_rebase.PNG` | 464x438 | GIT_Branches | diagram/drawing |
| 33 | `f/f2/Git_repo_expl_view.png` | 821x436 | EGIT | screenshot |
| 34 | `6/61/Git_repo_view.png` | 1684x1008 | Clone_the_ARSIN_V01_Repository | screenshot |
| 35 | `2/2a/Git_version_control.PNG` | 470x234 | GIT_Background | diagram/drawing |
| 36 | `b/b6/Git_view_working.png` | 816x436 | EGIT | screenshot |
| 37 | `8/84/Git_workflow.PNG` | 678x380 | GIT_Commands | diagram/drawing |
| 38 | `1/1e/ImportSelect.png` | 525x552 | Clone_the_ARSIN_V01_Repository | screenshot |
| 39 | `a/a6/Pa_example_uml.png` | 3553x1173 | Complex Psychoanalytically_Inspired_Decision_Unit | diagram/drawing |
| 40 | `9/94/Pa_uml.png` | 807x316 | Complex Psychoanalytically_Inspired_Decision_Unit | diagram/drawing |
| 41 | `8/8e/Position_and_orientation.jpg` | 990x782 | Position_and_Orientation | diagram/drawing |
| 42 | `1/1e/Richbody_uml.png` | 3614x1354 | Simulator_Structure | diagram/drawing |
| 43 | `2/2e/RunConfigurationSimulatorMain1.png` | 795x682 | SimulatorMain | screenshot |
| 44 | `e/ec/RunConfigurationSimulatorMain2.png` | 795x682 | SimulatorMain | screenshot |
| 45 | `c/cb/ScenarioSelector.png` | 687x666 | Scenario_Selector_GUI | screenshot |
| 46 | `d/d3/Scheduler.png` | 441x515 | Simulator_Composition | diagram/drawing |
| 47 | `f/f1/SelectiveAppender_config.png` | 332x89 | Selective_Logging | screenshot |
| 48 | `c/cd/SelectProjects.png` | 650x731 | Clone_the_ARSIN_V01_Repository | screenshot |
| 49 | `7/76/Self_preservation_drives.jpg` | 836x521 | Drives | diagram/drawing |
| 50 | `e/ef/Sexual_Drives.png` | 743x592 | Drives | diagram/drawing |
| 51 | `d/d4/Sim_drive-quota_of_affect_chart.png` | 1650x800 | Simulator_Structure | chart (simulator inspector) |
| 52 | `a/ab/Sim_homeostasis_symbols.png` | 1650x800 | Simulator_Structure | chart (simulator inspector) |
| 53 | `0/0c/Sim_internal_systems.png` | 501x235 | Simulator_Structure | chart (simulator inspector) |
| 54 | `2/28/Sim_sequence.png` | 2291x2525 | Simulator_Structure | diagram/drawing |
| 55 | `f/f5/Sim_stomach_fill_level.png` | 484x239 | Simulator_Structure | chart (simulator inspector) |
| 56 | `7/70/Simulator_windows.PNG` | 1014x699 | Simulator_GUI | screenshot |
| 57 | `d/d4/Start_simulation_v1.png` | 1233x768 | Simulator_GUI | screenshot |
| 58 | `8/81/Textinspector.png` | 750x550 | Brain_Inspector | screenshot |
| 59 | `1/15/Tortoise_git_clone.png` | 419x332 | TortoiseGIT | screenshot |
| 60 | `e/ea/Tortoise_git_commands.png` | 506x902 | TortoiseGIT | screenshot |

### Other image files in the archive

| File | Status |
|---|---|
| `IMG:archive/6/66/20130619095606!Body_feedback.jpg`, `IMG:archive/6/66/20130619095656!Body_feedback.jpg` | Older revisions of `Body_feedback.jpg`, byte-identical to each other. They differ from the current image only in one box ("Stomach System" instead of "Digestive System") **[E]** |
| `wiki/images/bubbles.png?794d8` (135×29) | Wiki logo strip: six one-eyed "bubble" aliens in red/green/blue. Not used in any article **[E]** |
| `wiki/skins/Vector/images/*`, `wiki/resources/src/**/images/*`, `wiki/resources/assets/*` | Standard MediaWiki/Vector skin icons and "Powered by MediaWiki" badges. Not information-bearing; not transcribed |
| ARS `…/themes/arsiniportal/images/sima_logo_transparent_for_web.png` (200×201) | SiMA logo: green word "SiMA" with "ΨAI" below, framed by two green swooshes **[E]** |
| ARS theme images (`bg_*.gif`, `nav-bg_*.gif`, `sidebar_*.jpg`, `search*.png`, `chosen-sprite*.png`) | Site decoration; not information-bearing |
| `web/overview/…_files/png_1_Q-Cq.png` | v38e functional model; see [03](03-overview-graph.md) |
