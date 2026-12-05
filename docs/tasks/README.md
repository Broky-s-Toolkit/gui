# Broky GUI backlog

This directory turns the extraction brief into small, ordered changes. The
tasks are intentionally implementation-ready, but none of them is an
authorization to redesign the library.

## Format

Each file is a **Task** with one number, its priority: the file name starts
with it, so the files list in the order to work on them. A Task is made of
**Subtasks** named by that number and a letter: `03-A`, `03-B`, ... Both
start with a `Status:` line:

```md
# Task 01 — Foundation and extraction

Status: in progress (3/11 done)

---

## Subtask 01-C — Inventory non-raylib GUI dependencies

Status: pending

- Depends on: 01-B.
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
- Low priority tasks live in `low-priority/`, numbered after the others. A new
  task takes the number of its place in the priority list; renumbering the
  ones after it is a pure `git mv` commit followed by the text changes.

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

In order of priority (the task number):

- [01 — Foundation and extraction](done/01-foundation-and-extraction.md) (done)
- [02 — Text editing](done/02-text-editing.md) (done)
- [03 — Scrolling](03-scrolling.md): scroll regions, wheel, scrollbar drag,
  horizontal and nested scrolling.
- [04 — Dropdowns](04-dropdowns.md): placement, mouse and keyboard of
  `GUI_ButtonMenu`.
- [05 — Window lifecycle](05-windows.md): window options, minimize, maximize,
  z-order. Can run in parallel with 03 and 04.
- [06 — Focus and input routing](06-focus-routing.md): after 03, 04 and 05.
- [07 — Immediate-mode tabs](07-tabs.md): after 06.
- [08 — Docking](08-docking.md): after 05; dock tab groups (08-F) also need
  tabs (07).
- [09 — Demo, verification and documentation](09-demo-verification-docs.md)

Low priority (`low-priority/`: technical or optional; no other task waits for
them):

- [10 — Multiline wrapping](low-priority/10-multiline-wrap.md), at the user's
  request.
- [11 — Enhance scrolls](low-priority/11-enhance-scrolls.md): move the window
  and multiline input scrolls onto the scroll region of 03.
- 07-E — Tab icon animation (optional), inside task 07.

The "Depends on" lines of each subtask decide what can start. Later tasks
assume the APIs accepted in earlier reviews.

## Old numbers

Pull requests up to #50, commits and some test comments use older numbers.
Pull requests before #50 number every subtask on its own (`027`, `045`...):
that subtask is the one in the task with the highest old number not above it,
in the same order (027 is the second subtask of old task 026, so 03-B; 014a
and 014b are 02-D and 02-E). Old task numbers:

| Old | 001 | 012 | 024 | 026 | 031 | 034 | 035 | 040 | 046 | 055 | 059 |
|-----|-----|-----|-----|-----|-----|-----|-----|-----|-----|-----|-----|
| New | 01  | 02  | 10  | 03  | 04  | 06  | 07  | 05  | 08  | 09  | 11  |
