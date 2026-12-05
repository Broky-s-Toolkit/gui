# Task 001 — Foundation and extraction

Status: done (8/11 done, 3 not needed)

---

## Subtask 001-A — Record the current GUI behavior

Status: done (#11, [`docs/current-behavior.md`](../../current-behavior.md))

- Scope: document the current public calls, state ownership and frame order.
- Accept: the note distinguishes working behavior from missing behavior and
  links each claim to the relevant GUI header.
- Verify: review the note against the demo without changing runtime code.

## Subtask 001-B — Add a minimal standalone GUI smoke demo

Status: done (#1, `examples/smoke.c`)

- Depends on: 001-A.
- Scope: open raylib, create GUI state/setup/temp, draw one control and exit.
- Accept: the demo imports `gui.h` and no `src/game/` header.
- Verify: build and run it through a dedicated `run/` script.

## Subtask 001-C — Inventory non-raylib GUI dependencies

Status: done (#19, [`docs/dependencies.md`](../../dependencies.md))

- Depends on: 001-B.
- Scope: list every symbol and macro used by the GUI headers that comes from
  `global.h`, `rayext` or Broky game configuration.
- Accept: each dependency is classified as kept (`global.h`, `rayext`),
  public option or demo-only dependency.
- Verify: compare the inventory with compiler errors from an isolated include.

## Subtask 001-D — Keep the GUI helpers in `rayext`

Status: done (no PR; the GUI already built this way)

- Depends on: 001-C.
- Scope: keep `src/rayext/rayext.h` as the helper header the GUI uses. Do not
  copy, move, rename or remove helpers (unused ones included), so each helper
  keeps its history in that file.
- Accept: the GUI builds with raylib plus `src/global.h`, `src/rayext/rayext.h` and
  `3rd/stb_truetype.h` from this repository only.
- Verify: build and run the smoke example with the scripts in `run/`.

## Subtask 001-E — Make asset paths configurable

Status: not needed (#19; Broky's fixed `art/broky` paths stay)

- Depends on: 001-C.
- Scope: replace direct `BROKY_FNT_ROOT` and `BROKY_ICO_ROOT` use with setup
  options or documented compile-time defaults.
- Accept: existing Broky paths remain a compatible default for the old app.
- Verify: run the smoke demo with an alternate asset root.

## Subtask 001-F — Define texture and font ownership

Status: done (#24, docs only: the setup owns what it holds; see
[`docs/current-behavior.md`](../../current-behavior.md#state-ownership))

- Depends on: 001-E.
- Scope: make it explicit whether setup loads assets or accepts caller-owned
  assets; add the smallest API needed for both paths.
- Accept: ownership and lifetime are unambiguous and double-unload is avoided.
- Verify: exercise default-loaded and caller-supplied assets in the demo.

## Subtask 001-G — Add GUI resource cleanup

Status: done (#24, `GUI_UnloadSetup`, `GUI_UnloadState`, `tests/setup_unload.c`)

- Depends on: 001-F.
- Scope: unload render textures, GUI-owned textures and GUI-owned fonts.
- Accept: cleanup is safe after partial setup and does not unload caller-owned
  assets.
- Verify: close the demo under a graphics/resource diagnostic build.

## Subtask 001-H — Keep Broky art as the overridable default

Status: done (#24, #26: default art loaded and unloaded in
`tests/setup_unload.c`; replacing assets in
[`docs/integration.md`](../../integration.md#assets))

- Depends on: 001-F.
- Scope: Broky's art (icons, fonts and cursors, including Face, Dog and AGS)
  stays the default setup; callers can replace any of it through 001-E/006.
- Accept: the default setup loads Broky's art unchanged, and a caller can
  replace one icon and one cursor without editing the library.
- Verify: run the smoke example with the defaults and with replacements.

## Subtask 001-I — Make the standalone target C99

Status: not needed (#26)

- Depends on: 001-D, 001-H.
- Scope: compile the reusable library and the smoke example using
  `-std=c99`.
- Accept: no C11/C17 language feature remains in the reusable GUI path.
- Verify: the dedicated Linux script completes with pedantic warnings enabled.

## Subtask 001-J — Stabilize the single public entrypoint

Status: not needed (#26)

- Depends on: 001-I.
- Scope: keep `src/gui.h` as the only public include and mark the remaining headers
  as internal unity-build modules.
- Accept: a consumer includes one header and controls implementation emission
  with the established build convention.
- Verify: compile two small translation-unit arrangements to catch duplicates.

## Subtask 001-K — Document minimal integration

Status: done (#26, [`docs/integration.md`](../../integration.md))

- Depends on: 001-J.
- Scope: document required raylib version, include paths, implementation macro,
  setup/frame/cleanup order and asset configuration.
- Accept: the smoke demo can be recreated from the instructions alone.
- Verify: follow the instructions in a temporary empty sample directory.
