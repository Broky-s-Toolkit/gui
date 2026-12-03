// A focused input keeps a selection between an anchor and the caret
// (task 017): GUI_InputSelect sets it, offsets snap to codepoint boundaries,
// moving the caret, editing or clicking clears it, and only the selected
// glyphs are highlighted for forward, backward, empty and full ranges.
#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"
#include "tests/input.h"

// "a" (0), "ñ" (1, 2 bytes), "b" (3), "€" (4, 3 bytes), "c" (7); 8 bytes
#define TEXT "a\xC3\xB1" "b\xE2\x82\xAC" "c"
static const int    starts[]    = { 0, 1, 3, 4, 7, 8 };   // Boundaries
static char         text[16]    = TEXT;
static Rectangle    shape       = { 40, 40, 300, 30 };
static GUI_State    gui_state;
static GUI_Temp     gui_temp;

static void Frame(void)
{
    BeginTextureMode(gui_state.buffer);
    ClearBackground(BLACK);
    GUI_BeginDraw(EGUI_Cursor_Default);
        GUI_Input(GUI_MakeBox(shape), text, text, sizeof(text), EGUI_Input_Text);
    GUI_EndDraw();
    EndTextureMode();

    BeginDrawing();
        ClearBackground(BLACK);
        DrawTextureRec(gui_state.buffer.texture,
            FlipYRec(GetSourceRec(gui_state.buffer.texture)),
            (Vector2){ 0, 0 }, WHITE);
    EndDrawing();
    TEST_EndFrame();
}

static void ExpectRange(const char *name, int anchor, int caret)
{
    GUI_FocusStatus *status = &gui_temp.focus_status;
    char what[128];
    snprintf(what, sizeof(what), "%s: anchor %d caret %d (expected %d %d)",
        name, status->select_anchor, status->blink_cursor, anchor, caret);
    TEST_Expect(what, status->select_anchor == anchor && status->blink_cursor == caret);
}

// Selects, renders a frame with the caret hidden and returns the GUI buffer.
static Image Render(int anchor, int caret)
{
    GUI_InputSelect(text, text, anchor, caret);
    Frame();
    gui_temp.focus_status.blink_state = false;
    gui_temp.focus_status.blink_timer = 0.4f;
    Frame();
    return LoadImageFromTexture(gui_state.buffer.texture);
}

// Pixel at the top row of the glyph between boundaries i and i+1, where the
// selection is drawn and the glyphs have no ink.
static Color GlyphTop(Image image, int i)
{
    GUI_FontSetup *font_setup = GUI_GetFontSetup(EGUI_Font_Default);
    float left  = GUI_InputCaretX(text, starts[i],     EGUI_Font_Default);
    float right = GUI_InputCaretX(text, starts[i + 1], EGUI_Font_Default);
    int   x     = (int)(shape.x + font_setup->border + (left + right) / 2);
    int   y     = (int)(shape.y + font_setup->border + font_setup->blink_delta.y) + 1;
    return GetImageColor(image, x, image.height - 1 - y);   // Render textures are flipped
}

// Every glyph is highlighted exactly when it is inside [anchor, caret).
static void ExpectHighlight(const char *name, int anchor, int caret)
{
    Image plain    = Render(caret, caret);
    Image selected = Render(anchor, caret);
    int   from     = IntMin(anchor, caret);
    int   to       = IntMax(anchor, caret);
    for (int i = 0; i < 5; i++) {
        Color a       = GlyphTop(plain, i);
        Color b       = GlyphTop(selected, i);
        bool  changed = a.r != b.r || a.g != b.g || a.b != b.b;
        bool  inside  = starts[i] >= from && starts[i + 1] <= to;
        char  what[96];
        snprintf(what, sizeof(what), "%s: glyph at %d %s", name, starts[i],
            inside ? "highlighted" : "not highlighted");
        TEST_Expect(what, changed == inside);
    }
    UnloadImage(plain);
    UnloadImage(selected);
}

int main(void)
{
    InitArtWorkingDirectory();
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(800, 450, "GUI test: input selection");
    SetTargetFPS(60);

    gui_state           = GUI_MakeStateDefault((Vector2){ 800, 450 });
    GUI_Setup gui_setup = GUI_LoadSetupDefault();
    gui_temp            = GUI_MakeTempDefault();
    GUI_SetContext(&gui_state, &gui_setup, &gui_temp);

    // Model
    GUI_InputSelect(text, text, 1, 7);  Frame();    ExpectRange("forward",  1, 7);
    GUI_InputSelect(text, text, 7, 1);  Frame();    ExpectRange("backward", 7, 1);
    GUI_InputSelect(text, text, 3, 3);  Frame();    ExpectRange("empty",    3, 3);
    GUI_InputSelect(text, text, 0, 8);  Frame();    ExpectRange("full",     0, 8);
    GUI_InputSelect(text, text, 2, 6);  Frame();    ExpectRange("inside multibyte", 1, 4);
    GUI_InputSelect(text, text, -3, 99); Frame();   ExpectRange("out of range", 0, 8);

    GUI_InputSelect(text, text, 1, 7);  Frame();
    TEST_Key(KEY_RIGHT);                Frame();    ExpectRange("Right clears", 8, 8);
    GUI_InputSelect(text, text, 1, 7);  Frame();
    TEST_Key(KEY_HOME);                 Frame();    ExpectRange("Home clears", 0, 0);
    GUI_InputSelect(text, text, 8, 3);  Frame();
    TEST_Type("x");                     Frame();    ExpectRange("typing clears", 4, 4);
    strcpy(text, TEXT);
    GUI_InputSelect(text, text, 1, 7);  Frame();
    TEST_Click((Vector2){ shape.x + 1, shape.y + 1 }); Frame(); ExpectRange("click clears", 0, 0);

    // Drawing
    ExpectHighlight("forward",  1, 7);
    ExpectHighlight("backward", 7, 1);
    ExpectHighlight("empty",    3, 3);
    ExpectHighlight("full",     0, 8);

    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return TEST_FAILURES == 0 ? 0 : 1;
}
