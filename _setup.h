#pragma once

#ifndef GUI_DEFAULT_FONT_ROOT
 #define GUI_DEFAULT_FONT_ROOT NULL
#endif
#ifndef GUI_DEFAULT_ICON_ROOT
 #define GUI_DEFAULT_ICON_ROOT NULL
#endif
#ifndef GUI_ASSET_PATH_MAX
 #define GUI_ASSET_PATH_MAX 1024
#endif

// > SUBMODULE: SETUP
// > INDEX

// > CURSORS
GUI_CursorSetup     GUI_LoadCursorSetupForType(EGUI_Cursor cursor);
GUI_CursorSetup     GUI_LoadCursorSetupForTypeFromRoot(EGUI_Cursor cursor, const char *icon_root);
GUI_CursorSetup*    GUI_GetCursorSetup(void);
// > FONTS
GUI_FontSetup       GUI_LoadFontSetupDefault(EGUI_Font font);
GUI_FontSetup       GUI_LoadFontSetupDefaultFromRoot(EGUI_Font font, const char *font_root);
void                GUI_ReloadFontSetupAsset(EGUI_Font font);
GUI_FontSetup*      GUI_GetFontSetup(EGUI_Font font);
GUI_MenuItems       GUI_GetFontMenuItems(int *selected_value);
GUI_MenuItems       GUI_GetTextureFilterMenuItems(int *selected_value);
const char*         GUI_GetTextureFilterLabel(int texture_filter);
void                GUI_ApplyFontTextureFilter(EGUI_Font font);
Font                GUI_GetFontAsset(EGUI_Font font);
EGUI_Font           GUI_GetFont(void);
void                GUI_SetFont(EGUI_Font font);
// > THEME
GUI_ThemeColors     GUI_LoadThemeColorsDefault(EGUI_ThemeColor color);
GUI_ThemeColors     GUI_MakeThemeColors(Color tx_color_0, Color tx_color_1, Color bg_color_0, Color bg_color_1, Color bg_color_2, Color bg_color_3);
Color               GUI_GenerateThemeColor(float hue, float intensity);
GUI_ThemeColors     GUI_GenerateThemeColors(float hue);
GUI_Theme           GUI_GenerateTheme(void);
GUI_Theme           GUI_GetTheme(void);
GUI_ThemeColors     GUI_GetThemeColors(EGUI_ThemeColor color);
EGUI_ThemeColor     GUI_GetThemeColor(void);
void                GUI_SetThemeColors(EGUI_ThemeColor color);
// > ICONS
GUI_Icons           GUI_LoadIcons(void);
GUI_Icons           GUI_LoadIconsFromRoot(const char *icon_root);
GUI_IconSetup       GUI_MakeIconSetup(GUI_Icons icons);
GUI_Icons*          GUI_GetIcons(void);
Texture2D*          GUI_GetIconTexture(EGUI_Icon icon);
float               GUI_GetIconWidth(void);
float               GUI_GetIconWidthForShape(Rectangle shape, float border);
float               GUI_GetIconSmallWidth(void);
// > COMMON
GUI_Setup           GUI_MakeSetupDefault(void);
GUI_Setup           GUI_LoadSetupFromAssets(GUI_AssetPaths assets);
GUI_Setup           GUI_LoadSetupDefault(void);
void                GUI_UnloadSetup(GUI_Setup *setup);

// > IMPLEMENTATION
#ifdef GUI_IMPLEMENTATION

static bool GUI_AssetPath(char *path, size_t path_size, const char *root, const char *name)
{
    if (path == NULL || path_size == 0 || root == NULL || root[0] == '\0' || name == NULL) {
        return false;
    }

    int written = snprintf(path, path_size, "%s/%s", root, name);
    return written > 0 && (size_t)written < path_size;
}

static Texture2D GUI_LoadTextureFromRoot(const char *root, const char *name)
{
    char path[GUI_ASSET_PATH_MAX] = { 0 };
    return GUI_AssetPath(path, sizeof(path), root, name) ? LoadTexture(path) : (Texture2D){ 0 };
}

// > CURSORS
GUI_CursorSetup GUI_LoadCursorSetupForType(EGUI_Cursor cursor)
{
    return GUI_LoadCursorSetupForTypeFromRoot(cursor, GUI_DEFAULT_ICON_ROOT);
}

GUI_CursorSetup GUI_LoadCursorSetupForTypeFromRoot(EGUI_Cursor cursor, const char *icon_root)
{
    GUI_CursorSetup setup = { 0 };
    GUI_InternalStaticAssert(EGUI_Cursor_Count == 5, update_cursors_here);

    switch (cursor)
    {
        case EGUI_Cursor_AGS:
            // The AGS cursor is a legacy hook configured by Broky or another caller.
            setup.texture                   = (Texture2D){ 0 };
            setup.delta_normalized          = (Vector2){ 0.5f, 0.5f };
            setup.scale                     = 2.0f;
            setup.alpha                     = 1.0f;
            setup.trail_delta_normalized    = (Vector2){ 1.0f, 1.0f };
            setup.additional_cursor         = EGUI_Cursor_None;
            break;

        case EGUI_Cursor_Text:
            setup.texture                   = GUI_LoadTextureFromRoot(icon_root, "pointer_txt.png");
            setup.delta_normalized          = (Vector2){ -1.0f, 0.0f };
            setup.scale                     = 2.0f;
            setup.alpha                     = 0.85f;
            setup.trail_delta_normalized    = (Vector2){ 1.0f, 1.0f };
            setup.additional_cursor         = EGUI_Cursor_Default;
            break;

        case EGUI_Cursor_Resize:
            setup.texture                   = GUI_LoadTextureFromRoot(icon_root, "pointer_resize.png");
            setup.delta_normalized          = (Vector2){ 0.0f, 0.0f };
            setup.scale                     = 2.0f;
            setup.alpha                     = 1.0f;
            setup.trail_delta_normalized    = (Vector2){ 1.0f, 1.0f };
            setup.additional_cursor         = EGUI_Cursor_None;
            break;

        case EGUI_Cursor_Default:
        default:
            setup.texture                   = GUI_LoadTextureFromRoot(icon_root, "pointer.png");
            setup.delta_normalized          = (Vector2){ 0.0f, 0.0f };
            setup.scale                     = 2.0f;
            setup.alpha                     = 1.0f;
            setup.trail_delta_normalized    = (Vector2){ 1.0f, 1.0f };
            setup.additional_cursor         = EGUI_Cursor_None;
            break;

    }

    return setup;
}

GUI_CursorSetup* GUI_GetCursorSetup(void)
{
    EGUI_Cursor cursor = GUI_CTX.temp->cursor;
    return &GUI_CTX.setup->cursors[cursor];
}
// < CURSORS

// > FONTS
static bool GUI_GetFontAssetPath(char *path, size_t path_size, EGUI_Font font, const char *font_root)
{
    switch (font) {
    case EGUI_Font_ShareTech:
        return GUI_AssetPath(path, path_size, font_root, "ShareTech-Regular.ttf");
    case EGUI_Font_Default:
        return GUI_AssetPath(path, path_size, font_root, "unifont-17.0.01.otf");
    case EGUI_Font_GUI:
    default:
        return false;
    }
}

const char* GUI_GetTextureFilterLabel(int texture_filter)
{
    switch (texture_filter) {
    case TEXTURE_FILTER_POINT:
        return "point";
    case TEXTURE_FILTER_TRILINEAR:
        return "trilinear";
    case TEXTURE_FILTER_BILINEAR:
    default:
        return "bilinear";
    }
}

GUI_FontSetup GUI_LoadFontSetupDefault(EGUI_Font font)
{
    return GUI_LoadFontSetupDefaultFromRoot(font, GUI_DEFAULT_FONT_ROOT);
}

GUI_FontSetup GUI_LoadFontSetupDefaultFromRoot(EGUI_Font font, const char *font_root)
{
    GUI_InternalStaticAssert(EGUI_Font_Count == 3, update_fonts_here);
    char asset_path[GUI_ASSET_PATH_MAX] = { 0 };
    bool has_asset = GUI_GetFontAssetPath(asset_path, sizeof(asset_path), font, font_root);

    switch (font) {
    case EGUI_Font_GUI: {
        GUI_FontSetup result = {
            .default_height = 36,
            .border         = 2.0f,
            .scale          = 2.0f,
            .delta          = (Vector2){ 6.0f, 6.0f },
            .custom         = { 0 },
            .texture_filter = TEXTURE_FILTER_BILINEAR,
            .atlas          = { 0 },
            .atlas_reload_size = 0,
            .spacing        = 1.0f,
            .blink_size     = (Vector2){ 1.0f, 30.0f },
            .blink_delta    = (Vector2){ 0.0f, 0.0f },
            .blink_alpha    = 0.95f
        };
        return result;
    }
    case EGUI_Font_ShareTech: {
        GUI_FontSetup result = {
            .default_height = 36,
            .border         = 2.0f,
            .scale          = 1.0f,
            .delta          = (Vector2){ 6.0f, 6.0f },
            .custom         = { 0 },
            .texture_filter = TEXTURE_FILTER_BILINEAR,
            .atlas          = { 0 },
            .atlas_reload_size = 32,
            .spacing        = 1.0f,
            .blink_size     = (Vector2){ 1.0f, 30.0f },
            .blink_delta    = (Vector2){ 0.0f, 0.0f },
            .blink_alpha    = 0.95f
        };
        if (has_asset) {
            result.atlas = GUI_LoadFontAtlasASCII(asset_path, 32);
        }
        if (result.atlas.texture.id != 0) {
            SetTextureFilter(result.atlas.texture, result.texture_filter);
        }
        return result;
    }
    case EGUI_Font_Default:
    default: {
        GUI_FontSetup result = {
            .default_height = 36,
            .border         = 2.0f,
            .scale          = 1.0f,
            .delta          = (Vector2){ 6.0f, 6.0f },
            .custom         = { 0 },
            .texture_filter = TEXTURE_FILTER_BILINEAR,
            .atlas          = { 0 },
            .atlas_reload_size = 0,
            .spacing        = 1.0f,
            .blink_size     = (Vector2){ 1.0f, 30.0f },
            .blink_delta    = (Vector2){ 0.0f, 0.0f },
            .blink_alpha    = 0.95f
        };
        if (has_asset) {
            result.custom = LoadFontEx(asset_path, 16, 0, 0);
        }
        if (result.custom.texture.id != 0) {
            SetTextureFilter(result.custom.texture, result.texture_filter);
        }
        return result;
    }
    } // Switch
}
GUI_FontSetup* GUI_GetFontSetup(EGUI_Font font)
{
    GUI_InternalAssert(font >= 0 && font < EGUI_Font_Count);
    return &GUI_CTX.setup->fonts[font];
}

GUI_MenuItems GUI_GetFontMenuItems(int *selected_value)
{
    static GUI_MenuItem elements[] = {
        { EGUI_Font_Default,   "Default",   EGUI_Icon_None },
        { EGUI_Font_GUI,       "GUI",       EGUI_Icon_None },
        { EGUI_Font_ShareTech, "ShareTech", EGUI_Icon_None },
    };

    return (GUI_MenuItems) {
        .selected_value = selected_value,
        .count = 3,
        .elements = elements,
    };
}

GUI_MenuItems GUI_GetTextureFilterMenuItems(int *selected_value)
{
    static GUI_MenuItem elements[] = {
        { TEXTURE_FILTER_POINT,      "point",      EGUI_Icon_Null },
        { TEXTURE_FILTER_BILINEAR,   "bilinear",   EGUI_Icon_Null },
        { TEXTURE_FILTER_TRILINEAR,  "trilinear",  EGUI_Icon_Null },
    };

    return (GUI_MenuItems) {
        .selected_value = selected_value,
        .count = 3,
        .elements = elements,
    };
}

void GUI_ApplyFontTextureFilter(EGUI_Font font)
{
    GUI_FontSetup *font_setup = GUI_GetFontSetup(font);

    if (font_setup->atlas.texture.id != 0) {
        SetTextureFilter(font_setup->atlas.texture, font_setup->texture_filter);
    }

    if (font_setup->custom.texture.id != 0) {
        SetTextureFilter(font_setup->custom.texture, font_setup->texture_filter);
    }
}

Font GUI_GetFontAsset(EGUI_Font font)
{
    GUI_Setup *setup = GUI_CTX.setup;
    if (setup->fonts[font].custom.texture.id != 0) {
        return setup->fonts[font].custom;
    }

    return GetFontDefault();
}

EGUI_Font GUI_GetFont(void)
{
    return GUI_CTX.temp->opt.font;
}

void GUI_ReloadFontSetupAsset(EGUI_Font font)
{
    GUI_FontSetup *font_setup   = GUI_GetFontSetup(font);
    char asset_path[GUI_ASSET_PATH_MAX] = { 0 };
    bool has_asset = GUI_GetFontAssetPath(
        asset_path, sizeof(asset_path), font, GUI_CTX.setup->assets.font_root);
    bool use_atlas              = font_setup->atlas_reload_size > 0
        || font_setup->atlas.ready
        || font_setup->atlas.texture.id != 0;

    if (use_atlas) {
        int pixel_size = font_setup->atlas_reload_size > 0
            ? font_setup->atlas_reload_size
            : (font_setup->atlas.pixel_size > 0 ? font_setup->atlas.pixel_size : 32);

        if (font_setup->atlas.ready || font_setup->atlas.texture.id != 0) {
            GUI_UnloadFontAtlas(&font_setup->atlas);
        }

        if (has_asset) {
            font_setup->atlas = GUI_LoadFontAtlasASCII(asset_path, pixel_size);
            font_setup->atlas_reload_size = pixel_size;
            if (font_setup->atlas.texture.id != 0) {
                SetTextureFilter(font_setup->atlas.texture, font_setup->texture_filter);
            }
        }
    }

    if (use_atlas == false) {
        if (font_setup->custom.texture.id != 0) {
            UnloadFont(font_setup->custom);
            font_setup->custom = (Font){ 0 };
        }
        if (has_asset) {
            int font_size = 16;
            font_setup->custom = LoadFontEx(asset_path, font_size, 0, 0);
            if (font_setup->custom.texture.id != 0) {
                SetTextureFilter(font_setup->custom.texture, font_setup->texture_filter);
            }
        }
    }
}

void GUI_SetFont(EGUI_Font font)
{
    GUI_CTX.temp->opt.font = font;
}
// < FONTS

float GUI_CalcDefaultHeightScaled(EGUI_Font font)
{
    GUI_Setup* setup = GUI_CTX.setup;
    GUI_State* state = GUI_CTX.state;
    return setup->fonts[font].default_height * state->scale;
}

// > THEME
GUI_ThemeColors GUI_LoadThemeColorsDefault(EGUI_ThemeColor color)
{
    GUI_InternalStaticAssert(EGUI_ThemeColor_Count == 4, update_theme_colors_here);

    switch (color) {
    case EGUI_ThemeColor_Red:
        return GUI_GenerateThemeColors(3.0f);
    case EGUI_ThemeColor_Green:
        return GUI_GenerateThemeColors(97.0f);
    case EGUI_ThemeColor_Abstractica:
        return GUI_MakeThemeColors(
            GUI_InternalMakeColor(153, 155, 163), GUI_InternalMakeColor(150, 149, 150),
            GUI_InternalMakeColor(65,67,72), GUI_InternalMakeColor(43,45,48), GUI_InternalMakeColor(25,26,28), GUI_InternalMakeColor(29,25,30));
    case EGUI_ThemeColor_Gray:
    default:
        return GUI_GenerateThemeColors(180.0f);
    }
}

GUI_ThemeColors GUI_MakeThemeColors(Color tx_color_0, Color tx_color_1,
    Color bg_color_0, Color bg_color_1, Color bg_color_2, Color bg_color_3)
{
    GUI_ThemeColors colors = {
        .tx_color_0 = tx_color_0,
        .tx_color_1 = tx_color_1,
        .bg_color_0 = bg_color_0,
        .bg_color_1 = bg_color_1,
        .bg_color_2 = bg_color_2,
        .bg_color_3 = bg_color_3
    };
    return colors;
}

// Generates a color with a specified hue and interpolated saturation and value.
// Parameters:
//   hue: Hue value in degrees (e.g., 180.0f for cyan).
//   intensity: Interpolation factor [0.0, 1.25] controlling saturation and value .
// Returns:
//   A Raylib Color struct with RGB values (0-255) and full alpha (255).
Color GUI_GenerateThemeColor(float hue, float intensity) {
    // Normalize hue
    hue = fmodf(hue, 360.0f);
    if (hue < 0.0f) hue += 360.0f;

    // Clamp intensity
    if (intensity < 0.0f)  intensity = 0.0f;
    if (intensity > 1.25f) intensity = 1.25f;

    // Interpolation
    float saturation    = 0.13f + intensity * (0.24f - 0.13f); // 0.13 → 0.24
    float value         = 0.89f - intensity * (0.89f - 0.33f); // 0.89 → 0.33

    return ColorFromHSV(hue, saturation, value);
}

GUI_ThemeColors GUI_GenerateThemeColors(float hue)
{
    GUI_ThemeColors colors = {
        .tx_color_0 = GUI_GenerateThemeColor(hue, 0.0f),
        .tx_color_1 = GUI_GenerateThemeColor(hue, 1.15f), // darker than bg_color_3
        .bg_color_0 = GUI_GenerateThemeColor(hue, 0.25f),
        .bg_color_1 = GUI_GenerateThemeColor(hue, 0.5f),
        .bg_color_2 = GUI_GenerateThemeColor(hue, 0.75f),
        .bg_color_3 = GUI_GenerateThemeColor(hue, 1.0f)
    };
    return colors;
}

GUI_Theme GUI_GenerateTheme(void)
{
    GUI_Theme theme = {
        .bg_alpha       = 1.0f,
        .color_change   = 0.05f
    };

    for (int i = 0; i < EGUI_ThemeColor_Count; i++) {
        theme.colors[i] = GUI_LoadThemeColorsDefault((EGUI_ThemeColor)i);
    }

    return theme;
}
GUI_Theme GUI_GetTheme(void)
{
    return GUI_CTX.setup->theme;
}
GUI_ThemeColors GUI_GetThemeColors(EGUI_ThemeColor color)
{
    GUI_InternalAssert(color >= 0 && color < EGUI_ThemeColor_Count);
    return GUI_CTX.setup->theme.colors[color];
}

EGUI_ThemeColor GUI_GetThemeColor(void)
{
    return GUI_CTX.temp->opt.colors;
}

void GUI_SetThemeColors(EGUI_ThemeColor color)
{
    GUI_CTX.temp->opt.colors = color;
}
// < THEME

// > ICONS
GUI_Icons GUI_LoadIcons(void)
{
    return GUI_LoadIconsFromRoot(GUI_DEFAULT_ICON_ROOT);
}

GUI_Icons GUI_LoadIconsFromRoot(const char *icon_root)
{
    GUI_Icons icons = {
        .None           = (Texture2D){0},
        .New            = GUI_LoadTextureFromRoot(icon_root, "new.png"),
        .Open           = GUI_LoadTextureFromRoot(icon_root, "open.png"),
        .Save           = GUI_LoadTextureFromRoot(icon_root, "save.png"),
        .Setup          = GUI_LoadTextureFromRoot(icon_root, "setup.png"),
        .Error          = GUI_LoadTextureFromRoot(icon_root, "error.png"),
        // Face and Dog remain compatibility hooks and are caller-configured.
        .Face           = (Texture2D){ 0 },
        .Dog            = (Texture2D){ 0 },
        .Close          = GUI_LoadTextureFromRoot(icon_root, "close.png"),
        .CloseSmall     = GUI_LoadTextureFromRoot(icon_root, "close-sm.png"),
        .MinimizeSmall  = GUI_LoadTextureFromRoot(icon_root, "minimize-sm.png"),
        .Layouts        = GUI_LoadTextureFromRoot(icon_root, "layouts.png"),
    };
    return icons;
}

GUI_IconSetup GUI_MakeIconSetup(GUI_Icons icons)
{
    GUI_IconSetup setup = {
        .icon_size      = 32,
        .icon_size_sm   = 16,
        .icon_delta     = (Vector2){ 0, 0 },
        .icons          = icons
    };
    return setup;
}

GUI_Icons* GUI_GetIcons(void)
{
    return &GUI_CTX.setup->icons.icons;
}

Texture2D* GUI_GetIconTexture(EGUI_Icon icon)
{
    GUI_Icons *icons = GUI_GetIcons();

    switch (icon) {
    case EGUI_Icon_Null:           return NULL;
    case EGUI_Icon_New:            return &icons->New;
    case EGUI_Icon_Open:           return &icons->Open;
    case EGUI_Icon_Save:           return &icons->Save;
    case EGUI_Icon_Setup:          return &icons->Setup;
    case EGUI_Icon_Error:          return &icons->Error;
    case EGUI_Icon_Face:           return &icons->Face;
    case EGUI_Icon_Dog:            return &icons->Dog;
    case EGUI_Icon_Close:          return &icons->Close;
    case EGUI_Icon_CloseSmall:     return &icons->CloseSmall;
    case EGUI_Icon_MinimizeSmall:  return &icons->MinimizeSmall;
    case EGUI_Icon_Layouts:        return &icons->Layouts;
    case EGUI_Icon_None:
    default:                       return &icons->None;
    }
}

float GUI_GetIconWidth(void)
{
    return GUI_CTX.setup->icons.icon_size * GUI_CTX.state->scale;
}

float GUI_GetIconWidthForShape(Rectangle shape, float border)
{
    return shape.height - border * 2 * GUI_CTX.state->scale;
}

float GUI_GetIconSmallWidth(void)
{
    return GUI_CTX.setup->icons.icon_size_sm * GUI_CTX.state->scale;
}
// < ICONS

// > COMMON
GUI_Setup GUI_MakeSetupDefault(void)
{
    GUI_Setup setup = { 0 };
    setup.theme = GUI_GenerateTheme();
    setup.icons = GUI_MakeIconSetup((GUI_Icons){ 0 });

    for (int i = 0; i < EGUI_Font_Count; i++) {
        setup.fonts[i] = GUI_LoadFontSetupDefaultFromRoot((EGUI_Font)i, NULL);
    }

    for (int i = 1; i < EGUI_Cursor_Count; i++) {
        setup.cursors[i] = GUI_LoadCursorSetupForTypeFromRoot((EGUI_Cursor)i, NULL);
    }
    return setup;
}

GUI_Setup GUI_LoadSetupFromAssets(GUI_AssetPaths assets)
{
    GUI_Setup setup = GUI_MakeSetupDefault();
    setup.assets = assets;

    setup.icons = GUI_MakeIconSetup(GUI_LoadIconsFromRoot(assets.icon_root));
    setup.owns_icons = assets.icon_root != NULL && assets.icon_root[0] != '\0';

    for (int i = 0; i < EGUI_Font_Count; i++) {
        setup.fonts[i] = GUI_LoadFontSetupDefaultFromRoot((EGUI_Font)i, assets.font_root);
        setup.owns_fonts[i] = setup.fonts[i].custom.texture.id != 0
            || setup.fonts[i].atlas.texture.id != 0;
    }

    for (int i = 1; i < EGUI_Cursor_Count; i++) {
        setup.cursors[i] = GUI_LoadCursorSetupForTypeFromRoot((EGUI_Cursor)i, assets.icon_root);
        setup.owns_cursors[i] = setup.cursors[i].texture.id != 0;
    }
    return setup;
}

GUI_Setup GUI_LoadSetupDefault(void)
{
    return GUI_LoadSetupFromAssets((GUI_AssetPaths){
        .font_root = GUI_DEFAULT_FONT_ROOT,
        .icon_root = GUI_DEFAULT_ICON_ROOT
    });
}

void GUI_UnloadSetup(GUI_Setup *setup)
{
    if (setup == NULL) return;

    if (setup->owns_icons) {
        Texture2D *icons[] = {
            &setup->icons.icons.New, &setup->icons.icons.Open,
            &setup->icons.icons.Save, &setup->icons.icons.Setup,
            &setup->icons.icons.Error, &setup->icons.icons.Face,
            &setup->icons.icons.Dog, &setup->icons.icons.Close,
            &setup->icons.icons.CloseSmall, &setup->icons.icons.MinimizeSmall,
            &setup->icons.icons.Layouts
        };
        for (size_t i = 0; i < sizeof(icons) / sizeof(icons[0]); i++) {
            if (icons[i]->id != 0) UnloadTexture(*icons[i]);
        }
    }

    for (int i = 0; i < EGUI_Font_Count; i++) {
        if (!setup->owns_fonts[i]) continue;
        if (setup->fonts[i].atlas.texture.id != 0) {
            GUI_UnloadFontAtlas(&setup->fonts[i].atlas);
        }
        if (setup->fonts[i].custom.texture.id != 0) {
            UnloadFont(setup->fonts[i].custom);
        }
    }

    for (int i = 0; i < EGUI_Cursor_Count; i++) {
        if (setup->owns_cursors[i] && setup->cursors[i].texture.id != 0) {
            UnloadTexture(setup->cursors[i].texture);
        }
    }

    memset(setup, 0, sizeof(*setup));
}
// < COMMON
#endif
