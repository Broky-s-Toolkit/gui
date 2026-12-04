// The mouse wheel scrolls only the target window, the top one under the
// mouse: over two overlapping windows that both scroll, the covered one
// stays still. Where only the back window is under the mouse, it scrolls.
#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"
#include "tests/input.h"

#define WIN_BACK 1
#define WIN_TOP 2

static GUI_State    gui_state;
static GUI_Temp     gui_temp;

// Taller than the windows, so both scroll
static void Contents(GUI_Window *window)
{
    (void)window;
    GUI_GridForY(800);
    GUI_GridNextY();
}

static void Frame(void)
{
    BeginTextureMode(gui_state.buffer);
    ClearBackground(BLACK);
    GUI_BeginDraw(EGUI_Cursor_Default);
    GUI_ResetStyleDefaults();
        GUI_UpdateAndDrawWindows(GetScreenRect());
    GUI_EndDraw();
    EndTextureMode();

    BeginDrawing();
        ClearBackground(BLACK);
    EndDrawing();
    TEST_EndFrame();
}

int main(void)
{
    InitArtWorkingDirectory();
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(800, 450, "GUI test: the wheel scrolls the target window");
    SetTargetFPS(60);

    gui_state           = GUI_MakeStateDefault((Vector2){ 800, 450 });
    GUI_Setup gui_setup = GUI_LoadSetupDefault();
    gui_temp            = GUI_MakeTempDefault();
    GUI_SetContext(&gui_state, &gui_setup, &gui_temp);

    GUI_Window *back = GUI_OpenWindow(WIN_BACK, "Back", EGUI_ThemeColor_Gray, NULL, true, Contents);
    back->shape = (Rectangle){ 100, 60, 400, 300 };
    GUI_Window *top  = GUI_OpenWindow(WIN_TOP, "Top", EGUI_ThemeColor_Gray, NULL, true, Contents);
    top->shape  = (Rectangle){ 300, 100, 400, 300 };
    gui_state.force_z_index = WIN_TOP;
    Frame();
    Frame();
    TEST_Expect("the top window is on top", gui_state.z_index[0] == WIN_TOP);
    TEST_Expect("both windows scroll",
        back->content_height > back->workspace.height && top->content_height > top->workspace.height);

    // Over both: only the top window scrolls
    TEST_Wheel((Vector2){ 400, 250 }, -1.0f);   Frame();
    TEST_Expect("the top window scrolls", top->scroll_offset > 0.0f);
    TEST_Expect("the covered window does not scroll", back->scroll_offset == 0.0f);

    // Over the back window only: it scrolls, the top one stays
    float top_offset = top->scroll_offset;
    TEST_Wheel((Vector2){ 200, 250 }, -1.0f);   Frame();
    TEST_Expect("the back window scrolls where it is not covered", back->scroll_offset > 0.0f);
    TEST_Expect("the top window stays", top->scroll_offset == top_offset);

    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return TEST_FAILURES == 0 ? 0 : 1;
}
