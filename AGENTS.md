# GnuSima — agent notes

GnuSima implements and improves SiMA (the psychoanalytic decision unit) and the ARSIN "ARSini World" simulator, in U++.

## Layering (OuluBSD)

- Layer 3 application. Depends on BazaarCore only (`Core`, `CtrlLib`, `PlotCtrl`, `Manager` where needed). No UppGeometry (world is 2D). Never depend on ai-upp.
- Build only with `uppbuilder`, from the BazaarCore assembly. Never modify upstream U++ (`~/upp`); thin patches belong in BazaarCore.
- Plans and task status live in Manager (`mgr`, goal `gnusima/implementation`), never in this repository.

## Spec

- `docs/reference/` is the specification (reverse-engineered from the archived wiki/paper; see `README.md` there for evidence labels).
- Use documented SiMA names exactly (F-numbers, `I<a>_<b>` interfaces, parameter keys, scenario keys). Mapping: `docs/reference/10-implementation-contract.md`.
- Algorithms the docs mark [U] (unknown) must be designed explicitly and written back into `docs/reference/`.
- `web/` is local-only source material: never edit or publish it.

## Packages

- `uppsrc/Sima/{Props,Data,Memory,Psy,World,Scenario,Inspect}` — libraries (headless, no Ctrl).
- `uppsrc/GnuSima` — GUI app. Mainconfigs `GUI` and `GUI TUI` use the same sources.
- `uppsrc/GnuSimaCli` — headless runner (tests, CI).

## Build

```sh
cd ~/OuluLinux/GnuSima
~/OuluBSD/UppBuilder/uppbuilder GnuSimaCli -a uppsrc --umk ~/upp/bin/umk -v
~/OuluBSD/UppBuilder/uppbuilder GnuSima -a uppsrc --umk ~/upp/bin/umk -v
```

Toolchain setup: `~/OuluBSD/UppBootstrap/bootstrap.sh` (provides `~/upp/bin/umk`), `~/OuluBSD/UppBuilder/bootstrap.sh`, then `uppbuilder --upstream ~/upp/uppsrc --apply-patches` in `~/OuluBSD/BazaarCore` (materializes `staged/uppsrc`). Upstream is pinned at `d9b637caac354abd19bdc089b5712fd70dc950f3` (`BazaarCore/upstream.lock`).

## Rules

- Keep `.upp` file lists grouped; deploy static files explicitly (copy recipes are not automatic).
- Module init via `INITBLOCK` where needed.
- Determinism: seeded RNG and fixed step; a headless run with the same seed must produce identical traces.
