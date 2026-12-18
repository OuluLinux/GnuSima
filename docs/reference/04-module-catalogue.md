# 04 Module catalogue

[← Index](README.md) · Graphs: [v38](diagrams/overview-functional-model-v38.puml), [paper 2015](diagrams/paper-functional-model-2015.puml)

## 1. v38 module table

Source: the 42 ARS v38 module pages, `A:top-down-level-4/<slug>/`. The **Inputs**, **Outputs**, **Top-down breakdown**, **Memory** and **Personality parameters** columns are copied from the structured lists **[E]**. The last column is my English summary of the German "Technische Beschreibung" (translation **[I]**; content **[E]**). Wiki pages `W:F01_–_…` … `W:F62_–_…` carry the same German text (see [13](13-wiki-page-catalogue.md)). `W:F4_–_Fusion_of_self-preservation_drives` redirects to F04.

Note that the ARS pages list DT1 under "Personality parameters" for F45, and DT2 under "Personality parameters" for F35 and F54. These are memory entries placed in the wrong field **[I]**.

| Module | Name (v38) | Inputs | Outputs | Top-down breakdown (L1 / L2 / L3) | Memory | Pers. param. | Technical description (translated summary of "Technische Beschreibung") |
|---|---|---|---|---|---|---|---|
| [F01](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f1-sensors-metabolism/) | Sensors metabolism | I0.3 from the body | I1.2 to F02 | Body / Sensors for self-preservation drives / Sensors for self-preservation drives |  | DP02 | Detect sensor data (metabolism). |
| [F02](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f2-neurosymbolization-of-needs/) | Neurosymbolization of needs | I1.2 from F01 | I2.2 to F03 | Body / Sensors for self-preservation drives / Sensors for self-preservation drives |  |  | Neurosymbolization. |
| [F03](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f03-generation-of-self-preservation-drives/) | Generation of self-preservation drives | I2.2 from F02 | I3.2 to F04 | Id / Drive track/unconscious / Self-preservation drives |  |  | Form raw thing-presentation data from images/scenarios (drive representation); forward drive tensions. |
| [F04](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f4-fusion-of-self-preservation-drives/) | Fusion of self-preservation drives | I3.2 from F03 | I3.4 to F48 | Id / Drive track/unconscious / Self-preservation drives |  |  | Split drives into aggressive/libidinous parts depending on time course and QoA strength; check whether drive tension was reduced → generate corresponding pleasure. |
| [F06](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f6-defense-mechanisms-for-drives/) | Defense mechanisms for drives | I5.5 from F55; I5.13 from F07 | I5.17 to F20; I5.18 to F08 | Ego / Defense mechanisms / Defense mechanisms | DT2 – Repressed content | DP12 | Select defense mechanism for contents the Super-Ego marked with unpleasure; execute it (repression, denial, …; repression detaches QoA from object and routes it to F20); write repressed drive contents to a temporary container (re-emerge at F54); recognise primally repressed contents (higher weight). Text lists 9 defenses: Verdrängung, Wendung gegen die eigene Person, Intellektualisierung, Reaktionsbildung, Verschiebung, Verkehrung ins Gegenteil, Sublimierung, Projektion, Verleugnung. |
| [F07](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f07-super-ego-reactive/) | Super-Ego reactive | I5.10 from F18; I5.12 from F55 | I5.11 to F19; I5.13 to F06 | Super-Ego / Super-Ego / Super-Ego | DT3 – Psychic [sic: Psychich] energy | DP11 | Associate unconscious Super-Ego rules with contents → output potential unpleasure; compute neutralized drive energy to discharge. |
| [F08](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f08-conversion-to-secondary-process-for-drive-wishes/) | Conversion to secondary process for drive-wishes | I5.18 from F06 | I6.3 to F23; I6.5 to F20 | Ego / Defense mechanisms / Conversion to secondary process | DT3 – Psychic [sic: Psychich] energy; DS08 |  | Consumes psychic energy (modulates capability); bind symbol (word) presentations to thing presentations; temporal, spatial, hierarchical order; fix QoA to thing presentations; recognise and mark phantasized (planned) content. |
| [F10](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f10-sensors-environment/) | Sensors environment | I0.4 from the body | I1.3 to F11 | Body / Sensors environment / Sensors environment |  | DP03 | Detect sensor data (environment). |
| [F11](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f11-neurosymbolization-environment/) | Neurosymbolization environment | I1.3 from F10 | I2.3 to F14 | Body / Sensors environment / Sensors environment |  |  | Neurosymbolization. |
| [F12](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f12-sensors-body/) | Sensors body | I0.5 from the body | I1.4 to F13 | Body / Sensors body / Sensors body |  | DP04 | Detect sensor data (body). |
| [F13](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f13-neurosymbolization-body/) | Neurosymbolization body | I1.4 from F12 | I2.4 to F14 | Body / Sensors body / Sensors body |  |  | Neurosymbolization. |
| [F14](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f14-external-perception/) | External perception | I2.3 from F11; I2.4 from F13 | I2.6 to F46 | Ego / Perception track/unconscious / Memory traces | DS14 |  | Convert to raw thing-presentation data; match existing templates; group into meshes. |
| [F18](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f18-composition-of-affects-for-perception/) | Composition of affects for perception | I5.9 from F45 | I5.10 to F7 | Id / Perception track/unconscious / Affects |  |  | Merge all QoA of the same type (type = drive component aggressive/libidinous). |
| [F19](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f19-defense-mechanisms-for-perception/) | Defense mechanisms for perception | I5.11 from F07; I5.14 from F55 | I5.15 to F21; I5.16 to F20 | Ego / Defense mechanisms / Defense mechanisms | DT2 – Repressed content | DP13 | Select and execute defense for perception; write repressed perception to temporary container (re-emerges at F35); recognise primal-repression marks. Text lists: Rationalisierung, Spaltung, Projektive Identifizierung, Entwertung/Idealisierung, Verleugnung, Projektion. |
| [F20](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f20-inner-perception-affects/) | Inner perception (affects) | I5.16 from F06; I5.17 from F19; I6.4 from F21; I6.5 from F08 | I6.2 to F26 and F29 | Ego / Defense mechanisms / Conversion to secondary process | DT3 – Psychic [sic: Psychich] energy | DP14 | Assemble emotions/feelings; consumes psychic energy; bind word/symbol presentations to QoA/emotions; recognise and mark phantasized content; merge parallel experienced and remembered QoA; compute neutralized energy to discharge. |
| [F21](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f21-conversion-to-secondary-process-for-perception/) | Conversion to secondary process for perception | I5.15 from F19 | I6.1 to F61; I6.4 to F20 | Ego / Defense mechanisms / Conversion to secondary process | DT3 – Psychic [sic: Psychich] energy; DS21 |  | Same steps as F08 for perception (word presentations, order, fixing QoA, marking phantasy). German text names localization "F62" (should be F61). |
| [F23](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f23-external-perception-focused/) | External perception (focused) | I6.3 from F08; I6.12 from F61 | I6.6 to F51 | Ego / Selection of desire /conscious / Selection of drive-wish | DT3 – Psychic [sic: Psychich] energy |  | Cathexis; collect unordered list of drives and perceptions and prioritise it; consumes psychic energy. |
| [F26](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f26-decision-making/) | Decision making | I6.7 from F51 | I6.8 to F52 | Ego / Selection of desire /conscious / Selection of drive wish | DT3 – Psychic [sic: Psychich] energy; DS26 |  | Weigh reality-checked perception / social rules / drive demands / mood → satisfaction demands (feeling + object); DB access to social rules (DS26); select 3 satisfaction demands; cathexis. |
| [F29](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f29-evaluation-of-imaginary-actions/) | Evaluation of imaginary actions | I6.2 from F20; I6.9 from F53; I6.10 from F52 | I6.11 to F30 and F52 | Ego / Selection of action plan /conscious / Composition of action plan | DT3 – Psychic [sic: Psychich] energy |  | Weigh inputs (reality check, effectiveness = cost/benefit, mood), weigh n action plans, decide for one plan. |
| [F30](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f30-motility-control/) | Motility control | I6.11 from F29 | I2.5 to F31 and F52 | Ego / Selection of action plan /conscious / Motility control | DT3 – Psychic [sic: Psychich] energy; DS30 |  | Analyse plan; individual movement sequences; decompose plan; start new / continue previous; relate simulation step to execution time ("speed of ARSIN for walking, eating, …"); DB driver. |
| [F31](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f31-neuro-desymbolization-action-commands/) | Neuro-desymbolization action commands | I2.5 from F30 | I1.5 to F32 | Body / Actuators / Actuators |  |  | Empty/dummy function. |
| [F32](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f32-actuators/) | Actuators | I1.5 from F31 | I0.6 to the body | Body / Actuators / Actuators |  | DP05 | Driver for outputs. |
| [F35](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f35-emersion-of-blocked-content/) | Emersion of blocked content | I5.7 from F37 | I5.8 to F45 | Id / Perception track/unconscious / Emersion |  | DT2 – Repressed content | Attach repressed contents to I5.7 contents when an association is possible → "burdened perception". |
| [F37](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f37-primal-repression-for-perception/) | Primal repression for perception | I5.6 from F46 | I5.7 to F35 | Id / Perception track/unconscious / Emersion |  | DP07 | Attach primally repressed contents to the constructed perception; mark them. |
| [F39](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f39-seeking-system-libido-source/) | Seeking system (Libido source) | I0.1 from the body (constant libido source); I0.2 from the body (erogenous zones) | I1.1 to F40 | Body / Sensors for sexual drives / Sensors for sexual drives |  | DP01 | Detect sensor data (libido source). I0.1 = constant libido rate per time; I0.2 = erogenous zones / sex hormones. |
| [F40](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f40-neurosymbolization-of-libido/) | Neurosymbolization of libido | I1.1 from F39 | I2.1 to F41 | Body / Sensors for sexual drives / Sensors for sexual drives |  |  | Neurosymbolization. |
| [F41](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f41-libidostasis/) | Libidostasis | I2.1 from F40 | I3.1 to F43 | Id / Drive track/unconscious / Libido accumulation |  |  | Form raw thing-presentation data from neurosymbols; forward drive tensions. |
| [F43](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f43-separation-into-partial-sexual-drives/) | Separation into partial sexual drives | I3.1 from F41 | I3.3 to F48 | Id / Drive track/unconscious / Libido accumulation | DT1 – Libido buffer | DP06 | Split drive tension into partial drives (oral, anal, phallic, genital) and libidinous/aggressive parts. |
| [F45](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f45-libido-discharge/) | Libido discharge | I5.8 from F35 | I5.9 to F18 | Id / Perception track/unconscious / Libido discharge |  | DT1 – Libido buffer | Check whether burdened perception is suitable for libido discharge; discharge libido (store psychic energy amount); generate pleasure from reduction of unpleasure. |
| [F46](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f46-fusion-with-memory-traces/) | Fusion with memory traces | I2.6 from F14; I5.19 from F47; I5.20 from F62 | I5.6 to F37 and F57 | Ego / Perception track/unconscious / Memory traces | DS46 |  | Associate memories with raw thing-presentation data (1st valuation = meaning) → thing presentations; fuse ONLY with phantasized content. |
| [F47](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f47-conversion-to-primary-process/) | Conversion to primary process | I6.9 from F52 | I5.19 to F46 | Ego / Selection of action plan/conscious / Composion of action plan |  |  | Remove order from phantasized (planned) content (acts → thing presentations). |
| [F48](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f48-accumulation-of-affects-for-drives/) | Accumulation of affects for drives | I3.3 from F43; I3.4 from F4 | I4.1 to F62 | Id / Drive track/unconscious / Affects |  |  | Merge QoA and raw thing-presentation data into a list of drive candidates. QoA is a measure of unpleasure, proportional to accumulated drive energy. |
| [F49](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f49-primal-repression-for-drives/) | Primal repression for drives | I5.1 from F57 | I5.2 to F54 | Id / Drive track/unconscious / Emersion |  | DP07 | Attach primally repressed contents to remembered drive contents; mark them; they change QoA. |
| [F51](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f51-reality-check-wish-fulfillment/) | Reality check wish fulfillment | I6.6 from F23 | I6.7 to F26 | Ego / Selection of desire /conscious / Reality check | DT3 – Psychic [sic: Psychich] energy; DS51 |  | Define requirements and possibilities; query possibilities from DB; generate a measure of difficulty of satisfying a demand from reality. |
| [F52](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f52-generation-of-imaginary-actions/) | Generation of imaginary actions | I2.5 from F30; I6.8 from F26; I6.11 from F29 | I6.9 to F29 and F47 and F53 | Ego / Selection of action plan /conscious / Composition of action plan | DT3 – Psychic [sic: Psychich] energy; DS52 |  | Analyse action goal; retrieve plans and sub-plans via DS52; compose plans; trial action (simulation); refine with I6.11; drive inhibition (long-term goals reduce valuation of short-term ones). |
| [F53](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f53-reality-check-action-planning/) | Reality check action planning | I6.9 from F52 | I6.10 to F29 | Ego / Selection of action plan /conscious / Reality check | DT3 – Psychic [sic: Psychich] energy; DS53 |  | Receive 3×3 action plans; DB access to real-world knowledge; remove attached feeling; evaluate feasibility (add a feeling for difficulty); compute neutralized energy to discharge. |
| [F54](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f54-emersion-of-blocked-drive-content/) | Emersion of blocked drive content | I5.2 from F49 | I5.3 to F56 | Id / Drive track/unconscious / Emersion |  | DT2 – Repressed content | Attach repressed drive contents to I5.2 contents when association possible. |
| [F55](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f55-super-ego-proactive/) | Super-Ego proactive | I5.4 from F56 | I5.5 to F06; I5.12 to F07; I5.14 to F19 | Super-Ego / Super-Ego / Super-Ego | DT3 – Psychic [sic: Psychich] energy | DP10 | Proactive Super-Ego receives only drive contents, no perceptions; compute neutralized energy; retrieve proactive social rules ("Mach jeden Tag eine gute Tat" = do a good deed every day). |
| [F56](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f56-desexualizationneutralization/) | Desexualization/Neutralization | I5.3 from F54 | I5.4 to F55 | Id / Drive track/unconscious / Emersion | DT1 – Libido buffer; DT3 – Psychic [sic: Psychich] energy | DP09 | Reduce drive QoA; distribute to modules; control amount of discharged neutralized energy; generate pleasure accordingly. Wiki adds English implementation section (see 05 §5). |
| [F57](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f57-memory-traces-for-drives/) | Memory traces for drives | I5.20 from F62; I5.6 from F46 | I5.1to F49 | Id / Drive track/unconscious / Memory traces |  |  | For previously generated drive candidates, remember drive objects and actions (drive aims) as satisfaction possibilities. |
| [F61](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f61-localization/) | Localization | I6.1 from F21 | I6.12 to F23 | Ego / Defense mechanisms / Conversion to secondary process | DT3 – Psychic [sic: Psychich] energy; DS61 |  | Placeholder text "dada" only. |
| [F62](https://sima.ict.tuwien.ac.at/ars-model/v38/top-down-level-4/f62-drive-objects-and-actions/) | Drive objects and actions | I4.1 from F48 | I5.20 to F57 and F46 | Id / Drive track/unconscious / Memory traces | DS62 |  | Placeholder text "dada" only. |

### 1.1 Memory and parameter assignments (v38) [E]

| Store | Modules |
|---|---|
| DT1 Libido buffer | F43, F45, F56 |
| DT2 Repressed content | F06, F19 (write); F35, F54 (read) |
| DT3 Psychic energy | F07, F08, F20, F21, F23, F26, F29, F30, F51, F52, F53, F55, F56, F61 |
| DSnn static DB | DS08 F08, DS14 F14, DS21 F21, DS26 F26, DS30 F30, DS46 F46, DS51 F51, DS52 F52, DS53 F53, DS57 F57, DS61 F61, DS62 F62 |
| DPnn personality parameters | DP01 F39, DP02 F01, DP03 F10, DP04 F12, DP05 F32, DP06 F43, DP07 F37 & F49, DP09 F56, DP10 F55, DP11 F07, DP12 F06, DP13 F19, DP14 F20 |

The memory pages (DSnn, DTn) and the DP pages have titles but no body text **[E]**. Their contents are unknown **[U]**.

### 1.2 Contradictions inside the ARS module pages [E]

- **F01.** The list gives output I1.2; the German "Ausgänge" section says I1.1.
- **F20 vs F06/F19.** F20's inputs list "I5.16 from F06, I5.17 from F19", but F06 outputs I5.17 and F19 outputs I5.16 (swapped).
- **F29.** Its inputs list "I6.9 from F53, I6.10 from F52", but F52 outputs I6.9 and F53 outputs I6.10 (swapped).
- **F21.** The text says "Lokalisierung (F62)", but the list says I6.1 → F61.
- **Stale E-numbering in text:** F06 mentions "E20"; F39 and F10 mention "E39" and "E10".
- **Typos:** F57 has "I5.1to"; the DT3 title is "Psychich energy".
- **Placeholders:** F61 and F62 contain only "dada"; F56 and F57 contain placeholder lines "dada"/"daad".

## 2. Functions in the 2015 paper (Ch. 7, grouped by track)

Source: P:120–162/102–144. Inputs, outputs and stores as printed **[E]**. Edges marked **[?]** are inconsistent in the text.

| Track | Function | In → Out | Stores / params | Notes |
|---|---|---|---|---|
| Sexual drive | F39 Seeking System (Libido Source) | I0.1 → I1.1 | DP1 | Hormone release, libido; "the body continually produces the same constant amount of libido" |
| | F40 Neurosymbolization of Libido | I1.1 → I2.1 | — | Symbolization of libido + erogenous zones |
| | F64 Partial Sexual Drives | I2.1 → I3.3 | DT1 out, DP15, cyclic | Text body says "In function F65" (error). Outputs (oral/anal/genital/phallic, QoA) |
| Self-preservation | F1 Sensors Metabolism | I0.2 → I1.2 | DP2 (stomach size) | v38 uses I0.3 |
| | F2 Neurosymbolization of Needs | I1.2 → I2.2 | — | Symbols: stomach contents, energy consumption, internal pressure, body state, stamina, stomach tension, adrenaline, blood sugar, energy, body temperature |
| | F65 Generation of QoA for Self-Preservation Drives | I2.2 → I3.4 | DT1 out, DP16, cyclic | (stomach / stamina / rectum / fluid balance, QoA) |
| Applied drive | F48 Generation of Drive Components | I3.3, I3.4 → I4.1 | DT1 out, pleasure out, cyclic | Splits into aggressive/libidinous → 16 entries; reduction of drive tension = pleasure |
| | F57 Generation of Drive Representatives | I4.1 → I5.1 | LTM | Hallucinatory wish fulfilment; memory search for objects and aims |
| | F49 Primal Repression for Drive Wishes | I5.1 → I5.2 | DP7 | |
| | F54 Emersion of Blocked Drive Content | I5.2 → I5.3 | DT2 in | Output: drive source, aims, objects, QoA |
| Environment perception | F10 Sensors Environment | I0.3 → I1.3 | DP3 | 5 senses → images and motions |
| | F11 Neurosymbolization Environment | I1.3 → I2.3 | — | Weighted images and motions |
| Body perception | F12 Sensors Body | I0.4 → I1.4 (printed "I1.3") | DP4 | "none are as yet implemented" |
| | F13 Neurosymbolization Body | I1.4 → I2.4 | — | |
| Perception | F14 External Perception | I2.3, I2.4, I5.1 → I2.6 | LTM | Recognition via expectations from drives and emotions |
| | F46 Memory Traces for Perception | I2.6, I5.19 → I5.6 | LTM, STM | Template images activated; localization storage adds objects behind the agent |
| | F37 Primal Repression for Perception | I5.6 → I5.7 | DP7 | Paper mislabels the F35/F37 names in one place |
| | F35 Emersion of Blocked Content | I5.7 → I5.8 | DT2 | |
| | F45 Discharge of Psychic Intensity | I5.8 → I5.9 | DT1 out | Perceived executed drive aims |
| | F18 Composition of QoA for Perception | I5.9 → I5.10 | — | Merge equivalent TP–drive-representative links |
| | F63 Composition of Emotions | I5.3, I5.10 → I5.21 | DT4 in | Emotion algorithm, see [06 §4.2](06-paper-theory.md#42-emotion-algorithm-f63) |
| Defense | F56 Desexualization/Neutralization | I5.3 → I5.4 | DT3 in/out, DT4 out, param | |
| | F55 Super-Ego Proactive | I5.4, I5.21 → I5.5, I5.12, I5.14 | DT1 in, DP10, cyclic | Threshold-triggered rules |
| | F7 Super-Ego Reactive | I5.10, I5.12 → I5.11, I5.13 | DT1 in, DP11 | Computes conflict strength |
| | F6 Defense Mechanisms for Drive Wishes | I5.5, I5.13 → I5.17, I5.18 | "repressed content DT3" [sic; v38: DT2], DP9 [sic; v38: DP12] | |
| | F19 Defense Mechanisms for Perception | I5.11, I5.14 → I5.15, I5.16 | DT2 out, DP13 | |
| Transformation | F71 Composition of Extended Emotion | I5.16, I5.17 → I5.20, I5.21 | — | Guilt, shame, pity, envy |
| | F21 Transformation to SP (Perception) | I5.15 → I6.1 | DT3, LTM, param | Increments the STM time variable (first SP function) |
| | F20 Composition of Feelings | I5.21 → I6.2 | DT3, LTM, DP20 | |
| | F8 Transformation to SP (Drive Wishes) | I5.18 → I6.3 | DT3, LTM | One goal per drive representative, sorted by QoA |
| Reasoning | F69 Extraction of Possible Goals | I6.2, I6.3 → I6.14 | STM | |
| | F23 Focus of Attention | I6.14 → I6.13 | STM | Hypercathexis |
| | F61 Localization | I6.13 → I6.12 | LTM, STM, cyclic | Virtual 360° image; "first learning in SiMA" |
| | F51 Reality Check Wish Fulfilment | I6.12 → printed "I6.13" [?] | STM | Consumer F26 expects I6.7 |
| Selection | F26 Decision Making | I6.1, I6.3, I6.7 → printed "I6.13" [?] | STM | Decides which drive, not the means |
| | F52 Generation of Imaginary Actions | I6.8 → printed "I6.13" [?] | STM | "Acting without acting is thinking" |
| | F53 Reality Check Action Planning | I6.9 → I6.10 | STM | |
| | F29 Evaluation of Imaginary Actions | I6.10 → I6.11 | STM | |
| Imagination | F47 Conversion to Primary Process | I6.11 → I5.19 | — | |
| Action | F30 Mobility Control | I6.11 → I2.5 | LTM, cyclic | "this function is a dummy" |
| Actuator | F31 Neurosymbolization Action Commands | I2.5 → I1.5 | — | Dummy |
| | F67 Bodily Emotion Reaction | I5.20 → I1.6, I1.8 | — | "not yet being implemented" |
| | F32 Actuators for Muscles | I1.5 → I0.5 | DP5 | Out of SiMA scope |
| | F68 Actuators for Glands | I1.5 → I0.5 | DP5 | |

## 3. Model versions

| Concept | Old E-numbering (UML, ARSi10/11) | Brain Inspector screenshot | v38 (ARS / overview) | Paper 2015 (v38r) |
|---|---|---|---|---|
| Libido neurosymbolization | E40_NeurosymbolizationOfLibido | F40 | F40 | F40 |
| Libidostasis | E41_Libidostasis | F41 | F41 | merged into F64 [I] |
| Partial sexual drives | E43_SeparationIntoPartialSexualDrives | F43 | F43 | F64 Partial Sexual Drives |
| Libido discharge | E45_LibidoDischarge | F45 | F45 Libido discharge | F45 Discharge of Psychic Intensity |
| Self-preservation drives | — | F3, F4 | F03, F04 | F65 |
| Drive objects | — | (absent) | F62 | merged into F57 [I] |
| Emotions | — | F63 | — | F63, F71 |
| Goal extraction | — | — | — | F69 (shown as "Fxx" in DecisonMaking2.png [I]) |
| Bodily reaction / glands | — | — | — | F67, F68 |
| F46 | — | F46 | "Fusion with memory traces" | "Memory Traces for Perception"; class `F46_MemoryTracesForPerception` in W:Logging@762 [E] |
| F57 | — | F57 | "Memory traces for drives"; class string `F57_MemoryTracesForDrives` (Textinspector.png) [E] | "Generation of Drive Representatives" |

Further points:
- **Function count.** The paper's Ch. 7 title says "F1 to F66", but the text says 45 functions **[E]**. The wiki says "44 module classes (F01–F66)" **[E]**. The numbering is historical and was meant to be renumbered **[E]** (P:120/102).
- **Configuration keys.** W:Configure_Drive_Track and W:Personality_Parameters already use F63, F64 and F65 as configuration keys **[E]**. They therefore document a code state newer than v38 **[I]**.

## 4. Interface naming

- **Ix.y [E].** Interface between functions; x = layer/level index, y = serial number (O legend; P:98/80).
- **Dx.y [E].** Interface to a data store, e.g. D1_1…D1_4 for the libido buffer (IMG:a/a6/Pa_example_uml.png).
  - v38 code shows D2_3, D3_5, D3_6, D3_7 and D4_1 interface files **[E]** (IMG:5/50/Eclipse_plugin_use_3.PNG).
  - Their mapping to DT stores is unknown **[U]**.
- **Java interface names [E].** Checkstyle enforces `(itf[A-Z][a-zA-Z0-9]*$)|(([ID][0-9]_[0-9]*_(receive)|(send))` (IMG:5/50/Eclipse_plugin_use_3.PNG). See [10](10-implementation-contract.md#3-interfaces).
- **Inspector tab names [E].** Module inspector tabs use "rcv I4_1" and "snd I5_1" (IMG:8/81/Textinspector.png).
