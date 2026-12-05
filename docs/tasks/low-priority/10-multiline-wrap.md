# Task 024 — Multiline wrapping

Status: pending (low priority, at the user's request)

Split from [Text editing](done/012-text-editing.md) at the user's request:
what is left of the multiline input is wrapping long lines by the available
width, and moving over the wrapped lines. Everything else these subtasks
asked for already ships for explicit lines (#43–#47); see the notes.

---

## Subtask 024-A — Add multiline layout and wrapping

Status: pending

- Note: #43 (at the user's request, with 012-N) draws and hit tests by
  explicit line: a click or drag lands on the line under the mouse
  (`GUI_InputLineAt`). Pending: wrapping by the available width.

- Depends on: 012-N.
- Scope: calculate visual lines from newlines and available width, with a
  simple deterministic wrap rule and no retained document tree.
- Accept: drawing and hit testing use the same line boundaries.
- Verify: resize the editor and compare caret/selection with wrapped glyphs.

## Subtask 024-B — Add vertical navigation and selection

Status: pending

- Note: #43 (at the user's request, with 012-N) ships Up/Down and
  PageUp/PageDown keeping the x where the vertical move started
  (`GUI_FocusStatus.multi_goal_x`), Home/End per line (Ctrl+Home/End for the whole
  text) and their Shift variants (`tests/input_multiline_navigation.c`).
  Pending: the same moves over wrapped lines (024-A).
- Note: the vertical scroll that keeps the caret visible ships in #44
  (`GUI_FocusStatus.scroll_y`, `GUI_InputScrollY`,
  `tests/input_multiline_scroll.c`).
- Note: at the user's request, #45 adds a scrollbar drawn
  like the windows' and mouse wheel scrolling to a multiline input whose text
  is taller than it; the window that holds it skips the wheel meanwhile
  (`GUI_Temp.window_wheel_child`, `tests/input_multiline_wheel.c`). Without
  focus, the wheel over it gives it the focus (#49). General scroll
  regions are task 026.
- Note: in a multiline input the horizontal scroll stops at the end of the
  widest line (not of the last one) and leaves out the scrollbar (#47,
  `GUI_InputScrollbarW`, `tests/input_multiline_both.c`).

- Depends on: 024-A.
- Scope: implement Up/Down with a preferred x position, multiline Home/End,
  Shift variants and vertical caret visibility.
- Accept: navigation crosses wrapped and explicit lines without corrupting
  UTF-8 state.
- Verify: exercise short/long lines, blank lines and selections across lines.
