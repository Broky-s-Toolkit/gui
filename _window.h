#pragma once


// > SUBMODULE: WINDOW
// > INDEX
Rectangle       GUI_MakeWorkspace(void);
GUI_Window      GUI_MakeEmptyWindow(void);

// > WINDOW CONTROLS
void GUI_WindowMenuOverlay(void);
void GUI_WindowButtonPanel(GUI_Window* window, EGUI_Font font);
void GUI_WindowEndingPanel(GUI_Window* window, EGUI_Font font);
void GUI_DrawWindow(GUI_Window* window,  EGUI_ControlStatus status, EGUI_Font font);
void GUI_UpdateAndDrawWindow(GUI_Window *window, Rectangle limits);

// > WINDOW RUNTIME
void            GUI_CleanAndPrepareZIndex(void);
void            GUI_UpdateAndDrawWindows(Rectangle limits);
// > WINDOW STATE
GUI_Window*     GUI_OpenWindow(
                    int id, const char *title, EGUI_ThemeColor colors,
                    Texture2D *icon, bool focused_face, void (*contents)(GUI_Window*));
void            GUI_RemoveWindow(int id);
void            GUI_WindowRestore(GUI_Window *window);
void            GUI_WindowMinimize(GUI_Window *window);
void            GUI_WindowMaximize(GUI_Window *window);
void            GUI_WindowDock(GUI_Window *window, EGUI_WindowPlacement placement);
void            GUI_WindowFloat(GUI_Window *window);
void            GUI_WindowApplyPlacement(GUI_Window *window, Rectangle limits);

GUI_Window*     GUI_GetWindow(int id);
GUI_Window*     GUI_GetWindowByZindex(int z);
void            GUI_ForceZindex(int win_id);

Rectangle       GUI_GetWindowTitle(Rectangle shape);
Rectangle       GUI_GetWindowPanel(Rectangle shape);
Rectangle       GUI_GetWindowBottom(Rectangle shape);
void            GUI_WindowUpdateShapeForContent(GUI_Window *window);

// > IMPLEMENTATION
#ifdef GUI_IMPLEMENTATION

// > CONSTRUCTORS
Rectangle GUI_MakeWorkspace(void)
{
    Rectangle workspace = {
        0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()
    };
    return workspace;
}

GUI_Window GUI_MakeEmptyWindow(void)
{
    GUI_Window window = {
        .id             = 0,
        .shape          = (Rectangle){ 0, 0, 0, 0 },
        .floating_shape = (Rectangle){ 0, 0, 0, 0 },
        .colors         = EGUI_ThemeColor_Gray,
        .placement      = EGUI_WindowPlacement_Floating,
        .placement_before_minimize = EGUI_WindowPlacement_Floating,
        .title          = NULL,
        .icon           = NULL,
        .scroll_offset  = 0.0f,
        .focused_face   = true,
        .workspace      = (Rectangle) {0, 0, 0, 0},
        .content_height = 0.0f,
        .contents       = NULL,
    };
    return window;
}
// < END CONSTRUCTORS

// > WINDOW CONTROLS
static bool GUI_WindowPanelButton(
    GUI_Window *window, Rectangle shape, Texture2D *icon, EGUI_ThemeColor colors)
{
    bool is_target = GUI_CTX.state->z_index[0] == window->id
        && GUI_IsCurrentWindowTarget(window->id)
        && !GUI_IsCursorOverOverlay();
    bool is_cursor_over = is_target
        && CheckCollisionPointRec(GUI_CTX.temp->cursor_current, shape);
    bool is_active = is_cursor_over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    EGUI_ControlStatus status = is_cursor_over
        ? (IsMouseButtonDown(MOUSE_BUTTON_LEFT)
            ? EGUI_ControlStatus_Focused
            : EGUI_ControlStatus_Collide)
        : EGUI_ControlStatus_Default;

    GUI_DrawButton(GUI_MakeBoxColor(shape, colors), "", icon, status);
    if (is_cursor_over) GUI_CTX.temp->cursor_over_gui = true;
    return is_active;
}

static void GUI_WindowMenuActionButton(
    GUI_Window *window, Rectangle shape, const char *label, EGUI_WindowPlacement placement)
{
    if (!GUI_Button(GUI_MakeBoxColor(shape, GUI_OverlayColors()), label, NULL)) return;

    switch (placement) {
    case EGUI_WindowPlacement_Minimized:
        GUI_WindowMinimize(window);
        break;
    case EGUI_WindowPlacement_Maximized:
        GUI_WindowMaximize(window);
        break;
    case EGUI_WindowPlacement_Floating:
        GUI_WindowFloat(window);
        break;
    default:
        GUI_WindowDock(window, placement);
        break;
    }
}

void GUI_WindowMenuOverlay(void)
{
    GUI_Window *window = (GUI_Window *)GUI_CTX.temp->overlay.id_ptr;
    if (window == NULL || window->id == GUI_NO_WIN) {
        GUI_OverlayClose();
        return;
    }

    float scale = GUI_CTX.state->scale;
    float row_height = GUI_CalcDefaultHeightScaled(EGUI_Font_Default);
    float menu_width = 180.0f * scale;
    Rectangle panel = GUI_GetWindowPanel(window->shape);
    Rectangle screen = GUI_InternalGetScreenRect();
    int rows = window->placement == EGUI_WindowPlacement_Floating ? 7 : 8;
    Rectangle menu = {
        Clamp(panel.x + panel.width - menu_width, screen.x,
            screen.x + screen.width - menu_width),
        panel.y + panel.height,
        menu_width,
        row_height * (float)rows
    };
    if (menu.y + menu.height > screen.y + screen.height) {
        menu.y = panel.y - menu.height;
    }

    GUI_BeginOverlay(true, false);
    GUI_SetFont(EGUI_Font_Default);
    GUI_DrawShadow(menu);

    int row = 0;
    Rectangle item = { menu.x, menu.y, menu.width, row_height };
    if (window->placement == EGUI_WindowPlacement_Minimized) {
        if (GUI_Button(GUI_MakeBoxColor(item, GUI_OverlayColors()), "Restore", NULL)) {
            GUI_WindowRestore(window);
        }
    } else {
        GUI_WindowMenuActionButton(window, item, "Minimize", EGUI_WindowPlacement_Minimized);
    }
    row++;

    item.y = menu.y + row_height * (float)row++;
    if (window->placement == EGUI_WindowPlacement_Maximized) {
        if (GUI_Button(GUI_MakeBoxColor(item, GUI_OverlayColors()), "Restore", NULL)) {
            GUI_WindowRestore(window);
        }
    } else {
        GUI_WindowMenuActionButton(window, item, "Maximize", EGUI_WindowPlacement_Maximized);
    }

    if (window->placement != EGUI_WindowPlacement_Floating) {
        item.y = menu.y + row_height * (float)row++;
        GUI_WindowMenuActionButton(window, item, "Float", EGUI_WindowPlacement_Floating);
    }

    static const struct {
        const char *label;
        EGUI_WindowPlacement placement;
    } dock_items[] = {
        { "Dock left",   EGUI_WindowPlacement_DockLeft },
        { "Dock right",  EGUI_WindowPlacement_DockRight },
        { "Dock top",    EGUI_WindowPlacement_DockTop },
        { "Dock bottom", EGUI_WindowPlacement_DockBottom },
        { "Dock fill",   EGUI_WindowPlacement_DockFill }
    };
    for (size_t i = 0; i < sizeof(dock_items) / sizeof(dock_items[0]); i++) {
        item.y = menu.y + row_height * (float)row++;
        GUI_WindowMenuActionButton(
            window, item, dock_items[i].label, dock_items[i].placement);
    }

    GUI_EndOverlay(menu);
}

void GUI_WindowButtonPanel(GUI_Window* window, EGUI_Font font)
{
    GUI_Icons *icons            = GUI_GetIcons();
    GUI_FontSetup *font_setup   = GUI_GetFontSetup(font);

    float border                = font_setup->border;
    float scale                 = GUI_CTX.state->scale;
    float icon_sm_width         = GUI_GetIconSmallWidth();

    Rectangle shape_panel       = GUI_GetWindowPanel(window->shape);
    Vector2 position_button     = (Vector2) { shape_panel.x + border * scale, shape_panel.y };

    Rectangle menu_shape = {
        position_button.x, position_button.y, icon_sm_width, icon_sm_width
    };
    Rectangle close_shape = menu_shape;
    close_shape.x += icon_sm_width + border * scale;

    bool menu_open = GUI_OverlayOpenedBy(window);
    bool menu_clicked = GUI_WindowPanelButton(
        window, menu_shape, &icons->MinimizeSmall, window->colors);
    if (menu_clicked) {
        if (menu_open) GUI_OverlayClose();
        else GUI_OverlayOpenFor(window);
    }
    if (GUI_OverlayOpenedBy(window)) {
        GUI_OverlaySetDrawCall(menu_clicked, window->colors, GUI_WindowMenuOverlay);
    }

    if (GUI_WindowPanelButton(window, close_shape, &icons->CloseSmall, window->colors)) {
        GUI_RemoveWindow(window->id);
    }
}

void GUI_WindowEndingPanel(GUI_Window* window, EGUI_Font font)
{
    GUI_FontSetup *font_setup   = GUI_GetFontSetup(font);
    GUI_ThemeColors colors      = GUI_GetThemeColors(window->colors);

    float border        = font_setup->border;
    float scale         = GUI_CTX.state->scale;

    Rectangle shape_bottom   = GUI_GetWindowBottom(window->shape);
    DrawRectangleRec((Rectangle) {
        shape_bottom.x + border * scale,
        shape_bottom.y,
        shape_bottom.width - border * scale * 2,
        border * scale
    }, colors.bg_color_2);
    DrawRectangleRec((Rectangle) {
        shape_bottom.x + border * scale,
        shape_bottom.y + border * scale,
        shape_bottom.width - border * scale * 2,
        border * scale
    }, colors.bg_color_0);
}

void GUI_DrawWindow(GUI_Window* window,  EGUI_ControlStatus status, EGUI_Font font)
{
    GUI_State       *state          = GUI_CTX.state;
    GUI_FontSetup   *font_setup     = GUI_GetFontSetup(font);

    Rectangle        shape          = window->shape;
    Rectangle        shape_title    = GUI_GetWindowTitle(window->shape);
    Rectangle        shape_panel    = GUI_GetWindowPanel(window->shape);
    GUI_ThemeColors  colors         = GUI_GetThemeColors(window->colors);
    GUI_Theme        *theme         = &GUI_CTX.setup->theme;

    float border        = font_setup->border;
    float scale         = state->scale;
    float color_change  = theme->color_change;
    float bg_alpha      = theme->bg_alpha;

    // Background
    DrawRectangleRec((Rectangle){shape.x + border * scale, shape.y + border * scale, shape.width - border * scale, shape.height - 2 * border * scale}, ColorAlpha(colors.bg_color_1, bg_alpha));
    GUI_DrawBorders(shape, colors.bg_color_0, colors.bg_color_2, border * scale, true);

    if (status == EGUI_ControlStatus_Default) {
        DrawRectangleRec(shape_title, ColorAlpha(colors.bg_color_2, bg_alpha));
        GUI_DrawBorders(shape_title, colors.bg_color_2, colors.bg_color_0, border * scale, false);
    } if (status == EGUI_ControlStatus_Focused) {
        DrawRectangleRec(shape_title, ColorAlpha(ColorBrightness(colors.bg_color_3, -color_change), bg_alpha));
        GUI_DrawBorders(shape_title, colors.bg_color_2, colors.bg_color_0, border * scale, false);
        GUI_DrawBorders(shape, colors.bg_color_0, ColorBrightness(colors.bg_color_3,-color_change), border * scale, true);
    } if (status == EGUI_ControlStatus_Collide) {
        DrawRectangleRec(shape_title, ColorAlpha(ColorBrightness(colors.bg_color_3, color_change), bg_alpha));
        GUI_DrawBorders(shape_title, colors.bg_color_2, colors.bg_color_0, border * scale, false);
        GUI_DrawBorders(shape, colors.bg_color_0, ColorBrightness(colors.bg_color_3, color_change), border * scale, true);
    }

    bool reserve_icon_space = window->icon != NULL || (status == EGUI_ControlStatus_Focused && window->focused_face);
    float icon_w = reserve_icon_space ? GUI_GetIconWidth() : 0;

    Rectangle title_text_shape = shape_title;
    title_text_shape.width = GUI_InternalFloatMax(
        0.0f, title_text_shape.width - shape_panel.width);
    GUI_BeginInnerControlScissor(title_text_shape, border, scale);
        GUI_DrawAdjustedTextEx(window->title,
            (Vector2) { shape_title.x + icon_w + (border) * scale, shape_title.y + (border) * scale },
            colors.tx_color_0, scale, EGUI_Font_GUI);
    EndScissorMode();

    Vector2 icon_position = { shape_title.x + border * scale, shape_title.y + border * scale };
    if (window->icon != NULL && icon_w > 0) {
        GUI_Icon(window->icon, GUI_MakePin(icon_position, icon_w), WHITE);
    }
    if (status == EGUI_ControlStatus_Focused && icon_w > 0 && window->focused_face) {
        GUI_Face(GUI_MakePin((Vector2) { shape_title.x + border * scale, shape_title.y + border * scale }, icon_w));
    }

    // Vertical scroll
    // Scrollbar
    Rectangle workspace = window->workspace;
    if (window->placement != EGUI_WindowPlacement_Minimized
        && workspace.height < window->content_height) {
        float ratio = workspace.height / window->content_height;
        float bar_h = ratio * workspace.height;
        float bar_y = workspace.y + (window->scroll_offset / window->content_height) * workspace.height;

        DrawRectangleRec((Rectangle){
            workspace.x + workspace.width,
            workspace.y,
            border * scale * 3,
            workspace.height
        }, colors.bg_color_2);
        DrawRectangleRec((Rectangle){
            workspace.x + workspace.width + border * scale,
            bar_y,
            border * scale,
            bar_h
        }, colors.tx_color_0);
    }

    #if GUI_DEBUG == 1
    GUI_InternalDrawDebugRect(shape_bottom, ColorAlpha(YELLOW, 0.85f));
    GUI_InternalDrawDebugRect(shape_title, ColorAlpha(WHITE, 0.75f));
    GUI_InternalDrawDebugRect(shape_panel, ColorAlpha(RED, 0.85f));
    GUI_InternalDrawDebugRect(GUI_GetWindowWorkspace(window), ColorAlpha(GREEN, 0.25f));
    #endif
}

void GUI_UpdateAndDrawWindow(GUI_Window *window, Rectangle limits)
{
    GUI_WindowApplyPlacement(window, limits);

    EGUI_Font font          = EGUI_Font_GUI;
    Rectangle shape_title   = GUI_GetWindowTitle(window->shape);
    Rectangle shape_panel   = GUI_GetWindowPanel(window->shape);
    Rectangle shape_bottom  = GUI_GetWindowBottom(window->shape);
    Vector2 mouse           = GUI_CTX.temp->cursor_current;

    // Conditions
    bool no_window_action       = GUI_CTX.temp->window_current_action == EGUI_WindowAction_None;
    bool is_window_target       = GUI_IsCurrentWindowTarget(window->id);
    bool is_cursor_overlay      = GUI_IsCursorOverOverlay();
    bool is_focusable           = no_window_action && is_window_target && is_cursor_overlay == false;
    bool is_cursor_over         = CheckCollisionPointRec(mouse, window->shape);
    bool is_cursor_over_panel   = is_focusable && CheckCollisionPointRec(mouse, shape_panel);
    bool is_cursor_over_title   = is_focusable && CheckCollisionPointRec(mouse, shape_title) && !is_cursor_over_panel;
    bool can_move               = window->placement == EGUI_WindowPlacement_Floating
                                || window->placement == EGUI_WindowPlacement_Minimized;
    bool can_resize             = window->placement == EGUI_WindowPlacement_Floating;
    bool is_cursor_over_bottom  = can_resize && is_focusable
                                && CheckCollisionPointRec(mouse, shape_bottom);
    bool just_interacted        = is_cursor_over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool is_z_priority          = GUI_CTX.state->z_index[0] == window->id;

    // Update cursor_over_gui
    if (is_cursor_over) GUI_CTX.temp->cursor_over_gui = true;

    // Focus?
    if (is_focusable && just_interacted && is_z_priority) {
        GUI_CTX.temp->window_current_action =   can_move && is_cursor_over_title
                                                                            ? EGUI_WindowAction_Moving :
                                                is_cursor_over_bottom   ? EGUI_WindowAction_Resizing
                                                                        : EGUI_WindowAction_None;
    }

    if (is_cursor_over_bottom || GUI_CTX.temp->window_current_action == EGUI_WindowAction_Resizing) {
        GUI_CTX.temp->cursor = EGUI_Cursor_Resize;
    }

    // Active
    if (is_z_priority) {
        bool is_mouse_down = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        if (is_mouse_down == false) {
            GUI_CTX.temp->window_current_action = EGUI_WindowAction_None;
        } else {
            // Movement
            if (GUI_CTX.temp->window_current_action == EGUI_WindowAction_Moving) {
                Vector2 mouse_current_valid     = GUI_InternalLimitVector2Rect(GUI_CTX.temp->cursor_current, limits);
                Vector2 mouse_last_valid        = GUI_InternalLimitVector2Rect(GUI_CTX.temp->cursor_last, limits);
                Vector2 displacement            = Vector2Subtract(mouse_current_valid, mouse_last_valid);

                window->shape.x += displacement.x;
                window->shape.y += displacement.y;
            }
            // Resizing
            if (GUI_CTX.temp->window_current_action == EGUI_WindowAction_Resizing) {
                Vector2 mouse_valid     = GUI_InternalLimitVector2Rect(GUI_CTX.temp->cursor_current, limits);
                Rectangle min_size      = GUI_MIN_WIN_RECT;
                window->shape.width     = GUI_InternalFloatMax(mouse_valid.x - window->shape.x, min_size.width);
                window->shape.height    = GUI_InternalFloatMax(mouse_valid.y - window->shape.y, min_size.height);
            }
            GUI_CTX.temp->cursor_over_gui = GUI_CTX.temp->window_current_action != EGUI_WindowAction_None;
        }
    }

    // Limit / update shapes
    window->shape   = GUI_InternalLimitRect(window->shape, limits);
    if (window->placement == EGUI_WindowPlacement_Floating) {
        window->floating_shape = window->shape;
    }
    shape_title     = GUI_GetWindowTitle(window->shape);
    shape_panel     = GUI_GetWindowPanel(window->shape);
    shape_bottom    = GUI_GetWindowBottom(window->shape);

    // Workspace
    // Update
    GUI_FontSetup *font_setup   = GUI_GetFontSetup(font);
    float border                = font_setup->border;
    float scale                 = GUI_CTX.state->scale;
    Rectangle workspace         = (Rectangle){
        .x      = shape_title.x,
        .y      = shape_title.y + shape_title.height + (shape_title.y - window->shape.y),
        .width  = window->shape.width - (shape_title.x - window->shape.x ) * 3,
        .height = window->shape.height - shape_title.height - (shape_title.y - window->shape.y) - border * scale - shape_bottom.height
    };
    // Vertical scroll
    // Scrollbar
    bool vertical_scroll  = window->placement != EGUI_WindowPlacement_Minimized
                          && workspace.height < window->content_height;
    if (vertical_scroll == false) {
        window->scroll_offset = 0;
    } else {
        workspace.width -= border * scale * 3; // Reserve some space
        if (is_cursor_over) {
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) window->scroll_offset -= wheel * GUI_SCROLL_SPEED;
        }
        window->scroll_offset = Clamp(window->scroll_offset, 0, window->content_height - workspace.height);
    }
    window->workspace = workspace;

    // Draw
    EGUI_ControlStatus status =     is_z_priority           ? EGUI_ControlStatus_Focused :
                                    is_cursor_over_title    ? EGUI_ControlStatus_Collide : EGUI_ControlStatus_Default;
    GUI_DrawWindow(window, status, font);

    // Window panels
    GUI_WindowButtonPanel(window, font);
    if (window->placement != EGUI_WindowPlacement_Minimized) {
        GUI_WindowEndingPanel(window, font);
    }
}
// < END WINDOW CONTROLS

// > WINDOW RUNTIME
void GUI_CleanAndPrepareZIndex(void)
{
    GUI_State* state = GUI_CTX.state;

    // Remove unused window ids
    for (int j = 0; j < GUI_MAX_OPEN_WINS; ++j) {
        int id = state->z_index[j];
        if (id == 0)
            continue;

        bool found_id = false;
        for (int i = 0; i < GUI_MAX_OPEN_WINS; ++i) {
            GUI_Window* window = &state->window_s[i];
            if (window->id == id) {
                found_id = true;
                break;
            }
        }

        if (found_id == false) {
            state->z_index[j] = 0; // Clean
        }
    }

    // Grant that all window_s are in the z-index
    for (int i = 0; i < GUI_MAX_OPEN_WINS; i++) {
        GUI_Window* window = &state->window_s[i];
        if (window->id == 0)
            continue;

        int first_zero = -1;
        bool found_id = false;
        for (int j = 0; j < GUI_MAX_OPEN_WINS; ++j) {
            if (state->z_index[j] == window->id){
                found_id = true;
                break;
            }
            if (state->z_index[j] == 0 && first_zero < 0) {
                first_zero = j;
            }
        }
        if (found_id == false) {
            state->z_index[first_zero] = window->id;
        }
    }
}

void GUI_UpdateAndDrawWindows(Rectangle limits)
{
    GUI_State *state        = GUI_CTX.state;

    GUI_CleanAndPrepareZIndex();

    // This variable allows to set force the z_index during the current frame
    bool is_cursor_overlay = GUI_IsCursorOverOverlay();
    bool force_z_index      = state->force_z_index > 0;
    bool interacting        = !force_z_index
                                && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                                && is_cursor_overlay == false;

    if (interacting || force_z_index) {
        // Find ID
        int interacted_id       = state->force_z_index;
        bool forcing_z_index    = state->force_z_index > 0;
        // Restore state values -> z-index is being updated
        state->force_z_index = 0;

        int current_zindex  = -1;
        for (int j = 0; j < GUI_MAX_OPEN_WINS; ++j) {
            int id = state->z_index[j];
            if (id == 0) continue;

            GUI_Window* window = GUI_GetWindow(id);
            if (window == NULL) continue;

            bool find_window    = forcing_z_index && interacted_id == window->id;
            bool check_window   = !forcing_z_index && CheckCollisionPointRec(GUI_CTX.temp->cursor_current, window->shape);
            if (find_window || check_window) {
                interacted_id = window->id;
                current_zindex = j;
                break;
            }
        }

        if (interacted_id > 0 && current_zindex > 0) {
            // Move all elements to the right starting at current_zindex
            for (int j = current_zindex; j > 0; --j) {
                state->z_index[j] = state->z_index[j - 1];
            }

            // Add this one
            state->z_index[0] = interacted_id;
        }
    }

    // UPDATE WINDOW TARGET ID
    // Check collisions to determine current window_target_id (not only z-index priority but actual collision for this frame
    // you can be pointing to a 2nd window with a lower z-index priority.
    GUI_CTX.temp->window_target_id = GUI_NO_WIN;
    // Normal windows
    if (GUI_CTX.temp->window_target_id == GUI_NO_WIN) {
        for (int j = 0; j < GUI_MAX_OPEN_WINS; ++j) {
            int id = state->z_index[j];
            if (id == 0) continue;

            GUI_Window  *window         = GUI_GetWindow(id);
            bool        is_cursor_over  = CheckCollisionPointRec(GUI_CTX.temp->cursor_current, window->shape);
            if (is_cursor_over) {
                GUI_CTX.temp->window_target_id = window->id;
                break;
            }
        }
    }

    // Process
    for (int j = GUI_MAX_OPEN_WINS - 1; j >= 0 ; --j) {
        int id = state->z_index[j];
        if (id == 0) continue;

        for (int i = 0; i < GUI_MAX_OPEN_WINS; i++) {
            GUI_Window* window = &state->window_s[i];
            if (window->id != id) continue;

            GUI_ProcessWindow(window, limits);
            if (window->placement != EGUI_WindowPlacement_Minimized) {
                window->contents(window);
                GUI_AfterWindowContents(window);
            } else {
                GUI_CTX.temp->window_current_id = GUI_NO_WIN;
                GUI_DrawOverlay();
            }
        }
    }
}
// < END WINDOW RUNTIME

// > WINDOW STATE
GUI_Window* GUI_GetWindow(int id)
{
    if (id == GUI_NO_WIN) {
        return NULL;
    }

    for (int i = 0; i < GUI_MAX_OPEN_WINS; ++i) {
        GUI_Window* window = &GUI_CTX.state->window_s[i];
        if (window->id == id) {
            return window;
        }
    }
    return NULL;
}

GUI_Window* GUI_GetWindowByZindex(int z)
{
    if (z >= 0 && z < GUI_MAX_OPEN_WINS)
        return GUI_GetWindow(GUI_CTX.state->z_index[z]);
    else
        return NULL;
}

void GUI_ForceZindex(int win_id)
{
    GUI_CTX.state->force_z_index = win_id;
}

GUI_Window* GUI_OpenWindow(
    int id, const char *title, EGUI_ThemeColor colors,
    Texture2D *icon, bool focused_face, void (*contents)(GUI_Window*))
{
    GUI_Window *existing = GUI_GetWindow(id);
    if (existing)
        return existing;

    for (int i = 0; i < GUI_MAX_OPEN_WINS; ++i) {
        GUI_Window* window = &GUI_CTX.state->window_s[i];
        if (window->id == 0) {
            window->id              = id;
            window->shape           = GUI_MIN_WIN_RECT;
            window->floating_shape  = GUI_MIN_WIN_RECT;
            window->colors          = colors;
            window->placement       = EGUI_WindowPlacement_Floating;
            window->placement_before_minimize = EGUI_WindowPlacement_Floating;
            window->title           = title;
            window->icon            = icon;
            window->focused_face    = focused_face;
            window->contents        = contents;
            return window;
        }
    }
    return NULL;
}

void GUI_RemoveWindow(int id)
{
    for (int i = 0; i < GUI_MAX_OPEN_WINS; ++i) {
        GUI_Window* window = &GUI_CTX.state->window_s[i];
        if (window->id == id) {
            if (GUI_OverlayOpenedBy(window)) GUI_OverlayClose();
            window->id = 0;
            return;
        }
    }
}

static void GUI_WindowRememberFloatingShape(GUI_Window *window)
{
    if (window->placement == EGUI_WindowPlacement_Floating) {
        window->floating_shape = window->shape;
    }
}

void GUI_WindowRestore(GUI_Window *window)
{
    if (window == NULL || window->id == GUI_NO_WIN) return;

    if (window->placement == EGUI_WindowPlacement_Minimized) {
        window->placement = window->placement_before_minimize;
    } else {
        window->placement = EGUI_WindowPlacement_Floating;
    }
    if (window->placement == EGUI_WindowPlacement_Floating) {
        window->shape = window->floating_shape;
    }
    GUI_ForceZindex(window->id);
}

void GUI_WindowMinimize(GUI_Window *window)
{
    if (window == NULL || window->id == GUI_NO_WIN
        || window->placement == EGUI_WindowPlacement_Minimized) return;

    GUI_WindowRememberFloatingShape(window);
    window->placement_before_minimize = window->placement;
    window->placement = EGUI_WindowPlacement_Minimized;
}

void GUI_WindowMaximize(GUI_Window *window)
{
    if (window == NULL || window->id == GUI_NO_WIN) return;
    GUI_WindowRememberFloatingShape(window);
    window->placement = EGUI_WindowPlacement_Maximized;
    GUI_ForceZindex(window->id);
}

void GUI_WindowDock(GUI_Window *window, EGUI_WindowPlacement placement)
{
    if (window == NULL || window->id == GUI_NO_WIN) return;
    if (placement < EGUI_WindowPlacement_DockLeft
        || placement > EGUI_WindowPlacement_DockFill) return;

    GUI_WindowRememberFloatingShape(window);
    window->placement = placement;
    GUI_ForceZindex(window->id);
}

void GUI_WindowFloat(GUI_Window *window)
{
    if (window == NULL || window->id == GUI_NO_WIN) return;
    window->placement = EGUI_WindowPlacement_Floating;
    window->shape = window->floating_shape;
    GUI_ForceZindex(window->id);
}

void GUI_WindowApplyPlacement(GUI_Window *window, Rectangle limits)
{
    if (window == NULL) return;

    switch (window->placement) {
    case EGUI_WindowPlacement_Minimized: {
        float border = GUI_GetFontSetup(EGUI_Font_GUI)->border * GUI_CTX.state->scale;
        float height = GUI_CalcDefaultHeightScaled(EGUI_Font_GUI) + border * 2.0f;
        window->shape.width = GUI_InternalFloatMax(GUI_MIN_WIN_RECT.width, 220.0f * GUI_CTX.state->scale);
        window->shape.height = height;
        break;
    }
    case EGUI_WindowPlacement_Maximized:
    case EGUI_WindowPlacement_DockFill:
        window->shape = limits;
        break;
    case EGUI_WindowPlacement_DockLeft:
        window->shape = (Rectangle){ limits.x, limits.y, limits.width * 0.5f, limits.height };
        break;
    case EGUI_WindowPlacement_DockRight:
        window->shape = (Rectangle){
            limits.x + limits.width * 0.5f, limits.y,
            limits.width * 0.5f, limits.height
        };
        break;
    case EGUI_WindowPlacement_DockTop:
        window->shape = (Rectangle){ limits.x, limits.y, limits.width, limits.height * 0.5f };
        break;
    case EGUI_WindowPlacement_DockBottom:
        window->shape = (Rectangle){
            limits.x, limits.y + limits.height * 0.5f,
            limits.width, limits.height * 0.5f
        };
        break;
    case EGUI_WindowPlacement_Floating:
    default:
        break;
    }
}
// < END WINDOW STATE

// > WINDOW GEOMETRY
Rectangle GUI_GetWindowTitle(Rectangle shape)
{
    float border    = GUI_GetFontSetup(EGUI_Font_GUI)->border;
    float scale     = GUI_CTX.state->scale;

    Rectangle shape_title = {
        shape.x + border * scale,
        shape.y + border * scale,
        shape.width - (border * scale * 2),
        GUI_CalcDefaultHeightScaled(EGUI_Font_GUI)
    };
    return shape_title;
}

Rectangle GUI_GetWindowPanel(Rectangle shape)
{
    Rectangle shape_title = GUI_GetWindowTitle(shape);

    float border            = GUI_GetFontSetup(EGUI_Font_GUI)->border;
    float scale             = GUI_CTX.state->scale;
    float icon_sm_width     = GUI_GetIconSmallWidth();

    float panel_width = icon_sm_width * 2.0f + border * scale * 3.0f;
    Vector2 panel_position = {
        shape_title.x + shape_title.width - panel_width,
        shape_title.y
    };
    return GUI_InternalRectFromVector2(
        panel_position, panel_width, shape_title.height);
}

Rectangle GUI_GetWindowBottom(Rectangle shape)
{
    float border            = GUI_GetFontSetup(EGUI_Font_GUI)->border;
    float scale             = GUI_CTX.state->scale;
    float bottom_height     = border * scale * 3;

    Rectangle shape_bottom = {
        shape.x,
        shape.y + shape.height - bottom_height,
        shape.width,
        bottom_height
    };
    return shape_bottom;
}

void GUI_WindowUpdateShapeForContent(GUI_Window *window)
{
    float border            = GUI_GetFontSetup(EGUI_Font_GUI)->border;
    float scale             = GUI_CTX.state->scale;

    Rectangle shape_title   = GUI_GetWindowTitle(window->shape);
    Rectangle shape_bottom  = GUI_GetWindowBottom(window->shape);
    float current_height    = window->content_height + (shape_title.y - window->shape.y) + border * scale * 2
                            + shape_title.height + shape_bottom.height;

    window->shape.height    = current_height;
}
// < END WINDOW GEOMETRY
#endif
