# Task 07 — Docking

Status: pending

See [the docking reference from `simpler`](../references/simpler-docking.md)
before starting these tasks.

---

## Subtask 07-A — Define the docking data model

Status: pending

- Depends on: 04-F.
- Scope: create `src/_dock.h` types for floating entries, leaf/tab groups and a
  small binary split tree with stable window IDs.
- Accept: types contain no OS-window concepts and require no generic layout
  engine or per-frame allocation.
- Verify: construct and validate representative trees without rendering.

## Subtask 07-B — Add programmatic dock operations

Status: pending

- Depends on: 07-A.
- Scope: dock a window left/right/top/bottom/center, create/remove splits and
  normalize empty nodes.
- Accept: operations preserve every window exactly once.
- Verify: run sequences that remove first, middle and final leaf windows.

## Subtask 07-C — Calculate docked geometry and split resizing

Status: pending

- Depends on: 07-B.
- Scope: map the split tree into the available GUI rectangle and add draggable
  splitters with clamped minimum sizes.
- Accept: geometry has no gaps/overlaps beyond splitter pixels.
- Verify: resize each split orientation and then resize the application.

## Subtask 07-D — Draw docking previews

Status: pending

- Depends on: 07-C.
- Scope: derive left/right/top/bottom/center targets while a title bar is
  dragged and draw a clipped, themed preview overlay.
- Accept: preview drawing does not mutate the dock tree.
- Verify: hover every target over empty space and occupied leaves.

## Subtask 07-E — Commit drag-and-drop docking

Status: pending

- Depends on: 07-D.
- Scope: apply the selected preview target on release and cancel cleanly when
  released outside a valid target.
- Accept: focus and capture move to the newly docked window exactly once.
- Verify: dock floating windows into all five target positions.

## Subtask 07-F — Add dock tab groups

Status: pending

- Depends on: 06-A, 07-G.
- Scope: use immediate-mode tab visuals for windows sharing a center leaf and
  invoke contents only for the selected dock tab; dragging a dock tab out of
  its leaf undocks it through 07-G.
- Accept: close/minimize/reorder behavior updates the group without stale IDs.
- Verify: group at least three windows and switch/close the middle one.

## Subtask 07-G — Undock and restore floating geometry

Status: pending

- Depends on: 07-E. Does not wait for dock tab groups (07-F).
- Scope: undock a window by dragging its title out of its leaf and through an
  explicit `GUI_` call (not only by dragging), normalize the tree and restore
  its last valid floating rectangle.
- Accept: redocking does not overwrite the remembered floating geometry.
- Verify: float → dock → undock → dock in a different leaf → undock.

## Subtask 07-H — Reconcile docking focus, clipping and z-order

Status: pending

- Depends on: 04-F, 07-F.
- Scope: route input across floating/docked windows, splitters, dock tabs and
  overlays; clip each content callback to its dock leaf.
- Accept: floating z-order never changes dock-tree order and hidden dock tabs
  cannot receive input.
- Verify: overlap floating windows above multiple dock leaves and open menus.

## Subtask 07-I — Save and restore layouts

Status: pending

- Depends on: 07-H.
- Reference: the `.ini` workspace format in `simpler`
  (see [the simpler reference](../references/simpler-docking.md)).
- Scope: serialize versioned split ratios, stable IDs, tab selection, lifecycle
  state and floating/previous geometry; validate before applying loaded data.
- Accept: unknown/missing IDs degrade to a usable normalized layout.
- Verify: round-trip a mixed layout and load malformed/older-version samples.
- Note: at the user's request, task
  [13](13-workspace-persistence.md) builds the rest of the workspace (windows,
  monitors, theme) on this format.
