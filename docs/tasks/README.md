# Broky GUI backlog

This directory turns the extraction brief into small, ordered changes. The
tasks are intentionally implementation-ready, but none of them is an
authorization to redesign the library.

## Format

Each file is a **Task** (a milestone) made of numbered **Subtasks**. Both
start with a `Status:` line:

```md
# Task: Foundation and extraction (001–011)

Status: in progress (3/11 done)

---

## Subtask 003 — Inventory non-raylib GUI dependencies

Status: pending

- Depends on: 002.
- Scope: ...
- Accept: ...
- Verify: ...
```

- Subtask status: `pending`, `in progress (#PR)`, `done (#PR, evidence)` or
  `not needed (#PR, reason)`.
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

## Ordered tasks

1. [Foundation and extraction](done/001-foundation-and-extraction.md) (done) — subtasks 001–011
2. [Text editing](done/012-text-editing.md) (done) — subtasks 012–023
3. [Multiline wrapping](024-multiline-wrap.md) — subtasks 024–025
4. [Scrolling, dropdowns and focus](026-scrolling-dropdowns-focus.md) — subtasks 026–034
5. [Immediate-mode tabs](035-tabs.md) — subtasks 035–039
6. [Window lifecycle and docking](040-windows-and-docking.md) — subtasks 040–054
7. [Demo, verification and documentation](055-demo-verification-docs.md) — subtasks 055–058
8. [Enhance scrolls](059-enhance-scrolls.md) — subtasks 059–060 (added later;
   can start after 030)

Work in numerical order unless a task explicitly says it can be done in
parallel. Later task files assume the APIs accepted in earlier reviews.

The "Depends on" lines decide what can start. After foundation (001–011),
three tracks can advance in parallel and meet at 034 (focus and input routing):

- text editing: 012–023 (012 can start after 002), then multiline
  wrapping: 024–025;
- scrolling and dropdowns: 026–033, then enhance scrolls: 059–060;
- windows: 040–045 (040 starts after 010).

Tabs (035–039) follow 034; docking (046–054) follows 045, and dock tab groups
(051) also need tabs (035). Undocking (052) comes before dock tab groups.
