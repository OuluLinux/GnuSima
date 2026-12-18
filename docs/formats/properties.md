# Properties files

Status: implemented in `uppsrc/Sima/Props` (`Properties`, `PersonalityParameters`).
Test: `tests/SimaCheckProps`.

Used for scenario files, personality parameter files and body parameter files
(docs/reference/07-simulator-platform.md, sections 3.2 and 5.2).

## Syntax (Java `.properties` style)

- one entry per line: `key=value` or `key:value`; the first unescaped `=`, `:` or blank separates them;
- `#` or `!` starts a comment line;
- escapes: `\t \n \r \f \\ \uXXXX` and `\` before any other character gives that character;
- a line ending in an odd number of `\` continues on the next line (leading blanks of the continuation are dropped);
- a repeated key replaces its earlier value;
- on save, entries are written in their original order.

## Personality parameters

Keys `F<digits>.<NAME>.value` and `F<digits>.<NAME>.description`. `<NAME>` is
uppercase letters, digits and `_`. A description without a value is ignored.

```
F07.SUPER_EGO_STRENGTH.value=0.5
F07.SUPER_EGO_STRENGTH.description=strength of the super-ego
```

Scenario files merge over the defaults: `Properties::Merge` lets the scenario's entries win.
