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
// minimizes the front one; a right click brings it to the front and opens a
// menu for it (Front, Minimize, Maximize/Unmaximize, Close). Its scroll
// between frames is in GUI_Temp (window_bar_scroll, window_bar_shown).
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

// Menu of the window bar: a row per action on the front window, which the
// right click brought there; under its tab (above it near the bottom of the
// screen)
static void GUI_WindowBarMenu(void)
{
    GUI_Window *window      = GUI_GetWindowByZindex(0);
    if (window == NULL) {   // Closed while its menu was open
        GUI_OverlayClose();
        return;
    }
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
    GUI_Temp *temp          = GUI_CTX.temp;
    const void *owner       = &temp->window_bar_scroll;     // The bar, as the owner of its menu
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
        if (GUI_OverlayOpenedBy(owner)) GUI_OverlayClose();
        return;
    }

    GUI_Tabs tabs = {
        .selected   = &selected,
        .count      = count,
        .tabs       = list,
        .scroll     = temp->window_bar_scroll,
        .shown      = temp->window_bar_shown,
    };
    int front               = selected;
    GUI_TabStrip(box, &tabs);
    temp->window_bar_scroll = tabs.scroll;
    temp->window_bar_shown  = front;    // The strip scrolls to the front window when it changes

    if (tabs.clicked >= 0) {
        int id = ids[tabs.clicked];
        if (GUI_GetWindow(id)->minimized)       GUI_RestoreWindow(id);
        else if (GUI_GetWindowZ(id) == 0)       GUI_MinimizeWindow(id);
        else                                    GUI_RaiseWindow(id);
    }

    bool right_clicked = tabs.right_clicked >= 0;
    if (right_clicked) {
        GUI_RestoreWindow(ids[tabs.right_clicked]);     // To the front: the menu acts on it
        GUI_OverlayOpenFor(owner);
    }
    if (GUI_OverlayOpenedBy(owner)) {
        // Under the front window's tab
        Rectangle tab = { box.shape.x - tabs.scroll, box.shape.y, 0, box.shape.height };
        for (int k = 0; k < count; k++) {
            tab.width = GUI_TabWidth(&list[k], box.shape.height, box.opt.font);
            if (ids[k] == GUI_CTX.state->z_index[0]) break;
            tab.x += tab.width;
        }
        GUI_OverlaySetDrawCall(right_clicked, box.opt.colors, GUI_WindowBarMenu);
        GUI_OverlaySetOwnerShape(tab);
    }
}
#endif // IMPLEMENT_ALL
// < END WINDOW MANAGER
