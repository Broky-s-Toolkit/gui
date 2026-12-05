# Task: Window lifecycle and docking (040–054)

Status: pending

See [the docking reference from `simpler`](../references/simpler-docking.md)
before starting these tasks.

---

## Subtask 040 — Add an options-based window constructor

Status: pending

- Depends on: 010. Can run in parallel with text editing (012–025) and
  scrolling (026–033).
- Scope: define defaults for ID, title, colors, icon, initial geometry and
  callback; keep `GUI_OpenWindow()` as a compatible wrapper.
- Accept: old callers compile unchanged and new callers can omit optional data.
- Verify: open equivalent windows through old and new APIs.

## Subtask 041 — Focus an existing stable-ID window

Status: pending

- Depends on: 040.
- Scope: make open-by-ID return and raise/focus the existing window without
  resetting geometry or content state.
- Accept: duplicate IDs never create duplicate window slots.
- Verify: invoke open repeatedly from a menu after moving/resizing the window.

## Subtask 042 — Make window lifecycle transitions explicit

Status: pending

- Note: at the user's request, `GUI_RemoveWindow` already clears the window
  action, z-order slot, target and forced z-index, and a window closed from
  its own panel does not run its contents (#37).

- Depends on: 041.
- Scope: represent open, normal, minimized, maximized and closed transitions
  with small named functions and documented invariants.
- Accept: close frees the slot and invalid focus/overlay references are cleared.
- Verify: trace every legal transition and reject invalid ones harmlessly.

## Subtask 043 — Implement minimize and restore

Status: pending

- Depends on: 042.
- Scope: make the existing minimize icon interactive, skip minimized content
  callbacks and provide a small restore strip/menu.
- Accept: restoring returns the prior geometry and raises the window.
- Verify: minimize focused/background windows and restore them in another order.

## Subtask 044 — Implement maximize and unmaximize

Status: pending

- Depends on: 042.
- Scope: maximize to the provided GUI limits, preserve floating geometry and
  restore it on unmaximize.
- Accept: resizing the application while maximized recomputes valid geometry.
- Verify: maximize, resize the app, unmaximize and compare restored bounds.

## Subtask 045 — Harden window z-order and input handling

Status: pending

- Note: a window covered by another one already takes no pointer, control
  or wheel input (#49, see the note under
  [034](026-scrolling-dropdowns-focus.md)). Pending: minimized windows.

- Depends on: 043, 044.
- Scope: ensure raise, close, minimize, overlays and active drags update target
  and z-order consistently during the same frame.
- Accept: covered or minimized windows cannot consume pointer/control input.
- Verify: rapidly interact with three overlapping windows and overlays.

## Subtask 046 — Define the docking data model

Status: pending

- Depends on: 045.
- Scope: create `src/_dock.h` types for floating entries, leaf/tab groups and a
  small binary split tree with stable window IDs.
- Accept: types contain no OS-window concepts and require no generic layout
  engine or per-frame allocation.
- Verify: construct and validate representative trees without rendering.

## Subtask 047 — Add programmatic dock operations

Status: pending

- Depends on: 046.
- Scope: dock a window left/right/top/bottom/center, create/remove splits and
  normalize empty nodes.
- Accept: operations preserve every window exactly once.
- Verify: run sequences that remove first, middle and final leaf windows.

## Subtask 048 — Calculate docked geometry and split resizing

Status: pending

- Depends on: 047.
- Scope: map the split tree into the available GUI rectangle and add draggable
  splitters with clamped minimum sizes.
- Accept: geometry has no gaps/overlaps beyond splitter pixels.
- Verify: resize each split orientation and then resize the application.

## Subtask 049 — Draw docking previews

Status: pending

- Depends on: 048.
- Scope: derive left/right/top/bottom/center targets while a title bar is
  dragged and draw a clipped, themed preview overlay.
- Accept: preview drawing does not mutate the dock tree.
- Verify: hover every target over empty space and occupied leaves.

## Subtask 050 — Commit drag-and-drop docking

Status: pending

- Depends on: 049.
- Scope: apply the selected preview target on release and cancel cleanly when
  released outside a valid target.
- Accept: focus and capture move to the newly docked window exactly once.
- Verify: dock floating windows into all five target positions.

## Subtask 051 — Add dock tab groups

Status: pending

- Depends on: 035, 052.
- Scope: use immediate-mode tab visuals for windows sharing a center leaf and
  invoke contents only for the selected dock tab; dragging a dock tab out of
  its leaf undocks it through 052.
- Accept: close/minimize/reorder behavior updates the group without stale IDs.
- Verify: group at least three windows and switch/close the middle one.

## Subtask 052 — Undock and restore floating geometry

Status: pending

- Depends on: 050. Does not wait for dock tab groups (051).
- Scope: undock a window by dragging its title out of its leaf and through an
  explicit `GUI_` call (not only by dragging), normalize the tree and restore
  its last valid floating rectangle.
- Accept: redocking does not overwrite the remembered floating geometry.
- Verify: float → dock → undock → dock in a different leaf → undock.

## Subtask 053 — Reconcile docking focus, clipping and z-order

Status: pending

- Depends on: 045, 051.
- Scope: route input across floating/docked windows, splitters, dock tabs and
  overlays; clip each content callback to its dock leaf.
- Accept: floating z-order never changes dock-tree order and hidden dock tabs
  cannot receive input.
- Verify: overlap floating windows above multiple dock leaves and open menus.

## Subtask 054 — Save and restore layouts

Status: pending

- Depends on: 053.
- Reference: the `.ini` workspace format in `simpler`
  (see [the simpler reference](../references/simpler-docking.md)).
- Scope: serialize versioned split ratios, stable IDs, tab selection, lifecycle
  state and floating/previous geometry; validate before applying loaded data.
- Accept: unknown/missing IDs degrade to a usable normalized layout.
- Verify: round-trip a mixed layout and load malformed/older-version samples.
