# Broky GUI

Broky GUI is an immediate-mode C99 interface library built on raylib. This
repository was extracted from Broky without rewriting its ancestry, so the
original project history remains available through normal `git log` and
`git log --follow` queries.

The library is header-only from a consumer's point of view: include `gui.h`
everywhere and define `GUI_IMPLEMENTATION` in one translation unit. It can run
without Broky assets and can optionally load the legacy font and icon layout
through `GUI_AssetPaths`.

See [integration](docs/integration.md), [current behavior](docs/behavior.md),
and the [ordered backlog](docs/tasks/README.md).

```bash
sh run/build-linux.sh
sh run/run-linux.sh
```
