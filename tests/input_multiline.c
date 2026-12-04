// Multiline input (task 023): Enter inserts a newline, also over a
// selection and not past the capacity; Backspace and Delete join lines; a
// paste keeps its newlines. A single-line input keeps ignoring Enter and drops
// pasted newlines. The caret is drawn on its own line.
#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"
#include "tests/input.h"

static char         lines[16];                  // Up to 15 bytes
static char         single[16];
static Rectangle    lines_shape     = { 40, 40, 300, 120 };
static Rectangle    single_shape    = { 40, 200, 300, 30 };
static GUI_State    gui_state;
static GUI_Temp     gui_temp;

static void Frame(void)
{
    BeginTextureMode(gui_state.buffer);
    ClearBackground(BLACK);
    GUI_BeginDraw(EGUI_Cursor_Default);
        GUI_Input(GUI_MakeBox(lines_shape),  lines,  lines,  sizeof(lines),  EGUI_Input_Multiline);
        GUI_Input(GUI_MakeBox(single_shape), single, single, sizeof(single), EGUI_Input_Text);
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

// Resets `buffer` and focuses its input with the caret at `caret`.
static void Focus(char *buffer, const char *value, Rectangle shape, int caret)
{
    strcpy(buffer, value);
    TEST_Click((Vector2){ shape.x + 5, shape.y + 15 });
    Frame();
    gui_temp.focus_status.select_anchor = caret;
    gui_temp.focus_status.blink_cursor  = caret;
}

static void Type(const char *typed) { TEST_Type(typed); Frame(); }
static void Key(int key)            { TEST_Key(key);    Frame(); }

static void ExpectCaret(const char *name, int caret)
{
    GUI_FocusStatus *status = &gui_temp.focus_status;
    char what[128];
    snprintf(what, sizeof(what), "%s: anchor %d caret %d (expected %d)",
        name, status->select_anchor, status->blink_cursor, caret);
    TEST_Expect(what, status->select_anchor == caret && status->blink_cursor == caret);
}

int main(void)
{
    InitArtWorkingDirectory();
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(800, 450, "GUI test: multiline input");
    SetTargetFPS(60);

    gui_state           = GUI_MakeStateDefault((Vector2){ 800, 450 });
    GUI_Setup gui_setup = GUI_LoadSetupDefault();
    gui_temp            = GUI_MakeTempDefault();
    GUI_SetContext(&gui_state, &gui_setup, &gui_temp);

    // Enter and keypad Enter insert a newline
    Focus(lines, "", lines_shape, 0);
    Type("ab"); Key(KEY_ENTER); Type("cd"); Key(KEY_KP_ENTER); Type("e");
    TEST_ExpectString("type lines", lines, "ab\ncd\ne");
    ExpectCaret("type lines", 7);

    // Backspace at the start of a line joins it with the previous one
    Focus(lines, "ab\ncd", lines_shape, 3);
    Key(KEY_BACKSPACE);
    TEST_ExpectString("backspace joins", lines, "abcd");
    ExpectCaret("backspace joins", 2);

    // Delete at the end of a line joins the next one
    Focus(lines, "ab\ncd", lines_shape, 2);
    Key(KEY_DELETE);
    TEST_ExpectString("delete joins", lines, "abcd");
    ExpectCaret("delete joins", 2);

    // A selection across a newline is erased whole
    Focus(lines, "ab\ncd", lines_shape, 4);
    gui_temp.focus_status.select_anchor = 1;
    Key(KEY_BACKSPACE);
    TEST_ExpectString("erase across lines", lines, "ad");
    ExpectCaret("erase across lines", 1);

    // Enter replaces the selection
    Focus(lines, "abcd", lines_shape, 3);
    gui_temp.focus_status.select_anchor = 1;
    Key(KEY_ENTER);
    TEST_ExpectString("enter over selection", lines, "a\nd");
    ExpectCaret("enter over selection", 2);

    // A full buffer drops the newline
    Focus(lines, "0123456789abcde", lines_shape, 5);
    Key(KEY_ENTER);
    TEST_ExpectString("enter when full", lines, "0123456789abcde");
    ExpectCaret("enter when full", 5);

    // A paste keeps its newlines
    Focus(lines, "", lines_shape, 0);
    TEST_SetClipboard("x\ny\nz");
    TEST_HoldKey(KEY_LEFT_CONTROL); Key(KEY_V); TEST_ReleaseKeys();
    TEST_ExpectString("paste lines", lines, "x\ny\nz");
    ExpectCaret("paste lines", 5);

    // The caret is drawn on its line: same x as the start of the text, one
    // line lower per newline
    Focus(lines, "abc\nd", lines_shape, 4);
    EGUI_Font font = GUI_GetFont();
    TEST_Expect("caret x at line start",
        GUI_InputCaretX(lines, 4, font) == GUI_InputCaretX(lines, 0, font));
    TEST_Expect("caret x inside a line",
        GUI_InputCaretX(lines, 5, font) == GUI_InputCaretX("d", 1, font));
    TEST_Expect("caret y on line 0", GUI_InputCaretY(lines, 3, font) == 0.0f);
    TEST_Expect("caret y on line 1", GUI_InputCaretY(lines, 4, font) > 0.0f);
    TEST_Expect("caret y on line 2",
        GUI_InputCaretY("a\nb\nc", 4, font) == 2.0f * GUI_InputCaretY(lines, 4, font));

    // A single-line input ignores Enter and drops pasted newlines
    Focus(single, "ab", single_shape, 1);
    Key(KEY_ENTER); Key(KEY_KP_ENTER);
    TEST_ExpectString("single enter", single, "ab");
    ExpectCaret("single enter", 1);
    TEST_SetClipboard("x\ny");
    TEST_HoldKey(KEY_LEFT_CONTROL); Key(KEY_V); TEST_ReleaseKeys();
    TEST_ExpectString("single paste", single, "axyb");

    GUI_UnloadSetup(&gui_setup);
    GUI_UnloadState(&gui_state);
    CloseWindow();
    return TEST_FAILURES == 0 ? 0 : 1;
}
