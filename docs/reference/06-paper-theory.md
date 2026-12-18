# 06 Paper theory (SiMA Scientific Report III, 2015)

[← Index](README.md) · Related: [02 Architecture](02-architecture.md), [04 Modules](04-module-catalogue.md), [05 Data](05-data-structures-and-memory.md), diagrams [paper-functional-model-2015](diagrams/paper-functional-model-2015.puml), [layers-and-levels](diagrams/layers-and-levels.puml), [tracks-level3](diagrams/tracks-level3.puml), [selection-track](diagrams/selection-track.puml), [drive-cycle](diagrams/drive-cycle.puml)

**Source:** `web/SiMA - SciRe III_eV005.0_151029.pdf` (182 pages), "Natural Scientific, Psychoanalytical Model of the Psyche for Simulation and Emulation – Scientific Report III", ICT (E384), TU Wien, SiMA Team, version eV005, 1 October 2015 (P:1) **[E]**.

- Director: D. Dietrich. Project leader: S. Schaat. Translated by S. Stockinger (P:3–4) **[E]**.
- 2015 authors: Brandstätter, Dietrich, Doblhammer, Fittner, Fodor, Gelbard, Huber, Jakubec, Kollmann, Kowarik, Schaat, Wendt, Widholm **[E]**.

Citations are `P:pdf/printed`; the printed page = PDF page − 18. Unless marked, statements in this document are **[E]**.

## 1. Purpose and method

**Abstract (P:4).**
- A holistic model of the brain based on psychoanalytic concepts.
- A layered model that includes a hardware layer, designed top-down.
- Today's result is an extensive simulation, evaluated with use cases.
- A robot/agent implementation was "planned 2016/17".
- The project has run for 15 years at ICT.

**Preface (Dietrich, P:5–11).**
- Freud's **second topographical model** (Id/Ego/Super-Ego) is the *functional* model. The **first topographical model** (Cs/Pcs/Ucs) is the *data* model.
- Five valuation quotas (P:8). "Logic is superimposed on feelings."
- The two distinguishing features: (a) a layered model with top-down levels, (b) fivefold valuation.
- Analogies: the Mealy machine; defense mechanisms as an "immense fortress".

**Five methods (Ch. 1, P:19–21/1–3).**
1. Top-down design.
2. Function-based description.
3. Functional layers with defined interfaces.
4. Conflicting inputs resolved toward a distinct target function.
5. Constant revaluation (cathexis) on every access.

**History of AI phases (Ch. 1).** Symbolic → statistical → embodied → emotion-based. SiMA calls itself the fifth.

**Epistemology (Ch. 3, P:38–65/20–47).**
- Reality = Model + Δ (Eq. 3.1).
- Table 3.1 groups terms into computer terms (datum, class, category, metadatum, composition), psychoanalytic terms (psychic energy, drive, defense, unconscious, conscious) and shared terms (information, function, object, relation, valuation).
- Russell-style axiomatics (Appendix A).
- Function vs data vs behaviour: data describe the dynamic behaviour of functions.
- Mealy machine (Fig 3.2) separates the combinational part from the physical-time part.
- "Psychic energy" is not physical energy. It is a valuation measure, later called psychic intensity.
- Layered model like ISO/OSI (Fig 3.3), with two laws:
  1. A layer's content may change as long as its interfaces are kept.
  2. The implementation is free (hardware or software).
- Lurija's three-block model (Fig 3.12, 5.1).
- Multiple control loops: homeostasis, reflex arcs, pleasure–unpleasure principle (Fig 3.4/3.5).
- Validation is iterative: simulation plus psychoanalyst experts.
- A "complete" model means all layers and all functions of layers 1–3 at level 1 (Fig 5.13). It does not mean all memories.

**Resolving Freud's two topographical models (P:56–57/38–39).**
- Conscious, preconscious and unconscious are **attributes of data**. "The conscious" and "the unconscious" as nouns are no longer used.
- Data may contradict each other; functions may not.
- Units vs instances vs data vs tools are explained with a C++ adder analogy (P:57–59/39–41).

**Fundamental concept (§3.14, P:59–65/41–47).**
- Perception comes mostly from the internal database.
- Images → motions (a few seconds) → acts (longer sequences, need consciousness).
- The body is part of the outside world; the inner world is a valuated symbolic representation.
- Sensors map to micro-symbols, which map to symbols (projection field).
- Symbols are the interface from layer 2 to layer 3 (drive symbols, images, motions).
- Core vs extended consciousness (Damasio/Solms).
- Acts work by simulating variants and choosing the optimum (Kasparov vs Deep Blue).

## 2. Dissertations behind the model (Ch. 2, P:22–37/4–19)

| Author/year | Contribution |
|---|---|
| Russ 03 | Building automation, layered |
| Tamarit 03 | Perceptive awareness (PAM) |
| Pratl / Zucker 06 | Symbolization, symbol grounding |
| Bruckner 07 | HMM statistics |
| Rösener 07 | Behaviour arbitration; robots competing for energy |
| Burgstaller 07 | Situation interpretation, symbol hierarchies |
| Palensky 08 | Affective cognitive architecture, valuated memory |
| Velik 08 | Neurosymbolic networks (layer 2), AnyLogic implementation |
| Lang 10 | Decision unit; model broken into sub-modules with dummies; primary/secondary data structures |
| Zeilinger 10 | Information representation; framework **ARSi10**; "Bubble-World-Simulator"; internal/external performance indicators; ARSiNN = thesis number |
| Deutsch 11 | **ARSi11**: implementation of the Id, seeking system, libidinous/aggressive split, body internal systems; source of wiki Simulator_Structure |
| Muchitsch 13 | **ARSi12** perception framework; ARSin World A-Life multi-agent simulation; defense reduced to a minimum; usable by students |
| Hinterleitner 14 | Inner/outer speech; ontology (domain + general); simplified psycholinguistic model |

## 3. The model

### 3.1 Layers and levels

See [02 §2–3](02-architecture.md#2-three-functional-layers).

- Rider/horse metaphor for Ego and Id (P:84/66).
- Drives are represented in the Id as **drive representatives**: drive source, aim of drive, drive object, quota of affect.
- Outputs are desymbolized in L2 to muscles and glands; reflex arcs stay in L1.
- **L2 feedback and the hormonal system are not considered** because of complexity. This is a stated limitation (P:85/67).

### 3.2 Drives

- **Psychic intensity** = sexual tension (libido, hormonal) + homeostatic tension (self-preservation) (Fig 5.6).
- In SiMA, **libido** means only the drive tension of the sexual track (Freud's first drive theory).
- The libidinous and aggressive components describe the **fusion of drives**.
- Sexual track: the seeking system (L1) produces partial drives (oral, anal, phallic, genital) according to sexual fixation (personality parameters).
- Self-preservation track: homeostasis.
- The QoA is proportional to drive tension. Drive objects and aims are associated from memory.
- Repressed contents can return.
- Stimulation of an erogenous zone lowers the QoA of the partial drive, which is experienced as pleasure.
- Use the term "drive tension", not "drive energy" (UC1 footnotes).
- **Current implementation, 16 QoA types (P:102/84):**
  - 4 self-preservation drives: stomach, rectum, stamina, fluid balance;
  - 4 sexual partial drives: oral, anal, phallic, genital;
  - each × {aggressive, libidinous}.

### 3.3 Valuation: five quotas (Fig 5.7, P:88–89/70–71)

| Quota | Process | Role |
|---|---|---|
| Quota of affect | primary | Pleasure principle; cathexis; defines drive objects and aims; ignores reality |
| Basic emotion | primary | Vector computed from QoA (pleasure, unpleasure, aggressive, libidinous); unconscious; triggers somatic reactions. Basic emotions: anxiety, anger, elation, saturation, mourning, joy |
| Extended emotion | primary (after defense) | Accentuated by defense: envy, greed, pride, pity, guilt, depressive mourning, shame, disgust, hate with object, love with object |
| Neutralized psychic intensity | secondary | Reality principle; the QoA reduced in the drive track; powers secondary-process functions |
| Feeling | secondary | Emotions that can become conscious, named by word presentations. An intensity threshold decides the transfer. "What did I do before when I was in a similar state of feeling?" |

- **Conservation.** The total valuation quota is constant; condensation and displacement move it around.
- Free (primary) vs bound (secondary) psychic intensity.
- The glossary orders the quotas: QoA, neutralized intensity, basic emotion, extended emotion, feeling (P:169–170).
- **Hypercathexis** = psychic intensity above a threshold plus a word presentation. This gives consciousness and focuses attention.
- **Cathexis** = assigning QoA to thing presentations. The cathexis value is time-independent (UC1 footnotes, P:69–70/51–52).

### 3.4 Defense

- Defense is cascaded by conflict intensity:
  - mature mechanisms: sublimation, repression, rationalization;
  - primitive mechanisms: denial, splitting, projection (P:103/85).
- F7 computes a **conflict strength** for each drive wish, emotion and perception against the Super-Ego rules. It passes the inputs on unchanged, together with conflict lists (P:145–146).
- **F55** triggers when neutralized intensity crosses a personality-specific threshold, even without input wishes. Example rule: "Do a good deed every day!" (P:144).
- **F6/F19** pass, alter or repress content. Repressed content goes to DT2. Detached QoA goes to F71.
- PP contents (TPMs with a cathexis threshold) allow displacement and condensation.
- **F47** converts plans back to the primary process so that the Super-Ego checks them again.

### 3.5 Secondary process, reasoning and selection

- **F21.**
  - Extracts the perceived image and searches LTM for word presentations, with `hasNext` associations.
  - Limited neutralized intensity filters the content.
  - Reduces memories to acts (one image per act, the rest via logical associations), producing one WPM per act.
  - Increments the STM time (P:149–150).
- **Two-stage reality check (P:96–98/78–80):**
  1. The reasoning track: abstract, uses social rules.
  2. The action selection track: concrete actions in thought; greatest pleasure gain over the planning horizon.
- **F26** decides **which drive** to satisfy, not the means. Factors: QoA and feelings, social rules, effort (from F51). The highest valuation wins.
- **F52.** "Acting without acting is thinking" (P:156).
- **F29** chooses the planned goal by maximum pleasure / minimum unpleasure. It stores the selectable goals and the planned goal in STM.
- **F61** builds a virtual 360° image from successive cycles with landmarks (a cognitive map). Charting new landmarks is "the first learning in SiMA".
- Without Super-Ego, defense and the secondary process, psychic intensity would be the only ranking of action plans (P:96/78).
- **Wiki process model** (IMG:d/d5/DecisonMaking.png, [decision-making-process.puml](diagrams/decision-making-process.puml)):
  1. extract goals, feelings and drives;
  2. initialize or continue goals;
  3. select a need and its reachable goals;
  4. generate plans and calculate effort;
  5. select one goal;
  6. feed it back to step 2.

### 3.6 Data structures and memory

See [05](05-data-structures-and-memory.md).

## 4. Algorithms stated in the paper

### 4.1 Drive components (F48, P:129–131)

- F48 splits each input into aggressive and libidinous parts, giving 16 entries.
- The personality parameters set the aggressive:libidinous relation separately for sexual and for self-preservation drives.
- A reduction of drive tension is interpreted as **pleasure** and stored in cyclic storage.

### 4.2 Emotion algorithm (F63)

Source: P:142/124, Fig 7.8 [Sch 13]. Input: the scalars pleasure, unpleasure, aggressive portion and libidinous portion.

| Condition | Basic emotion |
|---|---|
| pleasure dominant | happiness (joy) |
| unpleasure dominant | fear (anxiety) |
| unpleasure + high libidinous | sadness |
| unpleasure + high aggressive | anger |
| pleasure + high libidinous | satiation |
| pleasure + high aggressive | elation |

The agent cannot *name* emotions until they become feelings (F20).

The thresholds and weighting are not given **[U]**. W:Personality_Parameters lists F63 parameters RELATIV_THRESHOLD, THRESHOLD_RANGE, PERCEPTION_PLEASURE_IMPACT_FACTOR and PERCEPTION_UNPLEASURE_IMPACT_FACTOR **[E]**. These are probably the knobs for this algorithm **[I]**.

### 4.3 Neutralization (F56)

- The transformation share is set by two personality parameters: self-preservation and sexual.
- Each module has a reserved area in DT3. The intensity is redistributed after every cycle (P:143–144).
- The wiki implementation details are in [05 §5](05-data-structures-and-memory.md#5-f56-desexualizationneutralization-and-dt3-implementation-description).

### 4.4 Combinatorics in F21 (P:150)

- The text gives "(4-1)! = 6 relations" and "(25-1)! = 623 relations".
- The second value is arithmetically wrong: 24! ≈ 6.2·10²³. The pairwise count would be 300. Probably "6.2·10²³" lost its exponent **[I]**. Recorded in [11](11-evidence-gaps.md).

### 4.5 Synchronous cycle

- One activation per function per cycle (P:92/74).
- Cycle ≥10× the process speed.
- Real-time equivalent ≤0.3 s (P:119/101).

## 5. Use cases and evaluation (Ch. 4, P:66–78/48–60)

The agents are Simano (male) and Simana (female); the concrete agents are Adam and Bodo. Use cases are written by psychoanalysts (UC1 by Zsofia Kovacs, revised by Klaus Doblhammer) and turned into technical use cases (tUC). The simulation covers only layer 3.

| UC | Name | Status | Content |
|---|---|---|---|
| UC1 | "Adam seeks Schnitzel" (AsS) | Implemented and published [Bru 13] | See below |
| UC2 | "Adam and Bodo" (AaB) | Being implemented | See below |
| UC3 | Pedagogic interaction ("BS"/EBES) | Idea only | A child (2 y 3 m) builds a tower that topples; the mother (35) is doing taxes; decisions about eye contact vs rebuilding |

**UC1 "Adam seeks Schnitzel".**
- *Goals.* A conflict between hunger and the Super-Ego; association of memories; selection of defense mechanisms; simple action planning.
- *Objects.* Adam; Bodo (a passive agent); a Wiener Schnitzel. Both agents start out of perception range.
- *Personality.* Impulsive, with an aggressive component ≫ libidinous; a strict Super-Ego.
- *Course.*
  - Hunger raises drive tension.
  - The ego reverses affect (aggression → anxiety) and desexualizes QoA for ego functions.
  - Hypercathexis of edible objects focuses perception.
  - Seeing Bodo recalls memories of an older brother, giving aggression → Super-Ego → affect reversal (anger → guilt).
  - Defenses: sublimation, turning against the own person.
- *Five plan alternatives:* share; eat everything; give it all away (anxiety); attack (bite, scratch); do nothing.
- *Choice:* the greatest long-run pleasure / least unpleasure.

**UC2 "Adam and Bodo".**
- *Aim.* Validate nearly all functions. Personality = personality parameters + memories.
- *Two new parameters:*
  - psychic emotion-expression ability → F71;
  - bodily emotion-expression ability → F67.
- *Adam:* low/low on both; prefers reversal of affect and sublimation.
- *Bodo:* high/high; high phallic and anal, low genital and oral partial drives; low neutralization rate; uses projection and identification.
- *Memories:* Adam is the younger brother, Bodo the older (pleasure sharing).
- *Outcomes:*
  1. eat alone;
  2. leave;
  3. leave the Schnitzel to Bodo;
  4. give it to Bodo.
- *Mechanisms:* social interaction through transference; ascribing emotions from bodily cues (sweating, trembling, blushing, facial expression).
- *Behavioural determinants:* environment parameters, personality parameters and memories, combined into deterministic "simulation cases".

**Evaluation evidence.**
- The paper reports that simulation errors were found by validation (Ch. 8, P:163–166/145–148).
- The wiki shows simulator charts over 500 steps (homeostasis and drive QoA; IMG:a/ab/Sim_homeostasis_symbols.png, IMG:d/d4/Sim_drive-quota_of_affect_chart.png).
- No quantitative benchmark appears in the archived material **[U]**.

## 6. Limitations stated by the paper

- Layers 1 and 2 are dummies; data pass straight through (P:82/64, P:120/102).
- L2 feedback, the hormonal system and reflex arcs are not modelled (P:85/67, P:120/102).
- Feedback loops and bypasses are not considered in the first step (P:90/72); the imagination loop can be unstable (P:92/74).
- Learning is not modelled, except F61 landmark charting (P:98–99/80–81, fn 100).
- Extended emotions (guilt, depression, sadness, shame, pity, revulsion, hate, love, envy) are "future" (P:102/84).
- F12 body sensors: "none are as yet implemented" (P:135). F30 and F31 are dummies (P:160). F67 is "not yet being implemented" (P:161). F32 and F68 are out of scope.
- Ego-ideal and self-representation are not modelled; see project "The Self of a Robot" 2013–2015 (P:104/86).
- Ch. 6 calls itself "quite rudimentary" (Ch. 8).
- The report is "constantly being expanded and modified"; Ch. 8 was written "shortly before publication", later than the other chapters (P:163/145).

## 7. Claims that may not be implemented (or are unverifiable here)

| Claim | Where | Status |
|---|---|---|
| Robot/agent embodiment planned 2016/17 | P:4 | Plan only [E]; no evidence of implementation [U] |
| Simulation program to be put into the **public domain** | P:165 | Stated intention [E]; no release in archive [U] |
| UC2 implemented | P:76 | "being implemented" [E] |
| UC3 | P:76–78 | idea only [E] |
| F63/F71 emotion composition, DT4 | Ch. 7 | F63 in Brain Inspector screenshot and parameter tables [E]; F71/DT4 not seen in any wiki implementation evidence [U] |
| F69 goal extraction | Ch. 7 | "Fxx" box in DecisonMaking2.png [E]; class name unknown [U] |
| Fluid balance drive | P:102 | Not in wiki screenshots (STOMACH, STAMINA, RECTUM, LIBIDO only) [E]; implementation unknown [U] |
| Language, ontology, learning | Ch. 8 | Announced for report IV [E] |
| Interoperability with psychoanalysis | Ch. 3 | Methodological claim; not testable from archive |

## 8. Appendices

- **Appendix A.** Axiomatics; terminology tables.
  - Table 1 (psychoanalytic terms, German/English) is an *excerpt* of the NPyG glossary, which is offered as an Excel download on the SiMA site and is not archived **[U]**. See [12](12-glossary.md).
  - Table 2 (technical terms) ends at "Computer system": the excerpt is truncated. Its entry "SiMA: Abbreviation for Artificial Recognition System" is a stale ARS definition **[E]**.
- **Appendix B.** Literature. **Appendix C.** Internet references. **Appendix D.** Copied quotations.
- **Appendix E.** Class and object diagram notation (P:~181).
