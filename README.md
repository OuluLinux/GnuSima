# GnuSima

GnuSima implements and improves **SiMA** (Simulation of the Mental Apparatus & Applications, formerly ARS): a psychoanalytic decision unit for autonomous agents, and the **ARSIN / "ARSini World"** simulator it runs in. Written in [U++](https://www.ultimatepp.org/) on the OuluBSD stack.

Status: toolchain and repository skeleton. No simulation yet.

## Documentation

- [`docs/reference/`](docs/reference/README.md) — reference documentation reconstructed from the archived SiMA wiki, ARS pages and the 2015 paper: architecture, module catalogue, data structures, paper theory, simulator platform, GUI replica guide, implementation contract, evidence gaps.
- [`AGENTS.md`](AGENTS.md) — build commands, layering and rules for contributors and agents.

## Build

Requires the OuluBSD toolchain (UppBootstrap, UppBuilder, BazaarCore). See `AGENTS.md`.

```sh
~/OuluBSD/UppBuilder/uppbuilder GnuSimaCli -a uppsrc --umk ~/upp/bin/umk -v
~/OuluBSD/UppBuilder/uppbuilder GnuSima -a uppsrc --umk ~/upp/bin/umk -v      # GUI
~/OuluBSD/UppBuilder/uppbuilder GnuSima -a uppsrc --umk ~/upp/bin/umk --mainconf TUI -v   # terminal
```

## Licence

See `LICENSE`.
