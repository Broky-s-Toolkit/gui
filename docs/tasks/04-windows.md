# Task 04 — Window lifecycle

Status: in progress (1/6 done)

---

## Subtask 04-A — Add an options-based window constructor

Status: done (#54, `tests/window_open_options.c`)

- Done: `GUI_WindowOpt` (`__core.h`), `GUI_MakeWindowOpt(id, contents)` for
  the defaults and `GUI_OpenWindowOpt(opt)`, following
  `GUI_MakeBox`/`GUI_MakeBoxEx`. The initial `shape` applies only when the
  window is created; an id already open returns its window unchanged (raising
  it is 04-B). `GUI_OpenWindow` keeps its signature as a wrapper.

- Depends on: 01-J. Can run in parallel with tasks 09 and 03.
- Scope: define defaults for ID, title, colors, icon, initial geometry and
  callback; keep `GUI_OpenWindow()` as a compatible wrapper.
- Accept: old callers compile unchanged and new callers can omit optional data.
- Verify: open equivalent windows through old and new APIs.

## Subtask 04-B — Focus an existing stable-ID window

Status: pending

- Depends on: 04-A.
- Scope: make open-by-ID return and raise/focus the existing window without
  resetting geometry or content state.
- Accept: duplicate IDs never create duplicate window slots.
- Verify: invoke open repeatedly from a menu after moving/resizing the window.

## Subtask 04-C — Make window lifecycle transitions explicit

Status: pending

- Note: at the user's request, `GUI_RemoveWindow` already clears the window
  action, z-order slot, target and forced z-index, and a window closed from
  its own panel does not run its contents (#37).

- Depends on: 04-B.
- Scope: represent open, normal, minimized, maximized and closed transitions
  with small named functions and documented invariants.
- Accept: close frees the slot and invalid focus/overlay references are cleared.
- Verify: trace every legal transition and reject invalid ones harmlessly.

## Subtask 04-D — Implement minimize and restore

Status: pending

- Depends on: 04-C.
- Scope: make the existing minimize icon interactive, skip minimized content
  callbacks and provide a small restore strip/menu.
- Accept: restoring returns the prior geometry and raises the window.
- Verify: minimize focused/background windows and restore them in another order.

## Subtask 04-E — Implement maximize and unmaximize

Status: pending

- Depends on: 04-C.
- Scope: maximize to the provided GUI limits, preserve floating geometry and
  restore it on unmaximize.
- Accept: resizing the application while maximized recomputes valid geometry.
- Verify: maximize, resize the app, unmaximize and compare restored bounds.

## Subtask 04-F — Harden window z-order and input handling

Status: pending

- Note: a window covered by another one already takes no pointer, control
  or wheel input (#49, see the note under
  [05](05-focus-routing.md)). Pending: minimized windows.

- Depends on: 04-D, 04-E.
- Scope: ensure raise, close, minimize, overlays and active drags update target
  and z-order consistently during the same frame.
- Accept: covered or minimized windows cannot consume pointer/control input.
- Verify: rapidly interact with three overlapping windows and overlays.
