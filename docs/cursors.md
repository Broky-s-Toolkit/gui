# Custom mouse cursors

The GUI draws Broky's own mouse cursors and changes them by context (text
inputs, window resize). Nothing is drawn unless the caller does the steps
below.

## Enable them

1. Load the setup as usual: `GUI_LoadSetupDefault()` loads every cursor
   texture from `BROKY_ICO_ROOT` (`art/broky/ico`, see `src/global.h`). The
   working directory must contain `art/`; `InitArtWorkingDirectory()` (in
   `src/rayext/rayext.h`) finds it next to or above the executable.
2. Hide the system cursor once, after `InitWindow()`:
   `HideCursor();`
3. Every frame, pass the base cursor to `GUI_BeginDraw()`.
4. After the GUI frame (`GUI_EndDraw()`), draw the cursor last, on screen,
   inside `BeginDrawing()` / `EndDrawing()`:

```c
InitArtWorkingDirectory();
InitWindow(800, 450, "App");
HideCursor();
// ... GUI_MakeStateDefault / GUI_LoadSetupDefault / GUI_MakeTempDefault / GUI_SetContext

while (!WindowShouldClose()) {
    BeginTextureMode(gui_state.buffer);
    GUI_BeginDraw(EGUI_Cursor_Default);    // base cursor for this frame
        // ... controls and windows
    GUI_EndDraw();
    EndTextureMode();

    BeginDrawing();
        // ... draw the GUI buffer and the rest of the scene
        GUI_DrawCursorTrail();             // optional trail
        GUI_DrawCursor();                  // always last
    EndDrawing();
}
```

`examples/smoke.c` is a complete working example.

## Cursors

| `EGUI_Cursor` | Texture | When |
|---|---|---|
| `EGUI_Cursor_Default` | `pointer.png` | Base cursor passed to `GUI_BeginDraw()`. |
| `EGUI_Cursor_Text` | `pointer_txt.png` | Set by `GUI_Input` while the mouse is over it (`src/_controls.h`); the default pointer is drawn underneath. |
| `EGUI_Cursor_Resize` | `pointer_resize.png` | Set over a window's bottom resize bar and while resizing (`src/_window.h`). |
| `EGUI_Cursor_AGS` | `cursor.png` | Alternative base cursor; Broky toggled it with F10. |
| `EGUI_Cursor_None` | none | Draws no custom cursor. |

The cursor chosen in `GUI_BeginDraw()` is the base for the frame; controls
replace it while the mouse is over them. That is why `GUI_DrawCursor()` must
run after the controls of the frame.

## Customize

Each cursor is a `GUI_CursorSetup` in `setup.cursors[EGUI_Cursor_...]`, filled
by `GUI_LoadCursorSetupForType()` (`src/_setup.h`). Change it after loading the
setup:

| Field | Meaning |
|---|---|
| `texture` | Image to draw (replace with your own `LoadTexture()`). |
| `delta_normalized` | Hot spot as a fraction of the texture size (`{0,0}` top-left). |
| `scale` | Size multiplier, also multiplied by `GUI_State.scale`. A `scale` of 0 draws nothing. |
| `alpha` | Opacity. |
| `trail_delta_normalized` | Offset of the trail, as a fraction of the texture size. |
| `additional_cursor` | Another cursor drawn underneath (`EGUI_Cursor_None` for none). |
