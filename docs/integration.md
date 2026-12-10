# Minimal integration

How to use the GUI from your own program. It is enough to rebuild
`examples/smoke.c` from scratch.

## Requirements

- raylib 5.5 (`3rd/raylib` is pinned to the `5.5` tag; see
  [install/steamos.md](install/steamos.md) to build it).
- This repository with its submodules: `src/` (the library), `3rd/stb_truetype.h`
  and `art/broky` (Broky's default art).
- A C compiler; the scripts in `run/` use GCC with `-std=c17 -pedantic`.

## One translation unit

The library is a unity build: every function is compiled in the one `.c` file
that includes it with these macros. Include it in exactly one `.c` file:

```c
#define IDE_SYNTAX_HL 0                 // Headers skip their editor-only includes
#define IMPLEMENT_ALL 1                 // Emit the implementation
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"                     // raylib, rlgl, raymath, rayext, asset paths
#include "gui.h"
```

Include paths: `src/` (for `global.h`, `gui.h`) and the repository root (for
`3rd/stb_truetype.h`). Link raylib, `-lm` and `-pthread`.

```sh
GUI=/path/to/gui
gcc main.c -o main -std=c17 \
    -I"$GUI/3rd/raylib/src" -I"$GUI/src" -I"$GUI" \
    -L"$GUI/3rd/raylib/src" -Wl,-rpath,"$GUI/3rd/raylib/src" -lraylib -lm -pthread
```

With a system raylib, use `pkg-config --cflags --libs raylib` instead of the
`3rd/raylib/src` paths.

## Assets

The default setup loads Broky's art from fixed paths relative to the working
directory: `art/broky/fnt` and `art/broky/ico` (`src/global.h`). Put an `art/`
directory (a copy or a link to `$GUI/art`) next to or above your executable;
`InitArtWorkingDirectory()` changes to the directory that contains it.

Art made by an agent goes in `art/broky/ai` (icons in `art/broky/ai/ico`),
never in `art/broky/ico`: it is a placeholder, to be replaced by hand-made
art later.

To use your own icon, cursor or font, assign it into the setup after loading
(see [current-behavior.md](current-behavior.md#state-ownership)): the setup
then owns it and unloads it; the asset it replaced is yours to unload.

```c
UnloadTexture(gui_setup.icons.icons.Dog);
gui_setup.icons.icons.Dog = LoadTexture("my_dog.png");
```

## Order

```c
int main(void)
{
    InitArtWorkingDirectory();
    InitWindow(800, 450, "My app");            // The setup needs a GL context
    SetTargetFPS(60);
    HideCursor();                              // Optional: GUI cursors (cursors.md)

    // Setup: three structs owned by the caller, kept alive while the GUI runs
    static GUI_State gui_state;
    static GUI_Setup gui_setup;
    static GUI_Temp  gui_temp;
    Vector2 screen_max = { (float)GetMonitorWidth(0), (float)GetMonitorHeight(0) };
    gui_state = GUI_MakeStateDefault(screen_max);  // Render buffer of this size
    gui_setup = GUI_LoadSetupDefault();            // Loads Broky's art
    gui_temp  = GUI_MakeTempDefault();
    GUI_SetContext(&gui_state, &gui_setup, &gui_temp);

    while (!WindowShouldClose()) {
        // Below a 40 px bar of controls outside the windows
        Rectangle window_limits = { 0, 40, (float)GetScreenWidth(), (float)GetScreenHeight() - 40 };

        // Frame: the GUI draws into its own buffer
        BeginTextureMode(gui_state.buffer);
        GUI_BeginDraw(EGUI_Cursor_Default);
            // Windows first (if you open any), limited to the area that the
            // controls outside them do not use
            GUI_UpdateAndDrawWindows(window_limits);
            // Then the controls outside the windows, drawn over them
            GUI_ResetStyleDefaults();
            GUI_Button(GUI_MakeBox((Rectangle){ 0, 0, 240, 40 }), "Hello", NULL);
        GUI_EndDraw();      // Draws the overlay they opened, over everything
        EndTextureMode();

        // Then draw the buffer (flipped) and the cursor on screen
        BeginDrawing();
            ClearBackground(BLACK);
            DrawTextureRec(gui_state.buffer.texture,
                FlipYRec(GetSourceRec(gui_state.buffer.texture)),
                (Vector2){ 0, 0 }, WHITE);
            GUI_DrawCursor();
        EndDrawing();
    }

    // Cleanup, before CloseWindow
    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return 0;
}
```

What each step does, and the controls and windows available, is in
[current-behavior.md](current-behavior.md).
