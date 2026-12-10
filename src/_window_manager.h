#pragma once

#ifndef IDE_SYNTAX_HL
 #include "__core.h"
 #include "_setup.h"
 #include "_grid.h"
 #include "_overlay.h"
 #include "_controls.h"
 #include "_window.h"
 #include "_tabs.h"
#endif

// > SUBMODULE: WINDOW MANAGER
// Immediate-mode controls over the open windows, drawn where the caller
// wants; what they keep between frames is in GUI_Temp.

// > INDEX
// Window bar: a tab per open window, in opening order; minimized windows stay
// in it, dimmed. A click restores a window or brings it to the front, or
// minimizes the front one; a right click opens a menu for that window (Front,
// Minimize/Restore, Maximize/Unmaximize, Close). Its state between frames is
// GUI_Temp.window_bar.
void            GUI_WindowBar(GUI_Box box);

// > IMPLEMENTATION
#ifdef IMPLEMENT_ALL
// Actions on a window, from the window bar's menu (and the window manager)
typedef enum {
    EGUI_WindowDo_Front,
    EGUI_WindowDo_Minimize,
    EGUI_WindowDo_Maximize,
    EGUI_WindowDo_Close,
    EGUI_WindowDo_Count
} EGUI_WindowDo;

static const char *GUI_WindowDoLabel(GUI_Window *window, EGUI_WindowDo action)
{
    switch (action) {
    case EGUI_WindowDo_Front:       return "Front";
    case EGUI_WindowDo_Minimize:    return window->minimized ? "Restore" : "Minimize";
    case EGUI_WindowDo_Maximize:    return window->maximized ? "Unmaximize" : "Maximize";
    case EGUI_WindowDo_Close:       return "Close";
    default:                        return "";
    }
}

static void GUI_WindowDoAction(GUI_Window *window, EGUI_WindowDo action)
{
    switch (action) {
    case EGUI_WindowDo_Front:
        GUI_RestoreWindow(window->id);
        break;
    case EGUI_WindowDo_Minimize:
        if (window->minimized)  GUI_RestoreWindow(window->id);
        else                    GUI_MinimizeWindow(window->id);
        break;
    case EGUI_WindowDo_Maximize:
        if (window->maximized)  GUI_UnmaximizeWindow(window->id);
        else                    GUI_MaximizeWindow(window->id);
        break;
    case EGUI_WindowDo_Close:
        GUI_RemoveWindow(window->id);
        break;
    default:
        break;
    }
}

// Menu of the window bar: a row per action, under the mouse on the
// right-clicked tab (above it near the bottom of the screen)
static void GUI_WindowBarMenu(void)
{
    GUI_WindowBarTemp *bar  = &GUI_CTX.temp->window_bar;
    GUI_Window *window      = GUI_GetWindow(bar->menu_window);
    EGUI_Font font          = GUI_GetFont();
    float border            = GUI_GetFontSetup(font)->border * GUI_CTX.state->scale;
    float row_h             = GUI_LineControlHeight(font);
    float width             = SnapFloat(GUI_MeasureAdjustedText("Unmaximize", font).x + border * 4);

    GUI_BeginOverlay(false, false);
        Rectangle owner         = GUI_CTX.temp->overlay.owner_shape;
        Rectangle list          = { owner.x, owner.y + owner.height, width, row_h * EGUI_WindowDo_Count };
        Vector2 offset          = GUI_OverlayFitOffset(list);
        list                    = AddRect(list, offset.x, offset.y, 0, 0);
        EGUI_ThemeColor colors  = GUI_OverlayColors();

        GUI_GridReset(list);
        GUI_GridForY(row_h);
        for (int i = 0; i < EGUI_WindowDo_Count; i++) {
            if (GUI_Button(GUI_MakeBoxColor(GUI_GridNextY(), colors), GUI_WindowDoLabel(window, (EGUI_WindowDo)i), NULL))
                GUI_WindowDoAction(window, (EGUI_WindowDo)i);
        }
    GUI_EndOverlay(list);
}

void GUI_WindowBar(GUI_Box box)
{
    // A tab per open window, in opening order
    GUI_WindowBarTemp *bar  = &GUI_CTX.temp->window_bar;
    int *ids                = GUI_CTX.state->open_list;
    GUI_Tab list[GUI_MAX_OPEN_WINS];
    int count               = 0;
    int selected            = -1;   // The front window, none if minimized
    while (count < GUI_MAX_OPEN_WINS && ids[count] != 0) {
        GUI_Window *window  = GUI_GetWindow(ids[count]);
        list[count]         = (GUI_Tab){ window->title, window->icon, NULL, window->minimized };
        if (!window->minimized && GUI_GetWindowZ(window->id) == 0) selected = count;
        count++;
    }
    if (count == 0) {
        if (GUI_OverlayOpenedBy(bar)) GUI_OverlayClose();
        return;
    }

    GUI_Tabs tabs       = { &selected, count, list, bar->scroll, bar->shown, 0, -1, -1 };
    int front           = selected;
    GUI_TabStrip(box, &tabs);
    bar->scroll         = tabs.scroll;
    bar->shown          = front;    // The strip scrolls to the front window when it changes

    if (tabs.clicked >= 0) {
        int id = ids[tabs.clicked];
        if (GUI_GetWindow(id)->minimized)       GUI_RestoreWindow(id);
        else if (GUI_GetWindowZ(id) == 0)       GUI_MinimizeWindow(id);
        else                                    GUI_RaiseWindow(id);
    }

    // A right click opens the menu at the mouse, on its tab
    bool just_enabled = tabs.right_clicked >= 0;
    if (just_enabled) {
        bar->menu_window    = ids[tabs.right_clicked];
        bar->menu_owner     = (Rectangle){ GUI_CTX.temp->cursor_current.x, box.shape.y, 1, box.shape.height };
        GUI_OverlayOpenFor(bar);
    }
    if (GUI_OverlayOpenedBy(bar)) {
        if (GUI_GetWindow(bar->menu_window) == NULL) {
            GUI_OverlayClose();     // Its window was closed
        } else {
            GUI_OverlaySetDrawCall(just_enabled, box.opt.colors, GUI_WindowBarMenu);
            GUI_OverlaySetOwnerShape(bar->menu_owner);
        }
    }
}
#endif // IMPLEMENT_ALL
// < END WINDOW MANAGER
