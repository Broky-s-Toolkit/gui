# Task 13 — Keyboard and gamepad navigation

Status: pending (low priority, at the user's request)

Added at the user's request: dropdown keyboard behavior (old subtask 03-C)
and the navigation of the rest of the GUI with the keyboard or a gamepad.
Today the focus is only gained by clicking; the keyboard only edits the
focused input (task 02) and nothing reads a gamepad.

Tests drive the input through `tests/input.h`: the gamepad functions the GUI
starts calling (`IsGamepadAvailable`, `IsGamepadButtonPressed`, ...) must be
added to `WRAP` in `run/test-linux.sh` and to `tests/input.h`
(see `docs/testing.md`).

---

## Subtask 13-A — Map keyboard and gamepad to navigation actions

Status: pending

- Depends on: 05-A.
- Scope: one small set of actions (up, down, left, right, next, previous,
  accept, cancel) read once per frame from the keyboard (arrows, Tab,
  Shift+Tab, Enter, Escape) and the gamepad (d-pad, A, B, shoulders).
  Controls read the actions, not the keys, so both devices share one path.
- Accept: a key and its gamepad button give the same action in the same
  frame; a focused text input keeps the keys it edits with (arrows, Enter in
  multiline).
- Verify: script each action from the keyboard and from the gamepad.

## Subtask 13-B — Add dropdown keyboard and gamepad behavior

Status: pending

- Note: was 03-C.
- Depends on: 13-A.
- Scope: open the focused dropdown with accept, move the highlighted item with
  up/down, select with accept and close with cancel, keeping the highlighted
  item visible (with 12-A, if it is done).
- Accept: mouse, keyboard and gamepad share one selected/highlighted state
  model; the value changes once per selection.
- Verify: complete a selection without the mouse, from the keyboard and
  from the gamepad.

## Subtask 13-C — Move the focus between controls and windows

Status: pending

- Depends on: 13-A.
- Scope: next/previous move the focus through the controls of the focused
  window in drawing order, and directions to the nearest control that way;
  accept presses the focused button or toggles a check; a visible focus
  frame marks the focused control. Switching windows uses the focus and
  z-order rules of 05-A.
- Accept: every control of the smoke demo can be reached and used without
  the mouse; the focus never lands on a control covered by a window or an
  overlay.
- Verify: walk the smoke demo with the keyboard and with a gamepad.
