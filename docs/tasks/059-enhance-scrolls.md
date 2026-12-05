# Task 059 — Enhance scrolls

Status: pending (low priority: internal cleanup)

Added at the user's request, out of the scrolling task (026): the
reusable scroll region (`GUI_ScrollRegion`, 026-A) lands next to the two
scrolls that already exist, without touching them. Until these subtasks,
three implementations draw their own scrollbar:

- windows: `GUI_Window.scroll_offset` and `content_height`, wheel in
  `GUI_AfterWindowContents`, scrollbar in `GUI_DrawWindow`;
- the multiline input: `GUI_FocusStatus.scroll_x/scroll_y`, moved by the
  caret and the wheel (`GUI_InputScrollY`), scrollbar in `GUI_DrawInput`;
- scroll regions (task 026).

---

## Subtask 059-A — Scroll windows through the scroll region

Status: pending

- Depends on: 026-E.
- Scope: make the window wheel, clamping and scrollbar (drawing and drag)
  use the scroll region functions instead of their own code. Keep
  `GUI_Window.scroll_offset` and `content_height` working for existing
  callers.
- Accept: a window scrolls exactly as before, and its scrollbar gains the
  region's drag and track clicks (026-C).
- Verify: the window scroll tests (`window_wheel_target.c`,
  `window_workspace_controls.c`, `input_multiline_wheel.c`) pass
  unchanged; drag a window scrollbar.

## Subtask 059-B — Share the scrollbar with the multiline input

Status: pending

- Depends on: 059-A.
- Scope: draw the multiline input scrollbar with the region's scrollbar
  code. Its offset stays in `GUI_FocusStatus`, moved by the caret.
- Accept: one scrollbar drawing for windows, regions and the input.
- Verify: the multiline scroll tests pass unchanged; the scrollbar looks
  the same in the three places.
