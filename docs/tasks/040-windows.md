# Task 040 — Window lifecycle

Status: pending

---

## Subtask 040-A — Add an options-based window constructor

Status: pending

- Depends on: 001-J. Can run in parallel with tasks 026 and 031.
- Scope: define defaults for ID, title, colors, icon, initial geometry and
  callback; keep `GUI_OpenWindow()` as a compatible wrapper.
- Accept: old callers compile unchanged and new callers can omit optional data.
- Verify: open equivalent windows through old and new APIs.

## Subtask 040-B — Focus an existing stable-ID window

Status: pending

- Depends on: 040-A.
- Scope: make open-by-ID return and raise/focus the existing window without
  resetting geometry or content state.
- Accept: duplicate IDs never create duplicate window slots.
- Verify: invoke open repeatedly from a menu after moving/resizing the window.

## Subtask 040-C — Make window lifecycle transitions explicit

Status: pending

- Note: at the user's request, `GUI_RemoveWindow` already clears the window
  action, z-order slot, target and forced z-index, and a window closed from
  its own panel does not run its contents (#37).

- Depends on: 040-B.
- Scope: represent open, normal, minimized, maximized and closed transitions
  with small named functions and documented invariants.
- Accept: close frees the slot and invalid focus/overlay references are cleared.
- Verify: trace every legal transition and reject invalid ones harmlessly.

## Subtask 040-D — Implement minimize and restore

Status: pending

- Depends on: 040-C.
- Scope: make the existing minimize icon interactive, skip minimized content
  callbacks and provide a small restore strip/menu.
- Accept: restoring returns the prior geometry and raises the window.
- Verify: minimize focused/background windows and restore them in another order.

## Subtask 040-E — Implement maximize and unmaximize

Status: pending

- Depends on: 040-C.
- Scope: maximize to the provided GUI limits, preserve floating geometry and
  restore it on unmaximize.
- Accept: resizing the application while maximized recomputes valid geometry.
- Verify: maximize, resize the app, unmaximize and compare restored bounds.

## Subtask 040-F — Harden window z-order and input handling

Status: pending

- Note: a window covered by another one already takes no pointer, control
  or wheel input (#49, see the note under
  [034](034-focus-routing.md)). Pending: minimized windows.

- Depends on: 040-D, 040-E.
- Scope: ensure raise, close, minimize, overlays and active drags update target
  and z-order consistently during the same frame.
- Accept: covered or minimized windows cannot consume pointer/control input.
- Verify: rapidly interact with three overlapping windows and overlays.
