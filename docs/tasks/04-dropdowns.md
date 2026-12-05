# Task 031 — Dropdowns

Status: pending

The dropdown is the existing `GUI_ButtonMenu` / `GUI_ButtonMenuContents`;
extend it rather than adding a new control.

---

## Subtask 031-A — Position dropdown overlays from their owner

Status: pending

- Depends on: 026-E.
- Scope: make `GUI_ButtonMenu` record its owner rectangle and place its
  overlay within the current GUI surface or window limits.
- Accept: it can flip above or shift horizontally when it would overflow.
- Verify: open controls near every viewport edge and inside scrolled content.

## Subtask 031-B — Complete dropdown mouse behavior

Status: pending

- Depends on: 031-A.
- Scope: hover, select, close, outside-click and scrollbar behavior for long
  option lists while preserving the existing overlay callback style.
- Accept: the selected value changes once and the overlay closes consistently.
- Verify: select first/last items and click through overlapping windows.

## Subtask 031-C — Add dropdown keyboard behavior

Status: pending

- Depends on: 031-B.
- Scope: open/focus with keyboard, move with arrows, accept with Enter and close
  with Escape while keeping the highlighted option visible.
- Accept: mouse and keyboard paths share one selected/highlighted state model.
- Verify: complete selection without using the mouse.
