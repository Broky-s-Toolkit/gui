#pragma once

#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <raylib.h>
#include <raymath.h>

#ifndef GUI_DEBUG
 #define GUI_DEBUG 0
#endif
#ifndef GUI_DEBUG_SCROLL
 #define GUI_DEBUG_SCROLL 0
#endif
#ifndef GUI_DEBUG_OVERLAY
 #define GUI_DEBUG_OVERLAY 0
#endif

#ifdef GUI_IMPLEMENTATION
 #ifndef STB_TRUETYPE_IMPLEMENTATION
  #define STB_TRUETYPE_IMPLEMENTATION
  #define GUI_UNDEFINE_STB_TRUETYPE_IMPLEMENTATION
 #endif
#endif

#include "3rd/stb_truetype.h"
#include "_internal.h"
#include "__core.h"

// > SUBMODULES
#include "_font.h"
#include "_setup.h"
#include "_grid.h"
#include "_overlay.h"
#include "_controls.h"
#include "_window.h"

#ifdef GUI_UNDEFINE_STB_TRUETYPE_IMPLEMENTATION
 #undef STB_TRUETYPE_IMPLEMENTATION
 #undef GUI_UNDEFINE_STB_TRUETYPE_IMPLEMENTATION
#endif



// > FUNCTIONS
//   IMPLEMENTATION

#ifdef GUI_IMPLEMENTATION
// > CONTEXT

GUI_State GUI_MakeStateDefault(Vector2 screen_max)
{
    GUI_State state = {
        .buffer         = LoadRenderTexture((int)screen_max.x, (int)screen_max.y),
        .scale          = 1.0f,
        .force_z_index  = 0
    };

    // IMPORTANT: keep GUI buffer pixel-perfect
    SetTextureFilter(state.buffer.texture, TEXTURE_FILTER_POINT);

    for (int i = 0; i < GUI_MAX_OPEN_WINS; i++) {
        state.window_s[i] = GUI_MakeEmptyWindow();
    }
    memset(state.z_index, 0, sizeof(state.z_index));
    return state;
}

GUI_Temp GUI_MakeTempDefault(void)
{
    GUI_Temp temp = {
        .status                     = EGUI_Status_Off,
        .control_focus_ptr          = NULL,
        .opt                        = {
            .font                   = EGUI_Font_Default,
            .colors                 = EGUI_ThemeColor_Gray,
        },
        .grid                       = GUI_MakeGrid(),
        .overlay                    = GUI_MakeOverlay(),
        .cursor                     = EGUI_Cursor_Default,
        .cursor_last                = (Vector2){ 0.0f, 0.0f },
        .cursor_current             = (Vector2){ 0.0f, 0.0f },
        .cursor_over_gui            = false,
        .cursor_trail               = {{0}},
        .window_current_id          = GUI_NO_WIN,
        .window_target_id           = GUI_NO_WIN,
        .window_current_action      = EGUI_WindowAction_None,
    };
    return temp;
}

void GUI_UnloadState(GUI_State *state)
{
    if (state == NULL) return;
    if (state->buffer.id != 0) {
        UnloadRenderTexture(state->buffer);
    }
    memset(state, 0, sizeof(*state));
}

void GUI_SetContext(GUI_State* state, GUI_Setup* setup, GUI_Temp* temp)
{
    // Update statuses
    // Outgoing temp
    if (GUI_CTX.temp != NULL) {
        GUI_CTX.temp->status = EGUI_Status_Off;
    }
    // Incoming
    temp->status = EGUI_Status_Ready;

    GUI_CTX.setup = setup;
    GUI_CTX.state = state;
    GUI_CTX.temp  = temp;
}

// To be used out-side this module
GUI_State* GUI_GetState(void)
{
    return GUI_CTX.state;
}

// To be used out-side this module
GUI_Setup* GUI_GetSetup(void)
{
    return GUI_CTX.setup;
}

// > WINDOW RUNTIME EVENTS
void GUI_ProcessWindow(GUI_Window* window, Rectangle limits)
{
    GUI_InternalAssert(window->id > 0);
    GUI_InternalAssert(window->contents != NULL);
    // Grant min dimensions
    Rectangle min_size      = GUI_MIN_WIN_RECT;
    window->shape.width     = GUI_InternalFloatMax(min_size.width, window->shape.width);
    window->shape.height    = GUI_InternalFloatMax(min_size.height, window->shape.height);

    GUI_UpdateAndDrawWindow(window, limits);

    GUI_GridReset(window->workspace);
    GUI_CTX.temp->window_current_id = window->id;
    GUI_SetFont(EGUI_Font_GUI);
    GUI_SetThemeColors(window->colors);

    // Vertical scroll
    GUI_CTX.temp->grid.current_scroll = -window->scroll_offset;
}

void GUI_AfterWindowContents(GUI_Window* window)
{
    // End window stuff
    GUI_GridAutoJump();
    // Vertical scroll
    // Stored grid height
    window->content_height = GUI_CTX.temp->grid.used_height;

    //rlPopMatrix();
    GUI_CTX.temp->window_current_id = GUI_NO_WIN;
    GUI_DrawOverlay();
}
// < WINDOW RUNTIME EVENTS

// > CURSOR
// GUI_IsCursorOverGui() is meant to be called after EndDraw
bool GUI_IsCursorOverGui(void)
{
    GUI_InternalAssert(GUI_CTX.temp->status == EGUI_Status_Ready);
    return GUI_CTX.temp->cursor_over_gui;
}

// Returns true if window id is the interactable target (cursor is over and z-index is the lowest possible)
bool GUI_IsCurrentWindowTarget(int window_id)
{
    int target_id   = GUI_CTX.temp->window_target_id;
    bool no_target  = target_id == GUI_NO_WIN;
    bool is_target  = target_id == window_id;
    return no_target || is_target;
}

bool GUI_IsCursorOverOverlay(void)
{
    Vector2 cursor      = GUI_CTX.temp->cursor_current;
    Rectangle shape     = GUI_CTX.temp->overlay.final_shape;
    bool is_cursor_over = CheckCollisionPointRec(cursor, shape);
    return is_cursor_over;
}
// < CURSOR

// > FRAME PIPELINE
void GUI_BeginDraw(EGUI_Cursor cursor_style)
{
    GUI_InternalAssert(GUI_CTX.temp->status == EGUI_Status_Ready);
    GUI_CTX.temp->status = EGUI_Status_Drawing;

    GUI_CTX.temp->cursor            = cursor_style;
    GUI_CTX.temp->cursor_over_gui   = false;
    GUI_CTX.temp->cursor_current    = GUI_InternalLimitVector2Rect(GetMousePosition(), GUI_InternalGetScreenRect());

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        GUI_CTX.temp->control_focus_ptr = NULL;
    }
}

void GUI_ResetStyleDefaults(void)
{
    GUI_GridReset(GUI_InternalGetScreenRect());
    GUI_SetFont(EGUI_Font_Default);
    GUI_SetThemeColors(EGUI_ThemeColor_Gray);
}

void GUI_EndDraw(void)
{
    GUI_CTX.temp->cursor_last = GUI_CTX.temp->cursor_current;
    GUI_DrawOverlay();

    GUI_InternalAssert(GUI_CTX.temp->status == EGUI_Status_Drawing);
    GUI_CTX.temp->status = EGUI_Status_Ready;
}
// < FRAME PIPELINE
#endif
