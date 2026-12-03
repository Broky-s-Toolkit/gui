#pragma once
#ifndef IDE_SYNTAX_HL
 #include "__core.h"
#endif

// > SUBMODULE: TEXT
// Internal helpers for editing UTF-8 text buffers by byte offset.
// `size` is the length of the text in bytes (without the NUL). The text is
// expected to be valid UTF-8; with invalid bytes the helpers still never loop
// or read past `size` (a stray continuation byte stays with the byte before it).

// > UTF-8 BOUNDARIES
bool GUI_Utf8IsContinuation(char byte);
int  GUI_Utf8Next(const char *text, int size, int offset);
int  GUI_Utf8Prev(const char *text, int size, int offset);
int  GUI_Utf8Floor(const char *text, int size, int offset);
void GUI_Utf8SnapRange(const char *text, int size, int *start, int *end);


// > IMPLEMENTATION
#ifdef IMPLEMENT_ALL

// True for the 10xxxxxx bytes that continue a multibyte sequence.
bool GUI_Utf8IsContinuation(char byte)
{
    return ((unsigned char)byte & 0xC0) == 0x80;
}

// Boundary after the codepoint that starts at or contains `offset`.
// Returns `size` at the end of the text.
int GUI_Utf8Next(const char *text, int size, int offset)
{
    if (offset < 0) return 0;
    if (offset >= size) return size;
    int next = offset + 1;
    while (next < size && GUI_Utf8IsContinuation(text[next])) next++;
    return next;
}

// Boundary of the codepoint before `offset` (or the start of the codepoint
// that contains it). Returns 0 at the start.
int GUI_Utf8Prev(const char *text, int size, int offset)
{
    if (offset > size) offset = size;
    if (offset <= 0) return 0;
    int prev = offset - 1;
    while (prev > 0 && GUI_Utf8IsContinuation(text[prev])) prev--;
    return prev;
}

// Nearest boundary at or before `offset`, clamped to [0, size].
int GUI_Utf8Floor(const char *text, int size, int offset)
{
    if (offset <= 0) return 0;
    if (offset >= size) return size;
    while (offset > 0 && GUI_Utf8IsContinuation(text[offset])) offset--;
    return offset;
}

// Orders and clamps the byte range [start, end) and widens it to codepoint
// boundaries, so it never cuts a multibyte sequence. An empty range stays
// empty, at the boundary at or before it.
void GUI_Utf8SnapRange(const char *text, int size, int *start, int *end)
{
    if (*start > *end) {
        int swap = *start;
        *start = *end;
        *end = swap;
    }
    if (*start == *end) {
        *start = GUI_Utf8Floor(text, size, *start);
        *end = *start;
        return;
    }
    *start = GUI_Utf8Floor(text, size, *start);
    *end = IntMax(0, IntMin(*end, size));
    int floor_end = GUI_Utf8Floor(text, size, *end);
    *end = (floor_end == *end) ? floor_end : GUI_Utf8Next(text, size, floor_end);
}

#endif // IMPLEMENT_ALL
