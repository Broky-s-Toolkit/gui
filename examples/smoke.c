#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"

// Splash shown as a window when the example starts, until the first click
#define SPLASH_WINDOW_ID 1
static Texture2D splash_texture;

static void SplashContents(GUI_Window *window)
{
    GUI_Image(splash_texture, window->workspace);
}

// A window taller inside than outside, with a multiline input that scrolls
// too: the wheel over the focused input scrolls the input, elsewhere the window
#define INPUT_WINDOW_ID 2
static char text_window[256] = "Focus me, then use the wheel\nline 2\nline 3\nline 4\n"
                               "line 5\nline 6\nline 7\nline 8\nline 9\nline 10";

static void InputWindowContents(GUI_Window *window)
{
    (void)window;
    GUI_GridForY(30);
    GUI_Input(GUI_MakeBox(GUI_GridBetween(0, 0, 0, 3)), text_window, text_window, sizeof(text_window), EGUI_Input_Multi);
    for (int i = 0; i < 4; i++)     // The 4 rows of the input
        GUI_GridNextY();
    for (int i = 0; i < 8; i++)
        GUI_Text(GUI_MakeBox(GUI_GridNextY()), "Window content");
}

// A second window taller inside than outside, over the first one: the wheel
// scrolls only the window on top, and the controls of the covered window do
// not take the mouse
#define BUTTONS_WINDOW_ID 3
static int buttons_pressed = 0;

static void ButtonsWindowContents(GUI_Window *window)
{
    (void)window;
    static char label[32];
    GUI_GridForY(30);
    snprintf(label, sizeof(label), "Pressed: %d", buttons_pressed);
    GUI_Text(GUI_MakeBox(GUI_GridNextY()), label);
    for (int i = 0; i < 10; i++)
        if (GUI_Button(GUI_MakeBox(GUI_GridNextY()), "Press me", NULL))
            buttons_pressed++;
}

// Height of the top and bottom bars, outside the windows
#define BAR_H 40.0f

// A dropdown in the bottom bar: its list opens above the button
static int dropdown_owner;
static int dropdown_value = 0;
static const GUI_MenuItem dropdown_elements[] = {
    { .value = 0, .label = "Opens above" },
    { .value = 1, .label = "One" },
    { .value = 2, .label = "Two" },
    { .value = 3, .label = "Three" },
};
static GUI_MenuItems dropdown_items = { &dropdown_value, 4, dropdown_elements };

static void DropdownContents(void)
{
    Rectangle final_shape;
    GUI_BeginOverlay(false, true);
    GUI_ButtonMenuContents(0, 0, 1, GUI_OverlayColors(), &dropdown_items, &final_shape);
    GUI_EndOverlay(final_shape);
}

// A dropdown in the top bar: its list opens below the button
static int dropdown_top_owner;
static int dropdown_top_value = 0;
static const GUI_MenuItem dropdown_top_elements[] = {
    { .value = 0, .label = "Opens below" },
    { .value = 1, .label = "One" },
    { .value = 2, .label = "Two" },
    { .value = 3, .label = "Three" },
};
static GUI_MenuItems dropdown_top_items = { &dropdown_top_value, 4, dropdown_top_elements };

static void DropdownTopContents(void)
{
    Rectangle final_shape;
    GUI_BeginOverlay(false, true);
    GUI_ButtonMenuContents(0, 0, 1, GUI_OverlayColors(), &dropdown_top_items, &final_shape);
    GUI_EndOverlay(final_shape);
}

// Inputs to try by hand: focus, caret, typing, Backspace/Delete, capacity
#define INPUTS_WINDOW_ID 4
static char  text_empty[64]  = "";
static char  text_ascii[64]  = "hello world";
static char  text_utf8[64]   = "a\xC3\xB1" "b\xE2\x82\xAC" "c";   // "añb€c"
static char  text_small[5]   = "abcd";                               // full: 4 bytes + NUL
static char  text_int[16]    = "42";
static float value_float     = 3.5f;
static char  text_raylib[64] = "WiWm raylib font";
static char  text_share[64]  = "WiWm ShareTech";
static char  text_lines[128] = "first line\nsecond line\n\nfourth";

// A row: label on the left, the input on the right
static Rectangle InputRow(const char *label, int rows)
{
    Rectangle row = rows > 1 ? GUI_GridNextYn(rows) : GUI_GridNextY();
    GUI_Text(GUI_MakeBox((Rectangle){ row.x, row.y, 150, 30 }), label);
    return (Rectangle){ row.x + 155, row.y, row.width - 155, row.height };
}

static void InputsWindowContents(GUI_Window *window)
{
    (void)window;
    GUI_GridForY(35);
    GUI_Input(GUI_MakeBox(InputRow("Text (empty)", 1)), text_empty, text_empty, sizeof(text_empty), EGUI_Input_Text);
    GUI_Input(GUI_MakeBox(InputRow("Text (ASCII)", 1)), text_ascii, text_ascii, sizeof(text_ascii), EGUI_Input_Text);
    GUI_Input(GUI_MakeBox(InputRow("Text (UTF-8)", 1)), text_utf8, text_utf8, sizeof(text_utf8), EGUI_Input_Text);
    GUI_Input(GUI_MakeBox(InputRow("Text (max 4)", 1)), text_small, text_small, sizeof(text_small), EGUI_Input_Text);
    GUI_Input(GUI_MakeBox(InputRow("Int", 1)), text_int, text_int, sizeof(text_int), EGUI_Input_Int);
    GUI_Float(GUI_MakeBox(InputRow("Float", 1)), &value_float, -100.0f, 100.0f);

    // The same input with the other fonts, to compare caret placement
    GUI_Box box_raylib  = GUI_MakeBox(InputRow("Font raylib", 1));
    box_raylib.opt.font = EGUI_Font_GUI;
    GUI_Input(box_raylib, text_raylib, text_raylib, sizeof(text_raylib), EGUI_Input_Text);
    GUI_Box box_share   = GUI_MakeBox(InputRow("Font ShareTech", 1));
    box_share.opt.font  = EGUI_Font_ShareTech;
    GUI_Input(box_share, text_share, text_share, sizeof(text_share), EGUI_Input_Text);

    // Enter inserts a newline
    GUI_Input(GUI_MakeBox(InputRow("Multiline", 3)), text_lines, text_lines, sizeof(text_lines), EGUI_Input_Multi);
}

static GUI_WindowOpt InputsWindowOpt(void)
{
    GUI_WindowOpt opt   = GUI_MakeWindowOpt(INPUTS_WINDOW_ID, InputsWindowContents);
    opt.title           = "Inputs";
    opt.focused_face    = false;
    opt.shape           = (Rectangle){ 5, BAR_H, 470, 360 };
    return opt;
}

static GUI_WindowOpt ButtonsWindowOpt(void)
{
    GUI_WindowOpt opt   = GUI_MakeWindowOpt(BUTTONS_WINDOW_ID, ButtonsWindowContents);
    opt.title           = "Buttons";
    opt.focused_face    = false;
    opt.shape           = (Rectangle){ 300, 120, 340, 240 };
    return opt;
}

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

    splash_texture = LoadTexture(BROKY_AI_ROOT "/imkairos.png");
    GUI_OpenWindowOpt(InputsWindowOpt());
    GUI_Window *input_window = GUI_OpenWindow(INPUT_WINDOW_ID, "Scroll", EGUI_ThemeColor_Gray, NULL, false, InputWindowContents);
    input_window->shape = (Rectangle){ 440, 190, 340, 240 };
    GUI_OpenWindowOpt(ButtonsWindowOpt());
    // Opened last, so it is in front
    GUI_Window *splash = GUI_OpenWindow(SPLASH_WINDOW_ID, "ImKairos", EGUI_ThemeColor_Gray, NULL, true, SplashContents);
    splash->shape = (Rectangle){ 160, BAR_H, 480, 360 };
    bool splash_closing = false;

    while (!WindowShouldClose()) {
        float screen_w = (float)GetScreenWidth();
        float screen_h = (float)GetScreenHeight();
        // Windows stay between the top and bottom bars, so they never cover
        // the controls drawn outside them
        Rectangle window_limits = { 0, BAR_H, screen_w, screen_h - 2 * BAR_H };

        BeginTextureMode(gui_state.buffer);
        ClearBackground(BLANK);     // Closed windows must not stay drawn
        GUI_BeginDraw(EGUI_Cursor_Default);
            // Frame order: windows first, then the controls outside them
            // (drawn over the windows), then GUI_EndDraw draws the overlay
            // they opened over everything
            GUI_UpdateAndDrawWindows(window_limits);
            // Close the splash when the first click ends, so a move started
            // on its title bar finishes before the window is removed
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                splash_closing = true;
            if (splash_closing && !IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                GUI_RemoveWindow(SPLASH_WINDOW_ID);

            GUI_ResetStyleDefaults();   // Windows leave their font and grid set
            // Top bar
            GUI_Button(GUI_MakeBox((Rectangle){ 5, 5, 150, 30 }), "GUI smoke", NULL);
            Rectangle dropdown_top_shape = { 160, 5, 160, 30 };
            GUI_GridReset(dropdown_top_shape);
            GUI_GridForY(30);
            GUI_ButtonMenu(GUI_MakeBox(dropdown_top_shape), &dropdown_top_owner,
                GUI_MenuItemGetSelected(&dropdown_top_items)->label, NULL, DropdownTopContents);
            // Open the window in front, or raise it if it is open
            if (GUI_Button(GUI_MakeBox((Rectangle){ 325, 5, 230, 30 }), "Open Buttons window", NULL))
                GUI_OpenWindowOpt(ButtonsWindowOpt());
            if (GUI_Button(GUI_MakeBox((Rectangle){ 560, 5, 230, 30 }), "Open Inputs window", NULL))
                GUI_OpenWindowOpt(InputsWindowOpt());

            // Bottom bar
            Rectangle dropdown_shape = { 5, screen_h - BAR_H + 5, 160, 30 };
            GUI_GridReset(dropdown_shape);
            GUI_GridForY(30);
            GUI_ButtonMenu(GUI_MakeBox(dropdown_shape), &dropdown_owner,
                GUI_MenuItemGetSelected(&dropdown_items)->label, NULL, DropdownContents);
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

    UnloadTexture(splash_texture);
    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return 0;
}
