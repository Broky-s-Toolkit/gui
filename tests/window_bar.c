// The window bar (GUI_WindowBar): a tab per open window in opening order, the
// front one active and the minimized ones dimmed. A click on a tab restores
// a minimized window or brings a back one to the front, and minimizes the
// front one. A closed window leaves the bar; one opened again goes last.
#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"
#include "tests/input.h"

#define WIN_A 1
#define WIN_B 2
#define WIN_C 3

static GUI_State            gui_state;
static GUI_Temp             gui_temp;
static Rectangle            bar_shape;
static Rectangle            limits  = { 0, 0, 800, 400 };

static void Contents(GUI_Window *window)
{
    (void)window;
}

static void Open(int id, const char *title, Rectangle shape)
{
    GUI_WindowOpt opt   = GUI_MakeWindowOpt(id, Contents);
    opt.title           = title;
    opt.shape           = shape;
    GUI_OpenWindowOpt(opt);
}

static void Frame(void)
{
    BeginTextureMode(gui_state.buffer);
    ClearBackground(BLACK);
    GUI_BeginDraw(EGUI_Cursor_Default);
    GUI_ResetStyleDefaults();
        GUI_UpdateAndDrawWindows(limits);
        GUI_ResetStyleDefaults();
        GUI_WindowBar(GUI_MakeBox(bar_shape));
    GUI_EndDraw();
    EndTextureMode();

    BeginDrawing();
        ClearBackground(BLACK);
    EndDrawing();
    TEST_EndFrame();
}

static void Click(Vector2 position)     { TEST_Click(position); Frame(); }

// Tab of the bar for the window `index` of the opening order
static GUI_Tab TabOf(int index)
{
    return (GUI_Tab){ GUI_GetWindow(gui_state.open_list[index])->title, NULL, NULL };
}

// Center of tab `index` of the bar (the strip is not scrolled)
static Vector2 Tab(int index)
{
    float x = bar_shape.x;
    for (int i = 0; i < index; i++) {
        GUI_Tab tab = TabOf(i);
        x += GUI_TabWidth(&tab, bar_shape.height, GUI_GetFont());
    }
    GUI_Tab tab = TabOf(index);
    return (Vector2){ x + GUI_TabWidth(&tab, bar_shape.height, GUI_GetFont()) / 2, bar_shape.y + bar_shape.height / 2 };
}

// Tabs in the bar: the open windows
static int Tabs(void)
{
    int count = 0;
    while (gui_state.open_list[count] != 0) count++;
    return count;
}

// Brightness of the fill of tab `index`, inside its left border
static int Fill(int index)
{
    Image image = LoadImageFromTexture(gui_state.buffer.texture);
    ImageFlipVertical(&image);
    Vector2 at  = Tab(index);
    GUI_Tab tab = TabOf(index);
    float x     = at.x - GUI_TabWidth(&tab, bar_shape.height, GUI_GetFont()) / 2 + 5;   // Left of the label
    Color c     = GetImageColor(image, (int)x, (int)(bar_shape.y + bar_shape.height - 6));
    UnloadImage(image);
    return c.r + c.g + c.b;
}

// Tab `index` is active: its window is in front and not minimized
static bool Active(int index)
{
    int id = gui_state.open_list[index];
    return GUI_GetWindowZ(id) == 0 && !GUI_GetWindow(id)->minimized;
}

int main(void)
{
    InitArtWorkingDirectory();
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(800, 450, "GUI test: window bar");
    SetTargetFPS(60);

    gui_state           = GUI_MakeStateDefault((Vector2){ 800, 450 });
    GUI_Setup gui_setup = GUI_LoadSetupDefault();
    gui_temp            = GUI_MakeTempDefault();
    GUI_SetContext(&gui_state, &gui_setup, &gui_temp);
    float strip_h       = GUI_TabStripHeight(GUI_GetFont());
    bar_shape           = (Rectangle){ 0, 450 - strip_h, 800, strip_h };

    // No windows: nothing to draw
    Frame();
    TEST_Expect("empty bar", Tabs() == 0);

    // Opened A, B, C: tabs in that order, C (in front) active
    Open(WIN_A, "Alpha", (Rectangle){ 40, 40, 300, 240 });
    Frame();
    Open(WIN_B, "Beta", (Rectangle){ 200, 60, 300, 240 });
    Frame();
    Open(WIN_C, "Gamma", (Rectangle){ 360, 80, 300, 240 });
    Frame();
    Frame();
    TEST_Expect("three tabs", Tabs() == 3);
    TEST_Expect("opening order", gui_state.open_list[0] == WIN_A && gui_state.open_list[1] == WIN_B && gui_state.open_list[2] == WIN_C);
    TEST_Expect("front window active", Active(2));

    // Click a back window: to the front, the order of the tabs stays
    Click(Tab(0));
    Frame();
    TEST_Expect("A to the front", Active(0));
    TEST_Expect("tabs keep their order", gui_state.open_list[0] == WIN_A && gui_state.open_list[2] == WIN_C);

    // Click the front window: minimized, dimmed, the next one in front
    Click(Tab(0));
    Frame();
    TEST_Expect("A minimized", GUI_GetWindow(WIN_A)->minimized && GUI_GetWindowZ(WIN_A) == 2);
    TEST_IN.mouse = (Vector2){ 790, 10 };   // Off the tabs: no hover
    Frame();
    TEST_Expect("A's tab dimmed: darker than B's", Fill(0) < Fill(1));
    TEST_Expect("C in front, active", Active(2));

    // Click a minimized window: restored in front
    Click(Tab(0));
    Frame();
    TEST_Expect("A restored in front", Active(0));

    // Closed: its tab goes; opened again, it goes last
    GUI_RemoveWindow(WIN_B);
    Frame();
    TEST_Expect("B closed: two tabs", Tabs() == 2 && gui_state.open_list[0] == WIN_A && gui_state.open_list[1] == WIN_C);
    Open(WIN_B, "Beta", (Rectangle){ 200, 60, 300, 240 });
    Frame();
    Frame();
    TEST_Expect("B opened again, last", Tabs() == 3 && gui_state.open_list[2] == WIN_B && Active(2));

    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return TEST_FAILURES == 0 ? 0 : 1;
}
