# Current GUI behavior

Record of what the GUI does today (task 001), before any extraction change.
Each claim links to the header that implements it. "Missing" lists what the
backlog still has to add; it is not a bug list.

## Public calls

`src/gui.h` is the include a program uses; it pulls in every module
([gui.h:9-17](../src/gui.h#L9-L17)). Functions are only emitted when
`IMPLEMENT_ALL` is defined ([gui.h:24](../src/gui.h#L24)).

| Group | Calls | Header |
|---|---|---|
| Context | `GUI_MakeStateDefault`, `GUI_MakeTempDefault`, `GUI_SetContext`, `GUI_GetState`, `GUI_GetSetup` | [gui.h:27-93](../src/gui.h#L27-L93) |
| Frame | `GUI_BeginDraw`, `GUI_EndDraw`, `GUI_ResetStyleDefaults` | [gui.h:157-185](../src/gui.h#L157-L185) |
| Cursor queries | `GUI_IsCursorOverGui`, `GUI_IsCurrentWindowTarget`, `GUI_IsCursorOverOverlay` | [gui.h:132-153](../src/gui.h#L132-L153) |
| Setup | `GUI_LoadSetupDefault`, fonts, theme colors, icons, cursors | [_setup.h](../src/_setup.h) |
| Grid layout | `GUI_GridReset*`, `GUI_GridFor*`, `GUI_GridAt`, `GUI_GridBetween`, `GUI_GridNext*` | [_grid.h:12-36](../src/_grid.h#L12-L36) |
| Overlay | `GUI_OverlayOpenFor`, `GUI_OverlaySetDrawCall`, `GUI_BeginOverlay`, `GUI_EndOverlay`, ... | [_overlay.h:9-20](../src/_overlay.h#L9-L20) |
| Controls | `GUI_Button`, `GUI_ButtonMenu`, `GUI_ButtonMenuContents`, `GUI_Text`, `GUI_Input`, `GUI_Float`, `GUI_Check`, `GUI_Icon`, `GUI_IconButton`, `GUI_Face`, `GUI_Image` | [_controls.h:16-47](../src/_controls.h#L16-L47) |
| Cursor drawing | `GUI_DrawCursor`, `GUI_DrawCursorFor`, `GUI_DrawCursorTrail` | [_controls.h:23-25](../src/_controls.h#L23-L25) |
| Windows | `GUI_OpenWindow`, `GUI_RemoveWindow`, `GUI_GetWindow`, `GUI_ForceZindex`, `GUI_UpdateAndDrawWindows` | [_window.h:12-37](../src/_window.h#L12-L37) |
| Font atlas | `GUI_LoadFontAtlasASCII`, `GUI_UnloadFontAtlas` | [_font.h:8-9](../src/_font.h#L8-L9) |

## State ownership

The caller owns three structs; the GUI keeps pointers to them in the static
`GUI_CTX` ([__core.h:399-403](../src/__core.h#L399-L403)).

- `GUI_State` (persistent): render buffer, scale, the 16 window slots and
  the z-order ([__core.h:386-395](../src/__core.h#L386-L395)).
  `GUI_MakeStateDefault` creates the buffer with point filtering
  ([gui.h:27-43](../src/gui.h#L27-L43)).
- `GUI_Setup` (assets and style): theme, icons, fonts and cursors
  ([__core.h:185-190](../src/__core.h#L185-L190)). `GUI_LoadSetupDefault`
  loads all of them from the fixed `BROKY_FNT_ROOT` / `BROKY_ICO_ROOT` paths
  ([_setup.h:495-513](../src/_setup.h#L495-L513),
  [global.h:3-7](../src/global.h#L3-L7)).
- `GUI_Temp` (per-context, between frames): status, focused control pointer,
  current style, grid, overlay, cursor and window interaction
  ([__core.h:365-384](../src/__core.h#L365-L384)).
- `GUI_SetContext` switches all three at once and marks the outgoing temp
  `Off` and the incoming one `Ready` ([gui.h:68-81](../src/gui.h#L68-L81)).
- Windows are stored by value in `GUI_State.window_s`; slot `id == 0` is
  free. `title`, `icon` and `contents` are caller-owned pointers
  ([__core.h:275-288](../src/__core.h#L275-L288),
  [_window.h:455-488](../src/_window.h#L455-L488)).
- Focus is one pointer, `GUI_Temp.control_focus_ptr`, set by
  `GUI_BASE_CONTROL_FOCUSED` and cleared on every left press in
  `GUI_BeginDraw` ([_controls.h:72-89](../src/_controls.h#L72-L89),
  [gui.h:166-168](../src/gui.h#L166-L168)).

State that lives outside these structs:

- `GUI_Input` keeps caret, blink timer and last focused buffer in
  function-static variables shared by every input and every context
  ([_controls.h:616-626](../src/_controls.h#L616-L626)).
- `GUI_Float` formats into two static 256-byte buffers shared by every
  float field ([_controls.h:775-776](../src/_controls.h#L775-L776)).
- The font and texture-filter menus return static item arrays
  ([_setup.h:207](../src/_setup.h#L207), [_setup.h:222](../src/_setup.h#L222)).

## Frame order

As used by [examples/smoke.c](../examples/smoke.c) and
[cursors.md](cursors.md):

1. Once: `InitWindow`, then `GUI_MakeStateDefault`, `GUI_LoadSetupDefault`,
   `GUI_MakeTempDefault`, `GUI_SetContext`
   ([smoke.c:22-25](../examples/smoke.c#L22-L25)). Setup needs a GL context
   because it loads textures.
2. `BeginTextureMode(state.buffer)`.
3. `GUI_BeginDraw(cursor)`: asserts `Ready`, sets `Drawing`, resets
   `cursor_over_gui`, samples the mouse and drops focus on a left press
   ([gui.h:157-169](../src/gui.h#L157-L169)).
4. Controls outside windows, then `GUI_UpdateAndDrawWindows(limits)`, which
   cleans the z-index, raises the clicked or forced window, picks the
   window under the cursor as target, and draws windows back to front. For
   each window it calls `GUI_ProcessWindow`, `contents(window)` and
   `GUI_AfterWindowContents`, which draws a pending overlay
   ([_window.h:342-423](../src/_window.h#L342-L423),
   [gui.h:96-127](../src/gui.h#L96-L127)).
5. `GUI_EndDraw`: stores the last cursor position, draws the pending overlay
   and returns to `Ready` ([gui.h:178-185](../src/gui.h#L178-L185)).
6. `EndTextureMode`, then inside `BeginDrawing` draw the buffer flipped,
   then `GUI_DrawCursorTrail` (optional) and `GUI_DrawCursor` last
   ([smoke.c:34-40](../examples/smoke.c#L34-L40)).

## Working behavior

- Buttons report a click on the press frame and draw hover/pressed states
  ([_controls.h:411-424](../src/_controls.h#L411-L424)).
- Controls ignore input while a window is being moved or resized, and
  only the target window (or the focused one, where windows overlap)
  accepts the cursor ([_controls.h:56-70](../src/_controls.h#L56-L70),
  [__core.h:439-472](../src/__core.h#L439-L472)).
- One overlay at a time, owned by a pointer; `GUI_ButtonMenu` opens and
  closes it and closes it on mouse wheel; a click outside closes it
  ([_controls.h:427-457](../src/_controls.h#L427-L457),
  [_overlay.h:122-136](../src/_overlay.h#L122-L136)).
- `GUI_ButtonMenuContents` lists every item except the selected one and
  writes the chosen value ([_controls.h:460-500](../src/_controls.h#L460-L500)).
- Windows: move by the title, resize from the bottom bar (minimum
  320x240), close button, click-to-front z-order, clamped to `limits`
  ([_window.h:191-291](../src/_window.h#L191-L291)).
- Vertical wheel scrolling inside a window when content is taller than
  the workspace, with a drawn (not draggable) scrollbar
  ([_window.h:268-281](../src/_window.h#L268-L281),
  [_window.h:161-181](../src/_window.h#L161-L181)).
- `GUI_Input`: printable ASCII, integer or float filtering, sign toggle
  with `-`, Backspace, Delete, Left, Right, Home, End, click to place the
  caret ([_controls.h:604-771](../src/_controls.h#L604-L771)).
- `GUI_Check` toggles on click ([_controls.h:843-863](../src/_controls.h#L843-L863)).
- Context cursors: text over inputs, resize over the window bottom
  ([_controls.h:618-620](../src/_controls.h#L618-L620),
  [_window.h:221-223](../src/_window.h#L221-L223)).

## Missing behavior

- No cleanup call: nothing unloads the buffer, icons, cursors or fonts.
  Only a font reload unloads the previous font
  ([_setup.h:263-302](../src/_setup.h#L263-L302)). Tasks 006–007.
- Asset paths are fixed at compile time ([global.h:3-7](../src/global.h#L3-L7)).
  Task 005.
- Text state is shared statics, ASCII only, with no selection, clipboard,
  multiline or persistent horizontal scroll. Tasks 012–025.
- No horizontal scroll, scrollbar drag or nested scroll regions; scrolling
  exists only per window. Tasks 026–030.
- The overlay has no edge placement or keyboard navigation. Tasks 031–033.
- No keyboard focus routing; focus is only gained by clicking. Task 034.
- The minimize icon is drawn but does nothing
  ([_window.h:86](../src/_window.h#L86)); no tabs or docking. Tasks 035–054.
- The smoke demo only draws one button; windows, overlays and inputs are
  not exercised by any example in this repository.
