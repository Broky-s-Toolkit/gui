# Current behavior

The public entrypoint is [`gui.h`](../gui.h). It declares a single explicit
context made from `GUI_State`, `GUI_Setup` and `GUI_Temp`:

- `GUI_State` owns the render texture, persistent windows and z-order. Its
  default constructor and cleanup live in `gui.h`.
- `GUI_Setup` owns themes and, when loaded through
  `GUI_LoadSetupFromAssets`, the textures and fonts it loaded. Setup and
  cleanup live in `_setup.h`.
- `GUI_Temp` carries per-frame layout, overlay, cursor and focus state. Its
  default constructor lives in `gui.h`.

A frame calls `GUI_BeginDraw`, lays out and draws controls, then calls
`GUI_EndDraw`. Grid behavior is implemented in `_grid.h`, controls in
`_controls.h`, overlays in `_overlay.h`, and floating windows in `_window.h`.
Text rendering and the optional ASCII atlas are implemented in `_font.h`.

The current editor is single-line ASCII. Windows can move, resize, close,
focus, change z-order and scroll vertically. The ordered backlog in
`docs/tasks/` records missing UTF-8 editing, general scroll regions, tabs,
docking and persistence without presenting them as current behavior.
