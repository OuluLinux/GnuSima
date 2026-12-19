# SiMA / ARS reference documentation (GnuSima)

These documents describe the SiMA model (Simulation of the Mental Apparatus & Applications, called **ARS**, Artificial Recognition System, until 10.02.2015) and its Java simulator **ARSIN / "ARSini World"**. They are written **from documentation only**: the local archive under `web/` (wiki, ARS v38 model pages, the Visio overview page and the 2015 scientific report). No SiMA source code was read, and none is reproduced. Names of classes, files and methods appear only where they are **visible in the documentation**. Every such name is labelled as explicit evidence or as inference.

These documents are meant to support a future GnuSima re-implementation that is functionally and visually faithful. They are **not** an implementation.

## Contents

| # | Document | What it covers |
|---|---|---|
| 01 | [Sources and provenance](01-sources-and-provenance.md) | Inventory of `web/`, citation keys, image inventory (all 60 wiki images + ARS images) |
| 02 | [Architecture](02-architecture.md) | Layers, levels, tracks, Id/Ego/Super-Ego, synchronous cycle, decision-unit structure |
| 03 | [Overview graph](03-overview-graph.md) | Text interpretation of the v38e functional-model figure; PlantUML reconstruction |
| 04 | [Module catalogue](04-module-catalogue.md) | All v38 F-modules with interfaces, memory, parameters; paper-2015 and older numbering |
| 05 | [Data structures and memory](05-data-structures-and-memory.md) | TP/TPM/DM/WP/WPM, associations, memory model, DT1–DT4, memory-access API |
| 06 | [Paper theory](06-paper-theory.md) | Theory, terminology, valuation quotas, algorithms, use cases, evaluation, limitations, claims |
| 07 | [Simulator platform](07-simulator-platform.md) | ARSIN world, MASON, entities, bodies, scheduler, DU framework, configuration, projects |
| 08 | [GUI reference](08-gui-reference.md) | Every window, tab, button and workflow, in replica-level detail |
| 09 | [Image transcriptions](09-image-transcriptions.md) | Transcription of every wiki/ARS image |
| 10 | [Implementation contract](10-implementation-contract.md) | Names of classes, packages, methods, fields, interfaces, keys and conventions, each with an evidence label |
| 11 | [Evidence gaps](11-evidence-gaps.md) | Missing sources, 404s, unreadable/uncertain items, contradictions |
| 12 | [Glossary](12-glossary.md) | German/English terms, abbreviations, naming |
| 13 | [Wiki page catalogue](13-wiki-page-catalogue.md) | All 115 API-listed wiki titles with revision, summary and where they are used |
| 14 | [v38 implementation design](14-v38-design.md) | Psy framework, status of the 42 modules, design choices for open algorithms, UC1 run and its limits |
| 15 | [World phase implementation](15-world-design.md) | Physics, bodies, sensors and actions, decision-unit boundary, scenario loader, headless runner and the choices made where the docs are silent |

### Diagrams (`diagrams/*.puml`)

| Diagram | Content | Main source |
|---|---|---|
| [overview-functional-model-v38.puml](diagrams/overview-functional-model-v38.puml) | Full v38e function/interface graph | overview PNG + ARS pages |
| [paper-functional-model-2015.puml](diagrams/paper-functional-model-2015.puml) | Function graph from paper Ch. 7 (F63–F71 added) | paper |
| [layers-and-levels.puml](diagrams/layers-and-levels.puml) | 3 layers, Id/Ego/Super-Ego | paper Ch. 5, ARS level 1/2 |
| [tracks-level3.puml](diagrams/tracks-level3.puml) | Level-2/3 tracks and cycle | ARS level images, paper Fig 5.10 |
| [decision-unit-framework.puml](diagrams/decision-unit-framework.puml) | DUInterface / BaseDecisionUnit | wiki Decision_Unit_Framework |
| [pa-decision-unit.puml](diagrams/pa-decision-unit.puml) | Psychoanalytic DU, ModuleBase, interfaces | wiki Complex |
| [entity-hierarchy.puml](diagrams/entity-hierarchy.puml) | clsEntity hierarchy | Entity_inheritance_hierarchy_.png |
| [entity-hierarchy-thesis.puml](diagrams/entity-hierarchy-thesis.puml) | Conceptual entity hierarchy (text) | wiki Simulator_Structure |
| [body-hierarchy.puml](diagrams/body-hierarchy.puml) | clsBaseBody / Rich body systems | Body.png, Richbody_uml.png |
| [simulation-sequence.puml](diagrams/simulation-sequence.puml) | Start-up + update/sense/process/execute | Scheduler.png, Clssimplepropertyloader.png |
| [data-structures.puml](diagrams/data-structures.puml) | clsDataStructurePA class tree | Datastructures.jpg |
| [data-structures-paper.puml](diagrams/data-structures-paper.puml) | Conceptual data model | paper Ch. 6 |
| [memory-model.puml](diagrams/memory-model.puml) | Memory layers, cyclic storage, access API | paper Ch. 6, wiki Memory_access |
| [f56-desexualization.puml](diagrams/f56-desexualization.puml) | F56 three-phase algorithm | Desexualization.jpeg + F56 text |
| [selection-track.puml](diagrams/selection-track.puml) | Goal/plan data flow | DecisonMaking2.png |
| [decision-making-process.puml](diagrams/decision-making-process.puml) | Decision-making process model | DecisonMaking.png |
| [drive-cycle.puml](diagrams/drive-cycle.puml) | Drive satisfaction cycle | Drive_satisfaction.jpg |
| [eclipse-projects.puml](diagrams/eclipse-projects.puml) | Project dependencies | Eclipse-projects.png |
| [gui-navigation.puml](diagrams/gui-navigation.puml) | Window/tab navigation | GUI pages |

All diagrams were rendered successfully with PlantUML during the audit (see [11-evidence-gaps.md](11-evidence-gaps.md#audit-record)).

## Evidence labels

Each factual claim carries one of these labels:

- **[E]** Explicit: stated verbatim, or visible, in the cited source.
- **[I]** Inference: my interpretation, combination or cross-check of sources. The reasoning is given.
- **[U]** Unknown: the sources do not settle it. It is listed in [11-evidence-gaps.md](11-evidence-gaps.md).
- **[?]** after a transcription marks text or an edge in an image that is hard to read.

## Citation keys

| Key | Local path (relative to repository root) | Original URL |
|---|---|---|
| `W:Title@oldid` | `web/wiki/sima.ict.tuwien.ac.at/wiki/index.php?title=Title.html` | `https://sima.ict.tuwien.ac.at/wiki/index.php?title=Title&oldid=oldid` |
| `IMG:x/xy/Name` | `web/wiki/sima.ict.tuwien.ac.at/wiki/images/x/xy/Name` | `https://sima.ict.tuwien.ac.at/wiki/images/x/xy/Name` |
| `A:path` | `web/ars-model/sima.ict.tuwien.ac.at/ars-model/v38/path/index.html` | `https://sima.ict.tuwien.ac.at/ars-model/v38/path/` |
| `AIMG:name` | `web/ars-model/sima.ict.tuwien.ac.at/new/wp-content/uploads/2012/04/name` | `https://sima.ict.tuwien.ac.at/new/wp-content/uploads/2012/04/name` |
| `O` | `web/overview/functional_model_110426_V38e_en.html` (+ `_files/png_1_Q-Cq.png`) | local file only (no URL recorded) |
| `P:n/m` | `web/SiMA - SciRe III_eV005.0_151029.pdf` (text: `.txt`), PDF page *n* / printed page *m* | local file only |

Printed page = PDF page − 18 (front matter I–XVIII = PDF pages 1–18).

## Privacy and redistribution notes

- `web/` is local-only source material. It is ignored by git (`/web/`) and is not relicensed. These documents quote it only briefly, for reference.
- Some wiki pages (Welcome, Welcome_Students, Documentation_guidelines) contain access credentials. They are **not** reproduced here.
- Operating-system user names visible in screenshots are replaced with `<username>`.
