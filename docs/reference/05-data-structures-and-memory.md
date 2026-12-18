# 05 Data structures and memory

[← Index](README.md) · Diagrams: [data-structures](diagrams/data-structures.puml) (implementation), [data-structures-paper](diagrams/data-structures-paper.puml) (concept), [memory-model](diagrams/memory-model.puml), [f56-desexualization](diagrams/f56-desexualization.puml)

## 1. Conceptual data model (paper, Ch. 6)

Source: P:105–119/87–101. All points **[E]** unless labelled otherwise.

### 1.1 Primary process (unconscious)

**Inputs to layer 3.**
- Symbols from layer 2: drive symbols, images, motions.
- Valuations: QoA, basic and extended emotions, neutralized intensity. Valuations are vectors.
- PP data have no temporal structure other than simultaneity, and no hierarchy.

**Thing presentation (TP).**
- Atomic and valuated by QoA.
- Represents shapes, colours, sounds, smells, flavours, body information, homeostatic information and automated movements.
- Is an attribute of a TPM.
- TP was introduced for performance, because querying the type of every element was costly.

**Thing presentation mesh (TPM).**
- An image or motion element.
- Holds associations to TPMs/TPs, each with a TYPE and an IDENTIFIER (e.g. type IMAGE, identifier = image name).
- Every TPM has ≥1 association; every association belongs to exactly one TPM (Fig 6.2).
- A TPM cannot exist without a TP and vice versa.

**Drive mesh (DM).**
- Stores the component (aggressive / libidinous), the partial drive and the QoA (0..1) directly.
- Drive source, aim of drive and drive object are linked by associations.
- Multiplicities (Fig 6.3):
  - each DM has exactly one source, one object and one aim;
  - objects and aims may belong to many DMs;
  - each drive source has exactly **two** DMs (aggressive and libidinous), e.g. stomach.

**PP associations.** TPM–TPM, TPM–TP and TPM–DM. They carry a connection strength and are **not directional**.

**Images.**
- perception image (snapshot);
- memorized image (memory trace, never forgotten);
- template image (generalization class).
- A motion is a short sequence symbol. Acts exist only in the SP.
- Fig 6.4 shows association weights of 1.0.

### 1.2 Valuations

**Quota of affect (QoA).** A number in 0..1, part of the DM.

**Basic emotion.** A vector of four scalars in 0..1:
1. aggregation of all QoA;
2. current pleasure;
3. aggregated libidinous QoA;
4. aggregated aggressive QoA.

The paper names six implemented basic emotions in two places:

| P:102/84 | Ch. 6 (with German) |
|---|---|
| anger | anger (Wut) |
| sadness | mourning (Trauer) |
| satiation happiness | love-saturation (Glücklichkeit-Sättigung) |
| elation happiness | love-elation (Glücklichkeit-Hochgefühl) |
| anxiety | anxiety (Angst) |
| joy | joy (Freude) |

**Extended emotion.** Results from defense accentuation, e.g. conflict strength + anger → guilt.

**Neutralized psychic intensity.** A configurable percentage of the QoA. It regulates the depth of thinking and the planning horizon.

**Feeling.** The only SP valuation. A vector named by word presentations.

### 1.3 Secondary process ((pre)conscious)

**Word presentation (WP)** and **word presentation mesh (WPM)** (Fig 6.5, 6.6).
- A WPM has ≥1 WP/WPM association and ≥1 TPM.
- Example: the TPM of the green agent ↔ WPM "GREEN AGENT".

**SP associations are directional**, e.g. "Harold is a bird". Fig 6.7 lists the types; Fig 6.8 uses `hasPart` in the text but "partOf" in the figure.

**Labeled image** (Fig 6.8): agent, CAKE, agent eating CAKE.

**Act** (Fig 6.9, "Dinner for One").
- IMAGE:DINNER FOR ONE is the generalization.
- Sequence: GREEN AGENT MOVES TO CAKE –hasNext→ GREEN AGENT EATS CAKE –hasNext→ GREEN AGENT MOVES AWAY.
- Each step is linked by `hasSuper` to the generalization; weights are 1.0.
- The capitalised terms were "adopted into the simulation package as they stand".

**Goal.** A WPM that carries the content of a drive representative. F8 creates one goal per drive representative, sorted by QoA.

**Word Presentation Sequence (WPS).** A WPM with antecessor/successor links.

## 2. Implementation class tree (wiki)

Source: `IMG:7/7b/Datastructures.jpg`, page W:Datenstrukturen@354. That page links the concept document `arsini.org/download/49`, which is not archived **[U]**.

All names, fields and types below are copied as printed **[E]**; `#` = protected, `-` = private.

**Root**
- `clsDataStructurePA` (abstract) `#moDS_ID:int`, `#moDataStructureType:eDataType`, `#moContentType:string`

**Primary branch**
- `clsPrimaryDataStructure` (abstract)
  - `clsPhysicalRepresentation` (abstract)
    - `clsPhysicalStructureComposition` (abstract) `#moExternalAssociatedContent:ArrayList<clsAssociation>`, `#moAssociatedContent:ArrayList<clsAssociation>`
      - `clsThingPresentationMesh` `-moContent:string`
    - `clsThingPresentation` `-moContent:object`
  - `clsHomeostaticRepresentation` (abstract)
    - `clsDriveMesh` `-moContent:string`, `-mrPleasure:double`, `-mrCathegoryAnal`, `-mrCathegoryGenital`, `-mrCathegoryOral`, `-mrCathegoryPhalic` (all double; spelling sic)

**Associations**
- `clsAssociation` (abstract) `#mrWeight:double`, `#moAssociationElementA`, `#moAssociationElementB : clsDataStructurePA`
  - `clsAssociationAttribute`
  - `clsAssociationPrimary`
  - `clsAssociationSecondary` `-moPredicate:string`
  - `clsAssociationTime`
  - `clsAssociationDriveMesh`
  - `clsAssociationWordPresentation`

**Secondary branch**
- `clsSecondaryDataStructure` (abstract) `#moContent:string`
  - `clsWordPresentation`
  - `clsLogicalStructureComposition` (abstract) `#moInternalAssociatedContent`, `#moExternalAssociatedContent : ArrayList<clsAssociation>`
    - `clsWordPresentationMesh`

**Later names visible elsewhere [E]**
- `clsWordPresentationMeshGoal extends clsWordPresentationMesh` and `clsAffect` (W:AufgabenVSVTWS2012@235);
- `clsDataStructureContainer`, `clsPair<Double, …>`, `eContentType`, `clsPrimaryDataStructure`, `clsAssociationWordPresentation` (W:Memory_access@483);
- `clsConcept`, `clsDataStructureConv…` (truncated tab name; IMG:5/50/Eclipse_plugin_use_3.PNG).

**Comparison with the paper [I].**
- The DM in the class diagram has four "category" doubles (oral/anal/genital/phallic) and a pleasure value. The paper instead describes one component, one partial drive and one QoA per DM. The diagram is therefore older than, or different from, the paper's design.
- The runtime string format in `IMG:8/81/Textinspector.png` (`QoA=…:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=STOMACH:Orifice=ORAL_MUCOSA`) matches the paper's design.

### 2.1 Observed toString formats [E]

- **DM** (Textinspector.png):
  `|DM::QoA=0.32772:DComponent=AGGRESSIVE:PartialID=UNDEFINED:Organ=STOMACH:Orifice=ORAL_MUCOSA: :Internal=[::ASSOCIATI…`
  - DComponent values: AGGRESSIVE, LIBIDINOUS.
  - PartialID values: UNDEFINED, ORAL.
  - Organ values: STOMACH, STAMINA, RECTUM, LIBIDO.
  - Orifice values: ORAL_MUCOSA, TRACHEA, RECTAL_MUCOSA.
- **TP/WP and association lines** (Git_repo_view.png): `::TP::-1:PHANTASYFLAG:TRUE`, `::WP::-1:PHANTASYFLAG:TRUE`, `::WP::-1:ACTION:SEARCH1`, `PHI:ENTITY2IMAGE`, `ENTITY:CAKE(null:null)`.
  - **[I]** "-1" is the data-structure ID (`moDS_ID`) of a newly created, unstored structure.
- **Chart legend** (Chart.png): `A.-.STAMINA`, `L.O.LIBIDO`.
  - **[I]** Format = component (A/L) . partial drive ("-" = none, "O" = oral) . organ.

## 3. Memory model

**Paper (Fig 6.10 3D, Fig 6.11 2D; P:117–119/99–101) [E]:**
- Memory is an orthogonal "second plane" alongside the three functional layers.
  - Memory layer 1 = storage. Long-term memory is ROM-like and never forgotten. Short-term memory lasts about 3 s unless refreshed (the paper calls this value arbitrary).
  - Memory layer 2 = access control.
  - Memory layer 3 = psyche.
- Learning is not modelled.
  - Exception: F61 charting new landmarks, "first learning in SiMA".
- Personal memories plus personality parameters form the agent's personality. Parameters are constant during a run (P:70–75/52–57).
- Agent memories are edited with **Protégé 3.4.4 (Frames)** **[E]** (W:Code_repository_and_Eclipse@706). The memory file format is unknown **[U]**.

### 3.1 Cyclic storage (simulation construct)

| Store | Paper | v38 | Writers → readers (v38) |
|---|---|---|---|
| DT1 | psychic intensity (libido buffer) | "DT1 – Libido buffer" | F43 → F45, F56 |
| DT2 | repressed contents | "DT2 – Repressed content" | F06, F19 → F35, F54 |
| DT3 | neutralized psychic intensity | "DT3 – Psychich energy" [sic] | F56 → F07, F08, F20, F21, F23, F26, F29, F30, F51, F52, F53, F55, F61 |
| DT4 | pleasure | absent | paper: F56/F48 → F63 |

"Each module possesses a reserved area in the cyclic storage". Neutralized intensity is not lost over time and is redistributed after each cycle **[E]** (P:143–144/125–126).

### 3.2 Short-term memory and the environmental image

- F21 increments the STM time variable by 1 each cycle **[E]**.
- STM holds previous goals and actions **[E]** (DecisonMaking2.png, paper F29).
- An "Environmental Image" store feeds F51, F52 and F53 **[E]** (IMG:b/b5/DecisonMaking2.png).
- F46 keeps a "localization storage", part of the STM, which adds objects that are behind the agent **[E]** (P:138/120).

## 4. Long-term memory access API (wiki)

Source: W:Memory_access@483. The page has no images; its "Figure 1 10" is a thesis cross-reference **[E]**.

**Three layers [E]:**
- **Application layer.** Top-level modules call `itfModuleMemoryAccess`.
- **Service layer.** Search methods, manipulation, psychic spread activation.
- **Database layer.** Reached via `itfSearchSpaceAccess`.

**Psychic spread activation [E]:**
- Triggered in `clsModuleBaseKB`.
- `clsLongTermMemoryHandler` implements `itfModuleMemoryAccess`.
- `clsPsychicSpreadActivation.startSpreadActivation(input image clsThingPresentationMesh, psychic energy, list of already activated images)` is recursive.
- Direct associations: compare the image with all memory images; the match value (thesis §1.5.3) becomes the association weight, and the result is a mesh.
- Indirect associations: the mesh is loaded directly.
- Node class `clsPsychicSpreadActivationNode` (calculations in thesis §1.5.4) wraps each image. Non-activated nodes are removed.
- Recursion continues while the image's input psychic energy is > 0.
- The activation forms an extra layer over the memory search and is recomputed in every search cycle.

**Interface `itfModuleMemoryAccess` [E].** Signatures as printed (author tag dated 26.02.2013):

```java
<E> ArrayList<ArrayList<clsPair<Double, clsDataStructureContainer>>> searchEntity(eDataType poDataType, ArrayList<E> poPattern);
clsThingPresentationMesh searchExactEntityFromInternalAttributes(String poContent, String poShape, String poColor);
ArrayList<clsPair<Double, clsDataStructurePA>> searchMesh(clsDataStructurePA poPattern, eContentType poSearchContentType, double prThreshold, int pnLevel); // "Fill libido discharge and repressed content"
clsDataStructurePA searchCompleteMesh(clsDataStructurePA poInput, int pnLevel);
void executePsychicSpreadActivation(clsThingPresentationMesh poInput, double prPsychicEnergyIn);
clsAssociationWordPresentation getSecondaryDataStructure(clsPrimaryDataStructure poDataStructure, double prThreshold);
```

**Creation at start-up [E]** (W:Simulator_Composition@784). For an ARSIN agent, `clsSimplePropertyLoader` first creates the memory (`clsSearchSpaceManager` and `clsLongTermMemoryHandler`), then passes it to the decision unit. W:Eclipse_projects@783 adds that the memory instance lives in project ARSMemory, while the memory access interfaces are in DecisionUnits.

## 5. F56 Desexualization/Neutralization and DT3 (implementation description)

Sources: W:F56_–_Desexualization/Neutralization@780 (English section), IMG:e/e6/Desexualization.jpeg, P:143–144/125–126.

**Three steps [E]:**
1. Reduce some psychic intensity proportionally from every DM in the input list, according to a personality parameter.
2. Allocate the intensity via the buffer.
3. Read the intensity used in the last iteration and generate pleasure from it, which goes to the libido buffer (`DT1_LibidoBuffer`).

**DT3 store [E].** `DT3_PsychicIntensityStorage` holds (a) the intensity available at t and (b) the intensity used in t−1. Dependent modules (e.g. F7, F23) use different interfaces to reach it. Class `F56_Desexualization_Neutralization` holds a reference to DT3.

**Parameters (range 0..1) [E]:**
- `mrIntensityReductionRate`, `mrLibidoGenerationRate`;
- `mrIntensityReductionRateSexual` ("undefined" module) and `mrIntensityReductionRateSelfPreserv` ("defined"), both multiplied with QuotaAffect. "These two rates are different but equal" [sic].
- The parameter file uses the keys `F56.ENERGY_REDUCTION_RATE_SEXUAL` and `F56.ENERGY_REDUCTION_RATE_SELF_PRESERV` (W:Personality_Parameters@781).

**Methods [E]:**

| Wiki text | Image |
|---|---|
| `convertDriveTensionToFreePsychicIntensity()` | same |
| `divideFreePsychicIntensity()` | `divideIntensity()` (name differs) |
| — | `allocateIntensity()` (image only) |
| `checkConsumedIntensity()` | same |
| `generateLibido()` | same |

**Allocation algorithm [E].**
- More than 15 modules take part.
- DT3 estimates each module's demand from t−1…t−5.
- Priority sum = Σ module strength × intensity demand.
- Modules report their actual request at t, for division at t+1, together with the amount they used.
- F56 generates lust (pleasure) at t+1.

**Per-module attributes (image) [E].** Module Number, Module Strenght [sic], Psychic Intensity Request, Consumed Psychic Intensity.

**Paper example [E].** Adam transforms 80 % of sexual and 50 % of self-preservation drive intensity. Planning activity may change these ratios.

**Unknown [U].** The exact division formula: how the priority sum maps to allocations.

## 6. Drive buffers and satisfaction (wiki Drives)

Source: W:Drives@756 and its four images. All points **[E]** unless labelled.

**Sexual drives.**
- There is a buffer ("tank") for each drive component of each sexual drive.
- The libido stream, divided by personality parameters, is the inflow.
- Erogenous-zone signals lower the tank level, and the reduced amount accumulates as pleasure.
- Tank level = drive strength. The drive data structure is generated in F48.
- The hydraulic drawing `Sexual_Drives.png` shows three containers (Oral aggressiv, Oral libidinous, Anal aggressiv).

**Self-preservation drives.**
- Body sensor input feeds the buffers (e.g. blood sugar → stomach drive). Inflow = sensor input + personality parameters + erogenous-zone signals.
- Buffers (Self_preservation_drives.jpg): Stomach, Rectum and Stamina, each Aggressiv/Libidinous.

**Satisfaction.**
- Body feedback through internal sensors: eating changes blood sugar; erogenous zones respond.
- **Complex atomic actions.** The action executor stores the action as part of the agent's own entity. The vision sensor sees the agent's own body (the "self" object, `clsSelf` **[I]**) with the action attached. F45 uses this to satisfy the drive: memory search where drive aim = perceived action at the Self, plus the drive object.
- **Non-atomic actions** (e.g. "devide" [sic]). Satisfaction comes at the end of the act, in act analyses: a consequence codelet accesses the drive buffer. Drives are read from the act's intention, the satisfaction value comes from the ontology, and there is a "psychic satisfaction" value per drive.

## 7. Codelets

- Codelets have preconditions. Consequence codelets react to the results of act analyses **[E]** (W:Consequence_codelet@755).
- Observed runtime log (IMG:6/61/Git_repo_view.png) **[E]**: `clsCodeletHandler` executes action codelets, e.g. `clsAC_EXECUTE_EXTERNAL_ACTION`, with preconditions `IS_DRIVE_SOURCE`, `NEED_SEARCH_INFO`, `SET_FOCUS_MOVEMENT`, `SET_INTERNAL_INFO`, …
- The full codelet catalogue is unknown **[U]**.
