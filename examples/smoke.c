#define GUI_IMPLEMENTATION
#include "gui.h"

int main(void)
{
    const int screen_width = 800;
    const int screen_height = 450;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screen_width, screen_height, "Broky GUI smoke demo");
    SetTargetFPS(60);

    GUI_State state = GUI_MakeStateDefault((Vector2){ screen_width, screen_height });
    GUI_Setup setup = GUI_MakeSetupDefault();
    GUI_Temp temp = GUI_MakeTempDefault();
    GUI_SetContext(&state, &setup, &temp);

    while (!WindowShouldClose()) {
        BeginTextureMode(state.buffer);
            ClearBackground(BLANK);
            GUI_BeginDraw(EGUI_Cursor_None);
                GUI_GridReset((Rectangle){ 40, 40, 320, 120 });
                GUI_GridForXY(320, 44, 0);
                GUI_Button(GUI_MakeBox(GUI_GridNextY()), "Standalone GUI", NULL);
            GUI_EndDraw();
        EndTextureMode();

        BeginDrawing();
            ClearBackground((Color){ 24, 26, 32, 255 });
            DrawTexturePro(
                state.buffer.texture,
                (Rectangle){ 0, 0, (float)state.buffer.texture.width, -(float)state.buffer.texture.height },
                (Rectangle){ 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() },
                (Vector2){ 0 }, 0.0f, WHITE);
        EndDrawing();
    }

    GUI_UnloadSetup(&setup);
    GUI_UnloadState(&state);
    CloseWindow();
    return 0;
}
