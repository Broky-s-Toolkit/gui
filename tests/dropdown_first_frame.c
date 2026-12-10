// A dropdown (GUI_ButtonMenu list) draws its items from the frame it opens:
// the list looks the same on that frame as on the next ones, and the click
// that opened it selects nothing.
#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"
#include "tests/input.h"

#define ROW_H 40

static GUI_State    gui_state;
static GUI_Temp     gui_temp;
static int          menu_owner;
static int          selected        = 0;
static const GUI_MenuItem elements[] = {
    { .value = 0, .label = "Zero" },
    { .value = 1, .label = "One" },
    { .value = 2, .label = "Two" },
};
static GUI_MenuItems items          = { &selected, 3, elements };
static Rectangle    menu_shape      = { 40, 40, 300, ROW_H };

static void MenuContents(void)
{
    Rectangle final_shape;
    GUI_BeginOverlay(false, true);
        GUI_ButtonMenuContents(0, 0, 1, GUI_OverlayColors(), &items, &final_shape);
    GUI_EndOverlay(final_shape);
}

static Image Frame(void)
{
    BeginTextureMode(gui_state.buffer);
    ClearBackground(BLACK);
    GUI_BeginDraw(EGUI_Cursor_Default);
    GUI_ResetStyleDefaults();
        GUI_GridReset(menu_shape);
        GUI_GridForY(ROW_H);
        GUI_ButtonMenu(GUI_MakeBox(menu_shape), &menu_owner, "Menu", NULL, MenuContents);
    GUI_EndDraw();
    EndTextureMode();

    BeginDrawing();
        ClearBackground(BLACK);
    EndDrawing();
    TEST_EndFrame();
    Image image = LoadImageFromTexture(gui_state.buffer.texture);
    ImageFlipVertical(&image);
    return image;
}

// The pixels of the list (the two rows under the button) are the same in both
static bool SameList(Image a, Image b)
{
    for (int y = (int)(menu_shape.y + ROW_H); y < (int)(menu_shape.y + ROW_H * 3); y++)
        for (int x = (int)menu_shape.x; x < (int)(menu_shape.x + menu_shape.width); x++) {
            Color ca = GetImageColor(a, x, y), cb = GetImageColor(b, x, y);
            if (ca.r != cb.r || ca.g != cb.g || ca.b != cb.b) return false;
        }
    return true;
}

int main(void)
{
    InitArtWorkingDirectory();
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(800, 450, "GUI test: a dropdown's first frame");
    SetTargetFPS(60);

    gui_state           = GUI_MakeStateDefault((Vector2){ 800, 450 });
    GUI_Setup gui_setup = GUI_LoadSetupDefault();
    gui_temp            = GUI_MakeTempDefault();
    GUI_SetContext(&gui_state, &gui_setup, &gui_temp);
    UnloadImage(Frame());

    Image closed = Frame();
    TEST_Click((Vector2){ 100, menu_shape.y + ROW_H / 2 });
    Image first = Frame();
    TEST_IN.mouse = (Vector2){ 700, 400 };      // Off the list: no hover in the next frame
    UnloadImage(Frame());
    Image later = Frame();
    TEST_Expect("the menu opens", GUI_OverlayOpenedBy(&menu_owner));
    TEST_Expect("the list is drawn on the first frame", !SameList(first, closed));
    TEST_Expect("as on the next frames", SameList(first, later));
    TEST_Expect("the opening click selects nothing", selected == 0);

    UnloadImage(closed);
    UnloadImage(first);
    UnloadImage(later);
    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return TEST_FAILURES == 0 ? 0 : 1;
}
