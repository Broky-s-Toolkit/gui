# Task: Text editing (012–025)

Status: in progress (14/16 done)

---

## Subtask 012 — Introduce explicit text editing state

Status: done (#14, `GUI_Temp.focus_status`, `tests/input_contexts.c`)

- Depends on: 002. Can run in parallel with 003–011.
- Scope: move the function-static variables of `GUI_Input()`
  (`last_control_focus_ptr`, `blink_timer`, `blink_state`, `blink_cursor`,
  `_controls.h`) into an explicit state, next to `control_focus_ptr` in
  `GUI_Temp`. Do not delete or rename anything else.
- Why: selection (017) and horizontal scrolling (022) need more per-editor
  data (anchor, x offset), which cannot be kept in more statics. Today the
  statics are harmless because only one input has focus, but they are shared
  by every GUI context: with two contexts (`GUI_SetContext()` switching between
  two `GUI_State`/`GUI_Temp` sets in one frame) each can have a focused input,
  and the second one clamps the first one's caret (`Clamp(blink_cursor, ...)`)
  and advances the blink timer twice per frame. Broky and `simpler` use a
  single context.
- Accept: behavior with one context is unchanged; two contexts keep separate
  caret and blink state.
- Verify: switch focus repeatedly between two inputs in the smoke example.

## Subtask 013 — Add UTF-8 boundary helpers

Status: done (#27, `src/_text.h`, `tests/text_utf8.c`)

- Depends on: 012.
- Scope: add internal next/previous codepoint and byte-range helpers for valid
  UTF-8 buffers; do not introduce a general Unicode library.
- Accept: navigation and deletion never stop inside a multibyte sequence.
- Verify: focused cases for ASCII and 2-, 3- and 4-byte codepoints.

## Subtask 014 — Centralize text buffer mutations

Status: done (#29, `GUI_TextReplace`, `tests/text_mutations.c`)

- Depends on: 013.
- Scope: implement bounded insert, erase and replace-range operations using
  byte offsets while respecting codepoint boundaries.
- Accept: every operation preserves NUL termination and buffer capacity.
- Verify: cases at start/end, full capacity and multibyte boundaries.

## Subtask 014a — Load Latin-1 glyphs in the default font

Status: done (#31, `GUI_LoadFontLatin1`, `tests/font_latin1.c`)

- Depends on: 002.
- Scope: load the default font (Unifont, `EGUI_Font_Default`) with the
  printable Latin-1 codepoints (32–126 and 160–255) plus U+20AC (€) instead of
  raylib's 95 ASCII glyphs, both in `GUI_LoadFontSetupDefault` and in
  `GUI_ReloadFontSetupAsset`. The stb atlas fonts (`GUI_LoadFontAtlasASCII`,
  ShareTech) stay ASCII.
- Why: Unifont has ñ, accents, ¿, ¡ and €, but `LoadFontEx(path, 16, 0, 0)`
  loads only 32–126, so they draw as `?`. Hit testing (015) and navigation
  (016) must be checked against the real glyphs.
- Accept: ñ, € and ¿ have their own glyphs after loading and after reloading;
  control characters (127–159) and codepoints outside the set still draw as
  `?`.
- Verify: draw ñ and € and compare them with `?`.

## Subtask 014b — Type Latin-1 characters

Status: done (#32, `GUI_Utf8IsLatin1Printable`, `tests/input_latin1.c`)

- Depends on: 014, 014a.
- Scope: let `EGUI_Input_Text` accept the codepoints of 014a and insert them
  as UTF-8 through `GUI_TextInsert`.
- Why: `GUI_Input` only accepts typed characters 32–126.
- Accept: typing ñ or € inserts its UTF-8 bytes and is dropped whole when the
  buffer is full; control characters and codepoints outside the set are still
  ignored.
- Verify: type ñ and € in a text input, with free space and with a full
  buffer; check that U+0100 is ignored.

## Subtask 015 — Correct caret hit testing

Status: done (#33, `GUI_InputHitTest`, `tests/input_hit_test.c`)

- Depends on: 013.
- Scope: map a mouse x-coordinate to the nearest codepoint boundary, including
  border, font delta, scale and horizontal scroll offset.
- Accept: clicks place the caret on the visually nearest side of a glyph.
- Verify: test several fonts/scales and clicks before, inside and after text.

## Subtask 016 — Make keyboard caret navigation UTF-8 aware

Status: done (#34, `GUI_Utf8Prev`/`GUI_Utf8Next` on Left/Right, `tests/input_navigation.c`)

- Depends on: 013, 015.
- Scope: update Left, Right, Home and End to use codepoint boundaries and reset
  caret blink after movement.
- Accept: navigation matches visible glyph positions for supported fonts.
- Verify: navigate mixed ASCII and non-ASCII input in both directions.

## Subtask 017 — Add the selection model and drawing

Status: done (#35, `GUI_Temp.focus_status.select_anchor`, `tests/input_selection.c`)

- Depends on: 014, 016.
- Scope: store anchor/caret byte offsets and draw a clipped selection range.
- Accept: forward, backward, empty and full selections render correctly.
- Verify: set representative ranges programmatically in the demo.

## Subtask 018 — Add mouse selection

Status: done (#35, drag keeps the anchor, `tests/input_selection.c`)

- Depends on: 015, 017.
- Scope: support click-to-place and drag-to-select within one input, retaining
  capture while dragging just outside its horizontal bounds.
- Accept: dragging in either direction updates anchor/caret predictably.
- Verify: select partial and full text at multiple GUI scales.

## Subtask 019 — Add keyboard selection

Status: done (#35, Shift+arrows/Home/End, `tests/input_selection.c`)

- Note: Ctrl+Left/Right (with Shift, to select) jumps by words; it ships in
  #38 at the user's request (`tests/input_words.c`). Since #41 a word ends at
  a space or a sign (`.`, `,`, `¿`...), and a run of signs is a stop of its
  own.
- Note: double-click selects the word under the mouse with the same rules; on
  a sign or a space it selects that run. It ships in #41 at the user's
  request (`GUI_TextWordAt`, `tests/input_double_click.c`).

- Depends on: 016, 017.
- Scope: implement Shift+Left/Right/Home/End and collapse selection on an
  unmodified arrow key using conventional direction rules.
- Accept: anchor behavior remains stable as the caret crosses it.
- Verify: cover forward/backward extension and selection collapse.

## Subtask 020 — Make edits replace the active selection

Status: done (#39, `GUI_TextReplace` on the selection, `tests/input_replace_selection.c`)

- Depends on: 014, 017.
- Scope: insertion, Backspace and Delete first consume the selected range,
  then perform their normal action when the selection is empty.
- Accept: all mutations use the bounded helper path from task 014.
- Verify: replace and delete forward/backward selections near capacity.

## Subtask 021 — Add Select All and clipboard shortcuts

Status: done (#40, Ctrl+C/X/V with `GUI_InputAccepts`, `tests/input_clipboard.c`)

- Note: Ctrl+A ships with the selection in #35, at the user's request; only
  Ctrl+C/X/V remain.
- Depends on: 020.
- Scope: implement Ctrl+A/C/X/V with raylib clipboard calls and bounded UTF-8
  insertion; ignore unsupported control characters.
- Accept: copy is non-mutating, cut/paste update selection and caret correctly.
- Verify: round-trip ASCII and non-ASCII text between two inputs.

## Subtask 022 — Persist single-line horizontal scrolling

Status: done (#42, `GUI_FocusStatus.scroll_x`, `tests/input_scroll.c`)

- Depends on: 012, 015.
- Scope: store an x offset per active editor instead of recomputing it from
  zero, and keep the caret visible after mouse, keyboard and clipboard edits.
- Accept: long input can be navigated to both ends without visual jumps.
- Verify: resize the window while editing text wider than the input.

## Subtask 023 — Add a minimal multiline input API

Status: done (#43, `EGUI_Input_Multi`, `tests/input_multiline.c`)

- Note: #43 adds `EGUI_Input_Multi` and draws the caret (one line high)
  and the selection (one rectangle per line) on their lines
  (`GUI_InputCaretY`, `GUI_FocusStatus.type`).
- Note: at the user's request #43 also ships parts of 024 and 025; see
  their notes.

- Depends on: 014, 022.
- Scope: add an input option or additive control that accepts newline insertion
  while reusing the single text state and mutation helpers.
- Accept: the existing single-line API and Enter behavior stay compatible.
- Verify: edit multiple explicit lines and delete across a newline.

## Subtask 024 — Add multiline layout and wrapping

Status: in progress (#43)

- Note: #43 (at the user's request, with 023) draws and hit tests by
  explicit line: a click or drag lands on the line under the mouse
  (`GUI_InputLineAt`). Pending: wrapping by the available width.

- Depends on: 023.
- Scope: calculate visual lines from newlines and available width, with a
  simple deterministic wrap rule and no retained document tree.
- Accept: drawing and hit testing use the same line boundaries.
- Verify: resize the editor and compare caret/selection with wrapped glyphs.

## Subtask 025 — Add vertical navigation and selection

Status: in progress (#43)

- Note: #43 (at the user's request, with 023) ships Up/Down and
  PageUp/PageDown keeping the x where the vertical move started
  (`GUI_FocusStatus.multi_goal_x`), Home/End per line (Ctrl+Home/End for the whole
  text) and their Shift variants (`tests/input_multiline_navigation.c`).
  Pending: the same moves over wrapped lines (024).
- Note: the vertical scroll that keeps the caret visible ships in #44
  (`GUI_FocusStatus.scroll_y`, `GUI_InputScrollY`,
  `tests/input_multiline_scroll.c`).
- Note: at the user's request, the next pull request adds a scrollbar drawn
  like the windows' and mouse wheel scrolling to a multiline input whose text
  is taller than it; the window that holds it skips the wheel meanwhile
  (`GUI_Temp.wheel_taken`, `tests/input_multiline_wheel.c`). General scroll
  regions are still 026–030.
- Note: in a multiline input the horizontal scroll stops at the end of the
  widest line (not of the last one) and leaves out the scrollbar
  (`GUI_InputScrollbarW`, `tests/input_multiline_both.c`).

- Depends on: 024.
- Scope: implement Up/Down with a preferred x position, multiline Home/End,
  Shift variants and vertical caret visibility.
- Accept: navigation crosses wrapped and explicit lines without corrupting
  UTF-8 state.
- Verify: exercise short/long lines, blank lines and selections across lines.
