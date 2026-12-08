# Task 05 — Focus and input routing

Status: pending

---

## Subtask 05-A — Centralize focus and input routing

Status: pending

- Note: at the user's request, #49 routes the mouse by window in
  `GUI_CheckCollisionCursorControl`: a control outside the windows does not
  take it while a window is under the mouse, and a window's frame (title,
  panel) is drawn as its current window, so its buttons follow the rule of
  its contents: only on the target window, with hover once it has the
  focus (the focusing click presses them). Tests:
  `window_covers_controls.c`, `window_target_controls.c`,
  `window_workspace_controls.c`, `overlay_covers_controls.c`.

- Depends on: 03-B, 04-F. Does not wait for scrolling (09), multiline
  wrapping (10) nor keyboard and gamepad navigation (13), all low priority.
- Scope: define precedence among overlay, active drag, focused control, selected
  tab content and focused window; clear invalid focus when owners disappear.
- Accept: only one eligible target handles a keyboard or pointer event.
- Verify: overlap windows, dropdowns, inputs and nested scroll regions.
