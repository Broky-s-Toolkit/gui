#pragma once

#ifndef IDE_SYNTAX_HL
 #include "__core.h"
 #include "_setup.h"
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
// minimizes the front one. Its state between frames is GUI_Temp.window_bar.
void            GUI_WindowBar(GUI_Box box);

// > IMPLEMENTATION
#ifdef IMPLEMENT_ALL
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
    if (count == 0) return;

    GUI_Tabs tabs       = { &selected, count, list, bar->scroll, bar->shown, 0, -1 };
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
}
#endif // IMPLEMENT_ALL
// < END WINDOW MANAGER
