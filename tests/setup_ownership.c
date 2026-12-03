// Asset ownership (task 006): the default setup owns what it loads; GUI_Set*
// assets stay caller-owned. Unloaded texture ids are read from raylib's log.
#define IDE_SYNTAX_HL 0
#define IMPLEMENT_ALL 1
#define STB_TRUETYPE_IMPLEMENTATION
#include <stdarg.h>
#include "3rd/stb_truetype.h"
#include "global.h"
#include "gui.h"
#include "tests/input.h"

static unsigned int unloaded[64];
static int          unloaded_count = 0;

static void RecordUnloads(int level, const char *format, va_list args)
{
    (void)level;
    char text[256];
    vsnprintf(text, sizeof(text), format, args);
    unsigned int id = 0;
    if (sscanf(text, "TEXTURE: [ID %u] Unloaded texture data", &id) == 1 && unloaded_count < 64) {
        unloaded[unloaded_count++] = id;
    }
}

// GL reuses texture ids, so each step clears the list before acting.
static void ClearUnloads(void) { unloaded_count = 0; }

static bool WasUnloaded(unsigned int id)
{
    for (int i = 0; i < unloaded_count; i++) if (unloaded[i] == id) return true;
    return false;
}

static Texture2D CallerTexture(Color color)
{
    return LoadTextureFromImage(GenImageColor(4, 4, color));  // Image leaks; test only
}

int main(void)
{
    InitArtWorkingDirectory();
    SetTraceLogCallback(RecordUnloads);
    SetTraceLogLevel(LOG_INFO);
    InitWindow(800, 450, "GUI test: setup ownership");

    static GUI_State state;  // Unused by the setters, needed by the context
    static GUI_Setup setup;
    static GUI_Temp  temp;
    setup = GUI_LoadSetupDefault();
    temp  = GUI_MakeTempDefault();
    GUI_SetContext(&state, &setup, &temp);

    TEST_Expect("default setup owns its icons, cursors and unifont",
        setup.owned.icons[EGUI_Icon_Dog] && setup.owned.cursors[EGUI_Cursor_Default]
        && setup.owned.fonts[EGUI_Font_Default]);

    unsigned int default_dog = setup.icons.icons.Dog.id;
    Texture2D dog_a = CallerTexture(RED);
    Texture2D dog_b = CallerTexture(BLUE);
    ClearUnloads();
    GUI_SetIconTexture(EGUI_Icon_Dog, dog_a);
    TEST_Expect("replacing a default icon unloads it", WasUnloaded(default_dog));
    TEST_Expect("the caller's icon is used", setup.icons.icons.Dog.id == dog_a.id);
    ClearUnloads();
    GUI_SetIconTexture(EGUI_Icon_Dog, dog_b);
    TEST_Expect("replacing a caller icon does not unload it", !WasUnloaded(dog_a.id));

    unsigned int default_cursor = setup.cursors[EGUI_Cursor_Default].texture.id;
    Texture2D cursor = CallerTexture(GREEN);
    ClearUnloads();
    GUI_SetCursorTexture(EGUI_Cursor_Default, cursor);
    TEST_Expect("replacing a default cursor unloads it", WasUnloaded(default_cursor));

    // Font: a reload must not unload the caller's font
    unsigned int default_font = setup.fonts[EGUI_Font_Default].custom.texture.id;
    Font font = LoadFontEx("art/broky/fnt/VT323.ttf", 16, 0, 0);
    ClearUnloads();
    GUI_SetFontAsset(EGUI_Font_Default, font);
    TEST_Expect("replacing a default font unloads it", WasUnloaded(default_font));
    ClearUnloads();
    GUI_ReloadFontSetupAsset(EGUI_Font_Default);
    TEST_Expect("reloading after a caller font does not unload it", !WasUnloaded(font.texture.id));
    TEST_Expect("the reloaded font is owned by the GUI again",
        setup.owned.fonts[EGUI_Font_Default]
        && setup.fonts[EGUI_Font_Default].custom.texture.id != font.texture.id);

    // ShareTech draws from its atlas; the caller's font replaces it
    unsigned int atlas = setup.fonts[EGUI_Font_ShareTech].atlas.texture.id;
    ClearUnloads();
    GUI_SetFontAsset(EGUI_Font_ShareTech, font);
    TEST_Expect("replacing an atlas font unloads the atlas", WasUnloaded(atlas));
    TEST_Expect("the caller's font is drawn",
        !setup.fonts[EGUI_Font_ShareTech].atlas.ready
        && GUI_GetFontAsset(EGUI_Font_ShareTech).texture.id == font.texture.id);

    CloseWindow();
    return TEST_FAILURES == 0 ? 0 : 1;
}
