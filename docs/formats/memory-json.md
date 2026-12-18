# Memory file format (JSON), version 1

Status: implemented in `uppsrc/Sima/Data` (`DataStructureStore::ToJson/FromJson`) and
`uppsrc/Sima/Memory` (`LongTermMemory::LoadFile/SaveFile`). Test:
`tests/SimaCheckData`, `tests/SimaCheckMemory`. Seed file: `config/memories/uc1-seed.json`.

This is a GnuSima format. Protégé files are not read (docs/reference/05, section 3:
the original memory format is unknown).

## Top level

```json
{ "nextId": 9, "items": [ ... ] }
```

- `nextId` (int): the next id to assign. On load it is raised to at least `max(id)+1`.
- `items` (array): data structures, one object each.

## Data structure

| field | type | used by | values |
|---|---|---|---|
| `id` | int | all | unique, >= 1 |
| `type` | string | all | `TP`, `TPM`, `DM`, `WP`, `WPM` |
| `content` | string | TP, TPM, WP, WPM | free text (`"CAKE"`, `"SCHNITZEL"`) |
| `qoa` | number | DM | 0..1 |
| `component` | string | DM | `UNDEFINED`, `AGGRESSIVE`, `LIBIDINOUS` |
| `partial` | string | DM | `UNDEFINED`, `ORAL`, `ANAL`, `GENITAL`, `PHALLIC` |
| `organ` | string | DM | `NONE`, `STOMACH`, `STAMINA`, `RECTUM`, `LIBIDO` |
| `orifice` | string | DM | `NONE`, `ORAL_MUCOSA`, `TRACHEA`, `RECTAL_MUCOSA` |
| `phantasy` | bool | all | PHANTASYFLAG |
| `associations` | array | all | see below |

Unused fields keep their default (`0`, `UNDEFINED`, `NONE`, `false`) and are still written.

## Association

| field | type | meaning |
|---|---|---|
| `target` | int | id of the associated structure (-1 = none) |
| `targetType` | string | type of the target, same values as `type` |
| `type` | string | relation: `IMAGE`, `NAME`, `DRIVE`, or a predicate such as `hasObject`, `isA`, `hasNext` |
| `identifier` | string | optional label (e.g. the image name) |
| `weight` | number | connection strength (default 1.0) |
| `directed` | bool | `true` for SP (secondary process) associations; `false` for PP (primary process) |

An undirected link (`directed: false`) is stored on both ends, so both structures list it.
Directed links are stored only on the source.

## Rules checked by `DataStructureStore::Validate()`

- a TPM has at least one association (paper: every TPM has >= 1 association);
- a DM has `qoa` in 0..1, a defined `component` and an `organ` other than `NONE`;
- every association with `target >= 0` points to an existing id.

## Versioning

`version` is not written yet. Version 1 is the format above. Adding a field requires
a default so that older files still load; removing or renaming a field requires a new version.
