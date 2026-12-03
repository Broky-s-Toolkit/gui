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

    // Inputs to try by hand: focus, caret, typing, Backspace/Delete, capacity
    static char  text_empty[64]  = "";
    static char  text_ascii[64]  = "hello world";
    static char  text_utf8[64]   = "a\xC3\xB1" "b\xE2\x82\xAC" "c";   // "añb€c"
    static char  text_small[5]   = "abcd";                               // full: 4 bytes + NUL
    static char  text_int[16]    = "42";
    static float value_float     = 3.5f;

    while (!WindowShouldClose()) {
        BeginTextureMode(gui_state.buffer);
        GUI_BeginDraw(EGUI_Cursor_Default);
            GUI_Button(GUI_MakeBox((Rectangle){ 40, 40, 240, 40 }), "GUI smoke", NULL);

            GUI_Text (GUI_MakeBox((Rectangle){ 40, 100, 160, 30 }), "Text (empty)");
            GUI_Input(GUI_MakeBox((Rectangle){ 210, 100, 300, 30 }), text_empty, text_empty, sizeof(text_empty), EGUI_Input_Text);
            GUI_Text (GUI_MakeBox((Rectangle){ 40, 140, 160, 30 }), "Text (ASCII)");
            GUI_Input(GUI_MakeBox((Rectangle){ 210, 140, 300, 30 }), text_ascii, text_ascii, sizeof(text_ascii), EGUI_Input_Text);
            GUI_Text (GUI_MakeBox((Rectangle){ 40, 180, 160, 30 }), "Text (UTF-8)");
            GUI_Input(GUI_MakeBox((Rectangle){ 210, 180, 300, 30 }), text_utf8, text_utf8, sizeof(text_utf8), EGUI_Input_Text);
            GUI_Text (GUI_MakeBox((Rectangle){ 40, 220, 160, 30 }), "Text (max 4)");
            GUI_Input(GUI_MakeBox((Rectangle){ 210, 220, 300, 30 }), text_small, text_small, sizeof(text_small), EGUI_Input_Text);
            GUI_Text (GUI_MakeBox((Rectangle){ 40, 260, 160, 30 }), "Int");
            GUI_Input(GUI_MakeBox((Rectangle){ 210, 260, 300, 30 }), text_int, text_int, sizeof(text_int), EGUI_Input_Int);
            GUI_Text (GUI_MakeBox((Rectangle){ 40, 300, 160, 30 }), "Float");
            GUI_Float(GUI_MakeBox((Rectangle){ 210, 300, 300, 30 }), &value_float, -100.0f, 100.0f);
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
