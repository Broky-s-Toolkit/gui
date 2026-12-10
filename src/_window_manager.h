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
// wants: the caller owns their structs, nothing else is kept between frames.

// Window bar: a tab per open window, in opening order; minimized windows stay
// in it, dimmed. A click restores a window or brings it to the front, or
// minimizes the front one.
typedef struct {
    GUI_Tabs        tabs;
    GUI_Tab         list[GUI_MAX_OPEN_WINS];
    int             ids[GUI_MAX_OPEN_WINS];     // Window of each tab
    int             selected;                   // Tab of the front window, -1 if minimized or none
} GUI_WindowBarState;

// > INDEX
void            GUI_WindowBar(GUI_Box box, GUI_WindowBarState *bar);

// > IMPLEMENTATION
#ifdef IMPLEMENT_ALL
void GUI_WindowBar(GUI_Box box, GUI_WindowBarState *bar)
{
    // The open windows in opening order
    int count = 0;
    while (count < GUI_MAX_OPEN_WINS && GUI_CTX.state->open_list[count] != 0) {
        bar->ids[count] = GUI_CTX.state->open_list[count];
        count++;
    }
    bar->selected = -1;
    for (int k = 0; k < count; k++) {
        GUI_Window *window  = GUI_GetWindow(bar->ids[k]);
        bar->list[k]        = (GUI_Tab){ window->title, window->icon, NULL, window->minimized };
        if (!window->minimized && GUI_GetWindowZ(window->id) == 0) bar->selected = k;
    }
    bar->tabs.count = count;
    if (count == 0) return;

    bar->tabs.selected  = &bar->selected;
    bar->tabs.tabs      = bar->list;
    int selected        = bar->selected;
    GUI_TabStrip(box, &bar->tabs);
    bar->tabs.shown     = selected;     // The strip scrolls to the front window when it changes

    if (bar->tabs.clicked >= 0) {
        int id = bar->ids[bar->tabs.clicked];
        if (GUI_GetWindow(id)->minimized)       GUI_RestoreWindow(id);
        else if (GUI_GetWindowZ(id) == 0)       GUI_MinimizeWindow(id);
        else                                    GUI_RaiseWindow(id);
    }
}
#endif // IMPLEMENT_ALL
// < END WINDOW MANAGER
