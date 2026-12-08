# Task 03 — Dropdowns

Status: done

The dropdown is the existing `GUI_ButtonMenu` / `GUI_ButtonMenuContents`;
extend it rather than adding a new control.

---

## Subtask 03-A — Position dropdown overlays from their owner

Status: done (#52, `tests/dropdown_placement.c`; bottom-edge and top-edge
dropdowns in `examples/smoke.c`)

- Done: `GUI_ButtonMenu` records the button (`GUI_Overlay.owner_shape`) and
  `GUI_ButtonMenuContents` moves the list by `GUI_OverlayFitOffset`. The
  limits are the screen, not the window: the overlay is drawn over every
  window and could already leave it. When the list fits neither below nor
  above, it stays below. `GUI_OverlaySetDrawCall` clears `owner_shape`, so an
  overlay that replaces an open menu without `GUI_ButtonMenu` has no owner.
  No API change.

- Depends on: 02 (done). Does not wait for scrolling (09, low priority):
  scrolled content means the window scroll that exists today.
- Scope: make `GUI_ButtonMenu` record its owner rectangle and place its
  overlay within the current GUI surface or window limits.
- Accept: it can flip above or shift horizontally when it would overflow.
- Verify: open controls near every viewport edge and inside scrolled content.

## Subtask 03-B — Complete dropdown mouse behavior

Status: done (#53, `tests/dropdown_select_first_last.c`,
`tests/dropdown_over_window.c`, `tests/dropdown_outside_click.c`)

- Done: the mouse behavior already shipped; this subtask adds its tests, no
  code change. Each item is a `GUI_Button` (hover); a click on an item
  changes the value once and closes the list, also over a window, whose
  controls under the list are not pressed nor moved
  (`overlay_covers_controls.c`, `dropdown_over_window.c`). A click outside
  closes the list without changing the value and, at the user's request,
  also reaches the control under the mouse (it is pressed by that click).
  The wheel closes the list.
- Moved out at the user's request: the scrollbar for long option lists is
  task [12](../low-priority/12-dropdown-scroll.md), after the reusable scroll
  region (09). Until then a list taller than the room above and below its
  button stays below and leaves the screen.

- Depends on: 03-A.
- Scope: hover, select, close, outside-click and scrollbar behavior for long
  option lists while preserving the existing overlay callback style.
- Accept: the selected value changes once and the overlay closes consistently.
- Verify: select first/last items and click through overlapping windows.

## Subtask 03-C — Add dropdown keyboard behavior

Status: not needed (#53, moved at the user's request to the low priority
task [13](../low-priority/13-keyboard-gamepad.md), subtask 13-B, with the
keyboard and gamepad navigation of the rest of the GUI)

- Depends on: 03-B.
- Scope: open/focus with keyboard, move with arrows, accept with Enter and close
  with Escape while keeping the highlighted option visible.
- Accept: mouse and keyboard paths share one selected/highlighted state model.
- Verify: complete selection without using the mouse.
