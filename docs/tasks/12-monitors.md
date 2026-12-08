# Task 12 — Multi-monitor and fullscreen

Status: pending

Added at the user's request: complete multi-monitor and fullscreen support,
as `simpler` does in its application (local checkout `~/source/simpler`:
`src/layout.h`, `src/layout.c`, `src/x11win.c`,
`docs/monitor-layouts.md`, `docs/workspace.md`). Today the GUI knows only its
raylib window: windows are clamped to `limits` (usually `GetScreenRect()`),
and `TrySetTargetMonitor` in `src/rayext/rayext.h` (unused) moves the raylib
window to a monitor.

`simpler` uses three coordinate spaces: *desktop* (the OS, can be negative),
*canvas* (the raylib window) and *normalized* (0..1 of a monitor region). Its
geometry code is pure (no raylib) and tested with synthetic monitor setups.

---

## Subtask 12-A — Monitor model and coordinate spaces

Status: pending

- Depends on: 04-E (maximize to the GUI limits).
- Scope: a pure module (no raylib) with the monitor list (stable id, name,
  desktop rectangle, connected, enabled), the desktop bounds, desktop ↔
  canvas ↔ normalized conversions and the monitor region under a point or a
  rectangle; plus a thin raylib adapter that fills it.
- Accept: negative coordinates, stacked monitors and a raylib window smaller
  than requested give correct regions; parts of the window outside every
  monitor are never a region.
- Verify: unit tests with synthetic setups, as in `simpler`.

## Subtask 12-B — Fullscreen on one monitor

Status: pending

- Depends on: 12-A.
- Scope: switch the application between windowed, borderless fullscreen and
  exclusive fullscreen on a chosen monitor, restoring the windowed geometry
  when leaving.
- Accept: the GUI limits follow the new size the same frame it is reported;
  windows stay inside them.
- Verify: toggle each mode on each monitor and back; windows keep their
  relative place.

## Subtask 12-C — One window over several monitors

Status: pending

- Depends on: 12-B.
- Scope: span the raylib window over the enabled monitors (desktop mode in
  `simpler`, `_NET_WM_FULLSCREEN_MONITORS` on X11), treat each monitor as a
  region: maximize, clamping and new windows use the region they are in, not
  the whole canvas.
- Accept: a window never straddles a gap between monitors after a move;
  maximize fills only its monitor.
- Verify: two and three monitor setups, including different sizes and a
  vertical stack.

## Subtask 12-D — React to monitor changes

Status: pending

- Depends on: 12-C.
- Scope: detect connected/disconnected monitors and resolution changes; match
  them to known ones (same name and geometry, then name, then geometry) and
  move windows of a missing monitor to a connected one.
- Accept: unplugging a monitor never leaves a window unreachable.
- Verify: tests with synthetic before/after monitor lists.
