# Task 11 — Font rendering

Status: pending

Added at the user's request: improve how text is drawn. Today there are two
paths (`_font.h`, `_setup.h`):

- ShareTech uses an stb_truetype atlas of `GUI_FONT_ATLAS_GLYPHS` (128,
  ASCII) packed with 2x oversampling and drawn with `SnapFloat` positions;
  other codepoints draw as `?`;
- the other fonts load through raylib (`GUI_LoadFontLatin1`, printable
  Latin-1 plus €, at a fixed size of 16 and scaled), with the setup's texture
  filter.

Since the tabs pull request, at the user's request, the whole GUI uses one
font, `GUI_Setup.font` (Unifont by default); before, windows used raylib's
built-in font (`EGUI_Font_GUI`) and the rest Unifont.

Text is scaled by `GUI_State.scale`, so it blurs or loses detail at sizes far
from the one it was rasterized at.

---

## Subtask 11-A — One glyph source for every font

Status: pending

- Depends on: none.
- Scope: draw and measure every font through one atlas path, covering at
  least printable Latin-1 plus € (as `font_latin1.c` expects), with the same
  fallback glyph for missing codepoints.
- Accept: drawing and measuring a string give the same width in every font;
  existing text tests pass unchanged.
- Verify: `font_latin1.c` and the input tests, plus a test that measures the
  same string through draw and measure.

## Subtask 11-B — Rasterize at the drawn size

Status: pending

- Depends on: 11-A.
- Scope: rebuild the atlas when the effective pixel size changes (scale,
  DPI) instead of scaling the texture, and snap glyph origins to whole
  pixels.
- Accept: text at scale 1, 1.5 and 2 is as sharp as text loaded at that size.
- Verify: compare drawn glyph pixels at each scale against an atlas built at
  that size.

## Subtask 11-C — Kerning and extended coverage

Status: pending

- Depends on: 11-A.
- Scope: apply the font's kerning pairs, and add glyphs on demand for
  codepoints beyond the preloaded set (or a configurable range list).
- Accept: kerned pairs (e.g. `AV`, `To`) are tighter than unkerned ones;
  a codepoint outside Latin-1 that the font has draws its own glyph.
- Verify: tests measure kerned pairs and draw a Greek or Cyrillic string.
