#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"

int main(void)
{
    InitArtWorkingDirectory();

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 450, "GUI smoke");
    SetTargetFPS(60);
    HideCursor();

    Vector2 screen_max = { (float)GetMonitorWidth(0), (float)GetMonitorHeight(0) };

    static GUI_State gui_state;
    static GUI_Setup gui_setup;
    static GUI_Temp  gui_temp;
    gui_state = GUI_MakeStateDefault(screen_max);
    gui_setup = GUI_LoadSetupDefault();
    gui_temp  = GUI_MakeTempDefault();
    GUI_SetContext(&gui_state, &gui_setup, &gui_temp);

    while (!WindowShouldClose()) {
        BeginTextureMode(gui_state.buffer);
        GUI_BeginDraw(EGUI_Cursor_Default);
            GUI_Button(GUI_MakeBox((Rectangle){ 40, 40, 240, 40 }), "GUI smoke", NULL);
        GUI_EndDraw();
        EndTextureMode();

        BeginDrawing();
            ClearBackground(BLACK);
            DrawTextureRec(gui_state.buffer.texture,
                FlipYRec(GetSourceRec(gui_state.buffer.texture)),
                (Vector2){ 0, 0 }, WHITE);
            GUI_DrawCursor();
        EndDrawing();
    }

    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return 0;
}
