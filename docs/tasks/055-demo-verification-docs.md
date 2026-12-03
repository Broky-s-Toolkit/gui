# Task: Demo, verification and documentation (055–058)

Status: pending

---

## Subtask 055 — Expand the standalone controls demo

Status: pending

- Depends on: 025, 030, 033, 039.
- Scope: demonstrate selection/clipboard, multiline wrapping/navigation, nested
  scrolling, dropdowns, tabs and the contextual mouse cursors (default, text,
  resize) with visible state readouts.
- Accept: each feature can be exercised without game modules, using Broky's
  default art.
- Verify: follow a short manual interaction checklist included with the demo.

## Subtask 056 — Expand the standalone window demo

Status: pending

- Depends on: 054, 055.
- Scope: demonstrate several floating windows, minimize/restore, maximize,
  docking/undocking and layout save/restore.
- Accept: switching tabs or docking cannot corrupt control contents/state.
- Verify: restart the demo and restore the previously saved mixed layout.

## Subtask 057 — Add the overlap and focus verification matrix

Status: pending

- Depends on: 056.
- Scope: record reproducible mouse/keyboard checks for windows, tabs, controls,
  overlays and nested scroll regions in overlapping combinations, including
  the expected mouse cursor for each case.
- Accept: every input event has one expected owner and an observable result.
- Verify: execute the matrix on Linux and record any platform-specific gaps.

## Subtask 058 — Update public and technical documentation

Status: pending

- Depends on: 011, 057.
- Scope: update README integration, public API examples, ownership/lifetime,
  focus precedence, docking model and layout format/versioning.
- Accept: docs clearly separate reusable library code from demo/application
  code and retain the Broky programming philosophy.
- Verify: all referenced paths, scripts and function names exist.
