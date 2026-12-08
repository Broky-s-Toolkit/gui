# Task 19 — Avoid redraws

Status: pending (low priority, at the user's request: not a bottleneck yet)

Added at the user's request: improve performance by not redrawing what did
not change. Today every frame clears `GUI_State.buffer` and the whole GUI
draws into it again (every window, control, text and overlay), then the
buffer is drawn on screen (`docs/integration.md`), at the application's frame
rate (60 FPS in the smoke demo), even when nothing moved.

In immediate mode the application's GUI code is also its logic (a control
returns its click while it draws), so a skipped frame must be one where no
input could have changed anything.

---

## Subtask 19-A — Measure the frame

Status: pending

- Depends on: none.
- Scope: count draw calls, text glyphs and time per frame for the GUI
  (debug readout in the smoke demo, behind a flag), to have a baseline and
  to check each later subtask.
- Accept: the counters cost nothing when the flag is off.
- Verify: record the smoke demo idle and while moving a window.

## Subtask 19-B — Know when a frame changed nothing

Status: pending

- Depends on: 19-A.
- Scope: the GUI reports whether the frame needs a redraw: input (mouse
  move, buttons, wheel, keys, characters), window actions, timed effects
  (caret blink, cursor trail), a screen resize, and changes the application
  marks itself (`GUI_RequestRedraw()`, name to confirm). It also reports when
  the next timed effect is due.
- Accept: an idle demo reports no redraw except at each caret blink; any
  input reports one.
- Verify: tests drive input and idle frames and check the report.

## Subtask 19-C — Keep the last frame when idle

Status: pending

- Depends on: 19-B.
- Scope: when a frame needs no redraw, the application skips the GUI pass
  and draws the previous buffer again; document the loop, optionally with
  raylib's event waiting (`EnableEventWaiting`) until the next timed effect.
- Accept: the idle smoke demo does not rebuild the buffer and uses little
  CPU; every interaction still draws on its first frame.
- Verify: 19-A counters idle and active; the existing tests pass unchanged.

## Subtask 19-D — Redraw only the windows that changed

Status: pending

- Depends on: 19-C.
- Scope: draw each window into its own cached texture and composite them in
  z-order, redrawing a window only when it or its input changed; the
  screen-level controls and overlays stay drawn every redraw.
- Accept: moving one window does not redraw the contents of the others; the
  composed image matches a full redraw.
- Verify: compare buffers with and without the cache after scripted
  interactions; 19-A counters while moving one of three windows.
