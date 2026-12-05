# Task: Scrolling, dropdowns and focus (026–034)

Status: pending

---

## Subtask 026 — Define explicit scroll-region state

Status: pending

- Note: at the user's request, the region does not replace the window and
  multiline input scrolls; moving them onto it is
  [Enhance scrolls](059-enhance-scrolls.md) (059–060).

- Depends on: 010.
- Scope: introduce a small reusable state with content extent, viewport,
  x/y offsets and active scrollbar capture.
- Accept: a region can exist inside or outside a window without global statics.
- Verify: instantiate two independent regions with different offsets.

## Subtask 027 — Implement vertical wheel scrolling and clamping

Status: pending

- Note: at the user's request, #49 makes the wheel scroll only the target
  window (the top one under the mouse), not a window covered by another
  one, also over its buttons (`tests/window_wheel_target.c`). Windows
  already clamp their offset to the content. Pending: the reusable region
  (026).

- Depends on: 026.
- Scope: calculate content/viewport limits, clamp y offset and consume wheel
  input only for the topmost eligible region.
- Accept: a short region does not scroll and long content reaches exact ends.
- Verify: test regions with content smaller, equal to and larger than viewport.

## Subtask 028 — Implement vertical scrollbar interaction

Status: pending

- Depends on: 027.
- Scope: derive thumb size/position, drag the thumb and support track clicks.
- Accept: minimum thumb size and offset conversion remain stable at extremes.
- Verify: drag slowly/quickly, resize viewport and click above/below the thumb.

## Subtask 029 — Add horizontal scrolling

Status: pending

- Depends on: 026, 028.
- Scope: mirror the vertical calculations and interaction on the x axis,
  keeping horizontal and vertical offsets independent.
- Accept: either or both bars can appear without obscuring content corners.
- Verify: exercise wide, tall and wide+tall content.

## Subtask 030 — Support nested scroll clipping and input

Status: pending

- Note: #49 adds `GUI_Temp.window_wheel_child`: a child of the window
  under the mouse that takes the wheel (today only a multiline input whose
  text is taller than it, see [024](024-multiline-wrap.md)) makes the
  window skip it, set before the window reads the wheel. Set it from the
  regions too. Pending: hand the wheel to the parent when the child is at
  its end (today the child keeps it).

- Depends on: 027, 029.
- Scope: intersect scissor rectangles and route wheel/drag input to the deepest
  hovered region that can move in the requested direction.
- Accept: an exhausted child may hand wheel input to its parent predictably.
- Verify: use an inner region at each edge of an outer scrolling window.

## Subtask 031 — Position dropdown overlays from their owner

Status: pending

The dropdown in tasks 031–033 is the existing `GUI_ButtonMenu` /
`GUI_ButtonMenuContents`; extend it rather than adding a new control.

- Depends on: 030.
- Scope: make `GUI_ButtonMenu` record its owner rectangle and place its
  overlay within the current GUI surface or window limits.
- Accept: it can flip above or shift horizontally when it would overflow.
- Verify: open controls near every viewport edge and inside scrolled content.

## Subtask 032 — Complete dropdown mouse behavior

Status: pending

- Depends on: 031.
- Scope: hover, select, close, outside-click and scrollbar behavior for long
  option lists while preserving the existing overlay callback style.
- Accept: the selected value changes once and the overlay closes consistently.
- Verify: select first/last items and click through overlapping windows.

## Subtask 033 — Add dropdown keyboard behavior

Status: pending

- Depends on: 032.
- Scope: open/focus with keyboard, move with arrows, accept with Enter and close
  with Escape while keeping the highlighted option visible.
- Accept: mouse and keyboard paths share one selected/highlighted state model.
- Verify: complete selection without using the mouse.

## Subtask 034 — Centralize focus and input routing

Status: pending

- Note: at the user's request, #49 routes the mouse by window in
  `GUI_CheckCollisionCursorControl`: a control outside the windows does not
  take it while a window is under the mouse, and a window's frame (title,
  panel) is drawn as its current window, so its buttons follow the rule of
  its contents: only on the target window, with hover once it has the
  focus (the focusing click presses them). Tests:
  `window_covers_controls.c`, `window_target_controls.c`,
  `window_workspace_controls.c`, `overlay_covers_controls.c`.

- Depends on: 025, 030, 033, 045.
- Scope: define precedence among overlay, active drag, focused control, selected
  tab content and focused window; clear invalid focus when owners disappear.
- Accept: only one eligible target handles a keyboard or pointer event.
- Verify: overlap windows, dropdowns, inputs and nested scroll regions.
