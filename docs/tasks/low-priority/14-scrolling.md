# Task 09 — Scrolling

Status: pending (low priority, at the user's request)

---

## Subtask 09-A — Define explicit scroll-region state

Status: pending

- Note: at the user's request, the region does not replace the window and
  multiline input scrolls; moving them onto it is
  task [11](11-enhance-scrolls.md).

- Depends on: 01-J.
- Scope: introduce a small reusable state with content extent, viewport,
  x/y offsets and active scrollbar capture.
- Accept: a region can exist inside or outside a window without global statics.
- Verify: instantiate two independent regions with different offsets.

## Subtask 09-B — Implement vertical wheel scrolling and clamping

Status: pending

- Note: at the user's request, #49 makes the wheel scroll only the target
  window (the top one under the mouse), not a window covered by another
  one, also over its buttons (`tests/window_wheel_target.c`). Windows
  already clamp their offset to the content. Pending: the reusable region
  (09-A).

- Depends on: 09-A.
- Scope: calculate content/viewport limits, clamp y offset and consume wheel
  input only for the topmost eligible region.
- Accept: a short region does not scroll and long content reaches exact ends.
- Verify: test regions with content smaller, equal to and larger than viewport.

## Subtask 09-C — Implement vertical scrollbar interaction

Status: pending

- Depends on: 09-B.
- Scope: derive thumb size/position, drag the thumb and support track clicks.
- Accept: minimum thumb size and offset conversion remain stable at extremes.
- Verify: drag slowly/quickly, resize viewport and click above/below the thumb.

## Subtask 09-D — Add horizontal scrolling

Status: pending

- Depends on: 09-A, 09-C.
- Scope: mirror the vertical calculations and interaction on the x axis,
  keeping horizontal and vertical offsets independent.
- Accept: either or both bars can appear without obscuring content corners.
- Verify: exercise wide, tall and wide+tall content.

## Subtask 09-E — Support nested scroll clipping and input

Status: pending

- Note: #49 adds `GUI_Temp.window_wheel_child`: a child of the window
  under the mouse that takes the wheel (today only a multiline input whose
  text is taller than it, see [10](10-multiline-wrap.md)) makes the
  window skip it, set before the window reads the wheel. Set it from the
  regions too. Pending: hand the wheel to the parent when the child is at
  its end (today the child keeps it).

- Depends on: 09-B, 09-D.
- Scope: intersect scissor rectangles and route wheel/drag input to the deepest
  hovered region that can move in the requested direction.
- Accept: an exhausted child may hand wheel input to its parent predictably.
- Verify: use an inner region at each edge of an outer scrolling window.
