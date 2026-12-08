// Tabs that do not fit their strip (GUI_TabStrip in a window): they are
// clipped to the strip and the window, a light arrow marks each side with
// more tabs, the wheel over the strip scrolls the tabs and not the window, and
// a selected tab scrolls into view. Drawing the
// tab view leaves the caller's grid and style as they were, also after a
// switch, so the controls after it keep their place.
#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"
#include "tests/input.h"

#define WIN_ID 1
#define TAB_COUNT 8

static GUI_State    gui_state;
static GUI_Temp     gui_temp;
static int          selected        = 0;
static GUI_Tab      tab_list[TAB_COUNT];
static GUI_Tabs     tabs            = { &selected, TAB_COUNT, tab_list, 0, 0 };
static GUI_GridTemp grid_before;
static GUI_GridTemp grid_after;
static GUI_Opt      opt_before;
static GUI_Opt      opt_after;
static Rectangle    view_shape;
static GUI_Window   *window;

static void TallContents(void)
{
    GUI_GridForY(30);
    for (int i = 0; i < 20; i++) GUI_Text(GUI_MakeBox(GUI_GridNextY()), "row");
    GUI_SetFont(EGUI_Font_ShareTech);       // Style changed by the contents
}

static void Contents(GUI_Window *contents_window)
{
    (void)contents_window;
    GUI_GridForY(200);
    view_shape  = GUI_GridAt(0, 0);
    grid_before = gui_temp.grid;
    opt_before  = gui_temp.opt;
    GUI_TabView(GUI_MakeBox(view_shape), &tabs);
    grid_after  = gui_temp.grid;
    opt_after   = gui_temp.opt;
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
    InitWindow(800, 450, "GUI test: tabs that do not fit");
    SetTargetFPS(60);

    gui_state           = GUI_MakeStateDefault((Vector2){ 800, 450 });
    GUI_Setup gui_setup = GUI_LoadSetupDefault();
    gui_temp            = GUI_MakeTempDefault();
    GUI_SetContext(&gui_state, &gui_setup, &gui_temp);
    for (int i = 0; i < TAB_COUNT; i++)
        tab_list[i] = (GUI_Tab){ "A long label", NULL, TallContents };

    GUI_WindowOpt opt   = GUI_MakeWindowOpt(WIN_ID, Contents);
    opt.shape           = (Rectangle){ 100, 50, 360, 300 };
    window              = GUI_OpenWindowOpt(opt);
    Frame();
    Frame();

    // Clipped: nothing drawn right of the window
    Image image = LoadImageFromTexture(gui_state.buffer.texture);
    ImageFlipVertical(&image);
    Color right = GetImageColor(image, (int)(window->shape.x + window->shape.width + 20), (int)(view_shape.y + 10));
    UnloadImage(image);
    TEST_Expect("the tabs are clipped to the window", right.r == 0 && right.g == 0 && right.b == 0);

    // The grid and style after the view are the caller's
    TEST_Expect("the grid workspace is restored", grid_after.current_workspace.y == grid_before.current_workspace.y &&
        grid_after.vertical_size == grid_before.vertical_size && grid_after.vertical_count == grid_before.vertical_count &&
        grid_after.current_scroll == grid_before.current_scroll);
    TEST_Expect("the style is restored", opt_after.font == opt_before.font && opt_after.colors == opt_before.colors);
    TEST_Expect("taller contents grow the caller's grid", grid_after.used_height > grid_before.used_height);

    // A light arrow marks the side with more tabs
    float strip_h   = GUI_TabStripHeight(GUI_GetFont());
    Color light     = GUI_GetThemeColors(EGUI_ThemeColor_Gray).tx_color_0;
    Rectangle clip  = RectIntersection((Rectangle){ view_shape.x, view_shape.y, view_shape.width, strip_h }, window->workspace);
    // Inside each triangle, as GUI_TabStrip draws them
    float border    = SnapFloat(GUI_GetFontSetup(GUI_GetFont())->border * gui_state.scale);
    float size      = SnapFloat(strip_h / 3);
    Vector2 right_arrow = { clip.x + clip.width - border * 2 - size / 2, view_shape.y + strip_h / 2 };
    Vector2 left_arrow  = { clip.x + border * 2 + size / 2, view_shape.y + strip_h / 2 };
    image = LoadImageFromTexture(gui_state.buffer.texture);
    ImageFlipVertical(&image);
    // The dark corner behind each arrow, above the triangle
    Color dark      = ColorBrightness(GUI_GetThemeColors(EGUI_ThemeColor_Gray).bg_color_2, -0.3f);
    Vector2 right_back  = { right_arrow.x, view_shape.y + border * 3 };
    Vector2 left_back   = { left_arrow.x, view_shape.y + border * 3 };
    Color at_right  = GetImageColor(image, (int)right_arrow.x, (int)right_arrow.y);
    Color at_left_back = GetImageColor(image, (int)left_back.x, (int)left_back.y);
    Color at_right_back = GetImageColor(image, (int)right_back.x, (int)right_back.y);
    UnloadImage(image);
    TEST_Expect("an arrow on the right while more tabs are there", at_right.r == light.r && at_right.g == light.g && at_right.b == light.b &&
        at_right_back.r == dark.r && at_right_back.g == dark.g && at_right_back.b == dark.b);
    TEST_Expect("no arrow on the left before scrolling", !(at_left_back.r == dark.r && at_left_back.g == dark.g && at_left_back.b == dark.b));

    // The wheel over the strip scrolls the tabs, not the window
    Vector2 strip   = { view_shape.x + 100, view_shape.y + strip_h / 2 };
    TEST_Wheel(strip, -1.0f);       Frame();
    TEST_Expect("the wheel scrolls the tabs", tabs.scroll > 0);
    TEST_Expect("and not the window", window->scroll_offset == 0);
    for (int i = 0; i < 50; i++) { TEST_Wheel(strip, -1.0f); Frame(); }
    float max_scroll = tabs.scroll;
    TEST_Wheel(strip, -1.0f);       Frame();
    TEST_Expect("the scroll stops at the last tab", tabs.scroll == max_scroll && max_scroll > 0);
    image = LoadImageFromTexture(gui_state.buffer.texture);
    ImageFlipVertical(&image);
    Color at_left   = GetImageColor(image, (int)left_arrow.x, (int)left_arrow.y);
    at_left_back    = GetImageColor(image, (int)left_back.x, (int)left_back.y);
    at_right_back   = GetImageColor(image, (int)right_back.x, (int)right_back.y);
    UnloadImage(image);
    TEST_Expect("an arrow on the left at the end", at_left.r == light.r && at_left.g == light.g && at_left.b == light.b &&
        at_left_back.r == dark.r && at_left_back.g == dark.g && at_left_back.b == dark.b);
    TEST_Expect("no arrow on the right at the end", !(at_right_back.r == dark.r && at_right_back.g == dark.g && at_right_back.b == dark.b));

    // A selected tab scrolls into view
    for (int i = 0; i < 50; i++) { TEST_Wheel(strip, 1.0f); Frame(); }
    TEST_Expect("scrolled back to the first tab", tabs.scroll == 0);
    selected = TAB_COUNT - 1;
    Frame();
    TEST_Expect("the selected last tab is in view", tabs.scroll == max_scroll);
    TEST_Expect("the grid is restored after a switch", grid_after.current_workspace.y == grid_before.current_workspace.y &&
        grid_after.vertical_count == grid_before.vertical_count && grid_after.current_scroll == grid_before.current_scroll);
    TEST_Expect("the style is restored after a switch", opt_after.font == opt_before.font);

    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return TEST_FAILURES == 0 ? 0 : 1;
}
