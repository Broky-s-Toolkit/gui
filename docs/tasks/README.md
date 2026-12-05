# Broky GUI backlog

This directory turns the extraction brief into small, ordered changes. The
tasks are intentionally implementation-ready, but none of them is an
authorization to redesign the library.

## Format

Each file is a **Task** with one number (its file name starts with it),
made of **Subtasks** named by that number and a letter: `026-A`, `026-B`,
... Both start with a `Status:` line:

```md
# Task 001 — Foundation and extraction

Status: in progress (3/11 done)

---

## Subtask 001-C — Inventory non-raylib GUI dependencies

Status: pending

- Depends on: 001-B.
- Scope: ...
- Accept: ...
- Verify: ...
```

- Subtask status: `pending`, `in progress (#PR)`, `done (#PR, evidence)` or
  `not needed (#PR, reason)`. A low priority task or subtask says so and
  why: `pending (low priority, ...)`.
- Task status: `pending`, `in progress (n/total done)` or `done`. Update it
  with every subtask status change.
- When every subtask of a Task is done or not needed, move its file to `done/` with a pure
  `git mv` commit (see `AGENTS.md`) and update the links below.

## Baseline

The repository starts from Broky commit `75258da` and preserves its history.
The current GUI already provides:

- the `GUI_` API and `GUI_MakeStateDefault()` / `GUI_SetContext()` model;
- unity-build headers in `src/`;
- grid layout, overlays and themed controls;
- floating windows with move, resize, close, focus and z-order;
- basic wheel scrolling and a drawn vertical scrollbar;
- single-line ASCII input with a caret, Backspace, Delete, Home and End;
- contextual mouse cursors (see [`docs/cursors.md`](../cursors.md));
- a standalone smoke example (`examples/smoke.c`).

The current implementation does not yet provide persistent per-control text
state, UTF-8 editing, selection, clipboard operations, multiline editing,
general nested scroll regions, tabs, minimize/maximize, docking, layout
persistence. Asset paths are fixed to Broky's `art/broky` layout
(`global.h`), which stays the default art.

## Review rules

Every subtask is one reviewable change:

- Preserve public APIs unless the task explicitly introduces an additive API.
- Each pull request changes at most 200 lines of code; tests and docs do not
  count (see `AGENTS.md`). Split the task into several pull requests before
  coding if it is likely to exceed that.
- Do not combine cleanup, renaming or formatting with feature work.
- Keep C99, `GUI_` naming, explicit state and unity-build compatibility.
- Build with the scripts in `run/`; add focused demo coverage when requested.
- A task is complete only when its acceptance and verification bullets pass.

## Tasks

In order of priority:

1. [001 — Foundation and extraction](done/001-foundation-and-extraction.md) (done)
2. [012 — Text editing](done/012-text-editing.md) (done)
3. [026 — Scrolling](026-scrolling.md): scroll regions, wheel, scrollbar drag,
   horizontal and nested scrolling.
4. [031 — Dropdowns](031-dropdowns.md): placement, mouse and keyboard of
   `GUI_ButtonMenu`.
5. [040 — Window lifecycle](040-windows.md): window options, minimize,
   maximize, z-order. Can run in parallel with 026 and 031.
6. [034 — Focus and input routing](034-focus-routing.md): after 026, 031 and
   040.
7. [035 — Immediate-mode tabs](035-tabs.md): after 034.
8. [046 — Docking](046-docking.md): after 040; dock tab groups (046-F) also
   need tabs (035).
9. [055 — Demo, verification and documentation](055-demo-verification-docs.md)

Low priority (technical or optional; no other task waits for them):

- [024 — Multiline wrapping](024-multiline-wrap.md), at the user's request.
- [059 — Enhance scrolls](059-enhance-scrolls.md): move the window and
  multiline input scrolls onto the scroll region of 026.
- 035-E — Tab icon animation (optional).

The "Depends on" lines of each subtask decide what can start. Later tasks
assume the APIs accepted in earlier reviews.

Pull requests up to #50 name subtasks by the old numbers (`027`, `045`...):
the old subtask `NNN` is the one in the task with the highest number not
above `NNN`, in the same order (for example, 027 is 026-B and 045 is 040-F;
014a and 014b are 012-D and 012-E).
