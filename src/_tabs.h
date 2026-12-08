#pragma once

#ifndef IDE_SYNTAX_HL
 #include "__core.h"
 #include "_setup.h"
 #include "_grid.h"
 #include "_overlay.h"
 #include "_controls.h"
 #include "_window.h"
#endif

// > SUBMODULE: TABS
// Immediate-mode tabs: the caller owns every description and the selection;
// GUI_TabView runs only the contents callback of the selected tab, in the
// caller's layer (inside a window, or outside the windows), like an overlay
// draw call. Nothing is retained between frames but GUI_Tabs itself.
typedef struct {
    const char      *label;             // NULL: icon only
    Texture2D       *icon;              // NULL: label only
    void            (*contents)(void);  // Draws the tab contents; only the selected tab runs
} GUI_Tab;

typedef struct {
    int             *selected;          // Index of the selected tab, owned by the caller
    int             count;
    const GUI_Tab   *tabs;
    float           scroll;             // Horizontal scroll of the strip when the tabs do not fit
    int             shown;              // Tab whose contents ran last; set by GUI_TabView
} GUI_Tabs;

// > INDEX
float           GUI_TabStripHeight(EGUI_Font font);
void            GUI_DrawTab(GUI_Box box, const GUI_Tab *tab, bool active, bool hover, Rectangle clip);
bool            GUI_TabStrip(GUI_Box box, GUI_Tabs *tabs);
bool            GUI_TabView(GUI_Box box, GUI_Tabs *tabs);
// > IMPLEMENTATION
#ifdef IMPLEMENT_ALL
float GUI_TabStripHeight(EGUI_Font font)
{
    return SnapFloat(GUI_CalcDefaultHeightScaled(font) + 2 * GUI_GetFontSetup(font)->border * GUI_CTX.state->scale);
}

static float GUI_TabWidth(const GUI_Tab *tab, float height, EGUI_Font font)
{
    float border    = GUI_GetFontSetup(font)->border * GUI_CTX.state->scale;
    float icon_w    = tab->icon != NULL ? GUI_GetIconWidthForShape((Rectangle){ 0, 0, 0, height }, border / GUI_CTX.state->scale) : 0;
    float label_w   = tab->label != NULL ? GUI_MeasureAdjustedText(tab->label, font).x + border * 2 : 0;
    return SnapFloat(FloatMax(height, icon_w + label_w + border * 4));
}

// Bevel with the four corner pixels empty (GUI_DrawBorders keeps the bottom ones)
static void GUI_TabBorders(Rectangle shape, Color top_left, Color bottom_right, float border)
{
    DrawRectangleRec((Rectangle){ shape.x + border, shape.y, shape.width - border * 2, border }, top_left);
    DrawRectangleRec((Rectangle){ shape.x, shape.y + border, border, shape.height - border * 2 }, top_left);
    DrawRectangleRec((Rectangle){ shape.x + shape.width - border, shape.y + border, border, shape.height - border * 2 }, bottom_right);
    DrawRectangleRec((Rectangle){ shape.x + border, shape.y + shape.height - border, shape.width - border * 2, border }, bottom_right);
}

// RCT2-like tab: the active one is as tall as the strip and merges with the
// panel under it; the others are lower and darker. `clip` limits the drawing.
void GUI_DrawTab(GUI_Box box, const GUI_Tab *tab, bool active, bool hover, Rectangle clip)
{
    GUI_ThemeColors colors  = GUI_GetThemeColors(box.opt.colors);
    GUI_Theme *theme        = &GUI_CTX.setup->theme;
    float scale             = GUI_CTX.state->scale;
    float border            = SnapFloat(GUI_GetFontSetup(box.opt.font)->border * scale);
    Rectangle shape         = box.shape;
    if (!active) shape = AddRect(shape, 0, border * 2, 0, -border * 2);

    Color fill = active ? colors.bg_color_1 : ColorBrightness(colors.bg_color_2, -theme->color_change);
    if (hover && !active) fill = ColorBrightness(fill, theme->color_change * 2);
    BeginScissorModeRect(clip);
        // Inset as the window background: the top corner pixels stay empty
        DrawRectangleRec(AddRect(shape, border, border, -border * 2, -border), ColorAlpha(fill, theme->bg_alpha));
        GUI_TabBorders(shape, colors.bg_color_0, colors.bg_color_2, border);
        if (active) {   // Open towards the panel: its side borders run down to the panel's
            DrawRectangleRec((Rectangle){ shape.x + border, shape.y + shape.height - border, shape.width - border * 2, border * 2 }, colors.bg_color_1);
            DrawRectangleRec((Rectangle){ shape.x, shape.y + shape.height - border, border, border }, colors.bg_color_0);
            DrawRectangleRec((Rectangle){ shape.x + shape.width - border, shape.y + shape.height - border, border * 2, border * 2 }, colors.bg_color_2);
        }
        if (!active)    // Its dark bottom border reaches both corners, but the panel's left edge
            DrawRectangleRec((Rectangle){ shape.x + (shape.x > clip.x ? 0 : border), shape.y + shape.height - border, shape.width - (shape.x > clip.x ? 0 : border), border }, colors.bg_color_2);
    EndScissorMode();

    float icon_w    = tab->icon != NULL ? GUI_GetIconWidthForShape(shape, border / scale) : 0;
    Vector2 pos     = { shape.x + border * 2, shape.y + border };
    BeginScissorModeRect(RectIntersection(AddRect(shape, border, border, -border * 2, -border * 2), clip));
        if (icon_w > 0)     // As GUI_DrawIcon, without its scissor (it would end this one)
            DrawTextureEx(*tab->icon, Vector2Add(pos, GUI_CTX.setup->icons.icon_delta), 0, icon_w / (float)tab->icon->height, WHITE);
        if (tab->label != NULL)
            GUI_DrawAdjustedTextEx(tab->label, (Vector2){ pos.x + icon_w + (icon_w > 0 ? border : 0), pos.y },
                active ? colors.tx_color_0 : ColorBrightness(colors.tx_color_0, -0.2f), scale, box.opt.font);
    EndScissorMode();
}

// Draws the tabs left to right, clipped to the strip (and the window), scrolled
// by the wheel when they do not fit. Returns true when a click selected a tab.
bool GUI_TabStrip(GUI_Box box, GUI_Tabs *tabs)
{
    Assert(tabs != NULL && tabs->selected != NULL && tabs->count > 0);
    Rectangle strip     = box.shape;
    bool inside_window  = GUI_CTX.temp->window_current_id != GUI_NO_WIN && !GUI_CTX.temp->grid.force_overflow;
    Rectangle clip      = GUI_ControlShapeCut(strip, 0, 0, inside_window);
    int selected        = *tabs->selected;

    // Overflow: the wheel scrolls the strip (not the window), the selected tab stays visible
    float total = 0, selected_x = 0, selected_w = 0;
    for (int i = 0; i < tabs->count; i++) {
        float w = GUI_TabWidth(&tabs->tabs[i], strip.height, box.opt.font);
        if (i == selected) { selected_x = total; selected_w = w; }
        total += w;
    }
    float max_scroll    = FloatMax(0, total - strip.width);
    float wheel         = GetMouseWheelMove();
    if (max_scroll > 0 && wheel != 0 && GUI_CheckCollisionCursorControlWin(clip)) {
        tabs->scroll -= wheel * GUI_SCROLL_SPEED;
        GUI_CTX.temp->window_wheel_child = true;
    } else if (selected != tabs->shown) {
        tabs->scroll = Clamp(tabs->scroll, selected_x + selected_w - strip.width, selected_x);
    }
    tabs->scroll = Clamp(tabs->scroll, 0, max_scroll);

    float x = strip.x - tabs->scroll;
    for (int i = 0; i < tabs->count; i++) {
        float w         = GUI_TabWidth(&tabs->tabs[i], strip.height, box.opt.font);
        Rectangle shape = { SnapFloat(x), strip.y, w, strip.height };
        x += w;
        Rectangle visible = RectIntersection(shape, clip);
        if (visible.width <= 0 || visible.height <= 0) continue;

        GUI_BASE_CONTROL_ACTIVATED(visible);
        if (is_active) *tabs->selected = i;
        GUI_DrawTab((GUI_Box){ shape, box.opt }, &tabs->tabs[i], i == *tabs->selected, is_cursor_over, clip);
    }

    // A light arrow on a dark corner of each side with more tabs
    GUI_ThemeColors colors  = GUI_GetThemeColors(box.opt.colors);
    float border            = SnapFloat(GUI_GetFontSetup(box.opt.font)->border * GUI_CTX.state->scale);
    float size              = SnapFloat(strip.height / 3), cy = strip.y + strip.height / 2;
    float left              = clip.x + border * 2, right = clip.x + clip.width - border * 2;
    Rectangle back          = { 0, strip.y + border * 2, size + border * 4, strip.height - border * 2 };
    Color dark              = ColorBrightness(colors.bg_color_2, -0.3f);
    BeginScissorModeRect(clip);
        if (tabs->scroll > 0) {
            DrawRectangleRec(AddRect(back, clip.x, 0, 0, 0), dark);
            DrawTriangle((Vector2){ left, cy }, (Vector2){ left + size, cy + size / 2 }, (Vector2){ left + size, cy - size / 2 }, colors.tx_color_0);
        }
        if (tabs->scroll < max_scroll) {
            DrawRectangleRec(AddRect(back, clip.x + clip.width - back.width, 0, 0, 0), dark);
            DrawTriangle((Vector2){ right - size, cy - size / 2 }, (Vector2){ right - size, cy + size / 2 }, (Vector2){ right, cy }, colors.tx_color_0);
        }
    EndScissorMode();
    return *tabs->selected != selected;
}

// A tab strip on top of `box` and a panel with the selected tab's contents, on
// a grid reset to the panel; the caller's grid and style are restored, and
// taller contents grow the caller's grid (a window scrolls). When the selection
// changes, the overlay closes, the focus drops and the window scrolls to the top.
bool GUI_TabView(GUI_Box box, GUI_Tabs *tabs)
{
    GUI_GridTemp grid       = GUI_CTX.temp->grid;
    GUI_Opt opt             = GUI_CTX.temp->opt;
    float strip_h           = GUI_TabStripHeight(box.opt.font);
    float border            = SnapFloat(GUI_GetFontSetup(box.opt.font)->border * GUI_CTX.state->scale);
    Rectangle panel         = AddRect(box.shape, 0, strip_h - border, 0, -(strip_h - border));
    GUI_ThemeColors colors  = GUI_GetThemeColors(box.opt.colors);

    GUI_BeginControlScissor();
        DrawRectangleRec(AddRect(panel, border, border, -border * 2, -border * 2), ColorAlpha(colors.bg_color_1, GUI_CTX.setup->theme.bg_alpha));
        GUI_TabBorders(panel, colors.bg_color_0, colors.bg_color_2, border);
        DrawRectangleRec((Rectangle){ panel.x, panel.y, border, border }, colors.bg_color_0);   // Under the tabs: not a corner
    EndScissorMode();
    GUI_TabStrip((GUI_Box){ { box.shape.x, box.shape.y, box.shape.width, strip_h }, box.opt }, tabs);

    bool changed = *tabs->selected != tabs->shown;
    if (changed) {
        if (GUI_CTX.temp->overlay.id_ptr != NULL) GUI_OverlayClose();
        GUI_CTX.temp->control_focus_ptr = NULL;
        GUI_Window *window = GUI_GetWindow(GUI_CTX.temp->window_current_id);
        if (window != NULL) window->scroll_offset = 0;
        tabs->shown = *tabs->selected;
    }

    const GUI_Tab *tab = &tabs->tabs[*tabs->selected];
    if (tab->contents != NULL) {
        GUI_GridReset(AddRect(panel, border, border, -border * 2, -border * 2));
        GUI_CTX.temp->opt = box.opt;
        tab->contents();
        GUI_GridAutoJump();
        float used = strip_h + border * 2 + GUI_CTX.temp->grid.used_height;
        GUI_CTX.temp->grid = grid;
        GUI_CTX.temp->grid.used_height += FloatMax(0, used - box.shape.height);
        GUI_CTX.temp->opt = opt;
    }
    return changed;
}
#endif
