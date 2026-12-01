#pragma once

#define GUI_InternalAssert(cond) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "GUI_InternalAssert failed: %s, file %s, line %d\n", #cond, __FILE__, __LINE__); \
            exit(1); \
        } \
    } while (0)

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
 #define GUI_InternalStaticAssert(cond, msg) _Static_assert((cond), #msg)
#else
 #define GUI_STATIC_ASSERT_JOIN_(a, b) a##b
 #define GUI_STATIC_ASSERT_JOIN(a, b) GUI_STATIC_ASSERT_JOIN_(a, b)
 #define GUI_InternalStaticAssert(cond, msg) \
    enum { GUI_STATIC_ASSERT_JOIN(static_assert_failed_##msg##_line_, __LINE__) = 1 / ((cond) ? 1 : 0) }
#endif

static bool GUI_InternalParseFloatStrict(const char *text, float *value)
{
    if (text == NULL || value == NULL) return false;
    while (isspace((unsigned char)*text)) text++;

    char *end = NULL;
    float parsed = strtof(text, &end);
    if (end == text) return false;
    while (isspace((unsigned char)*end)) end++;
    if (*end != '\0') return false;

    *value = parsed;
    return true;
}

static Color GUI_InternalMakeColor(unsigned char r, unsigned char g, unsigned char b)
{
    return (Color){ r, g, b, 255 };
}

static Rectangle GUI_InternalLimitRect(Rectangle shape, Rectangle limits)
{
    shape.width  = fminf(shape.width, limits.width);
    shape.height = fminf(shape.height, limits.height);
    shape.x = fmaxf(shape.x, limits.x);
    shape.y = fmaxf(shape.y, limits.y);
    shape.x = fminf(shape.x, limits.x + limits.width - shape.width);
    shape.y = fminf(shape.y, limits.y + limits.height - shape.height);
    return shape;
}

static Vector2 GUI_InternalLimitVector2Rect(Vector2 point, Rectangle limits)
{
    point.x = fmaxf(point.x, limits.x);
    point.y = fmaxf(point.y, limits.y);
    point.x = fminf(point.x, limits.x + limits.width);
    point.y = fminf(point.y, limits.y + limits.height);
    return point;
}

static void GUI_InternalDrawDebugRect(Rectangle shape, Color color)
{
    DrawRectangleRec(shape, ColorAlpha(color, 0.5f));
    DrawRectangleLinesEx(shape, 1.0f, color);
}

static Rectangle GUI_InternalRelativeToRect(Rectangle shape, Rectangle relative_to)
{
    return (Rectangle){
        shape.x + relative_to.x,
        shape.y + relative_to.y,
        shape.width > relative_to.width ? relative_to.width : shape.width,
        shape.height > relative_to.height ? relative_to.height : shape.height
    };
}

static Rectangle GUI_InternalRectIntersection(Rectangle a, Rectangle b)
{
    float x = fmaxf(a.x, b.x);
    float y = fmaxf(a.y, b.y);
    float w = fminf(a.x + a.width, b.x + b.width) - x;
    float h = fminf(a.y + a.height, b.y + b.height) - y;
    return (w <= 0.0f || h <= 0.0f) ? (Rectangle){ 0 } : (Rectangle){ x, y, w, h };
}

static Rectangle GUI_InternalAddRect(Rectangle shape, float dx, float dy, float dw, float dh)
{
    return (Rectangle){ shape.x + dx, shape.y + dy, shape.width + dw, shape.height + dh };
}

static Vector2 GUI_InternalAddVector2(Vector2 value, float dx, float dy)
{
    return (Vector2){ value.x + dx, value.y + dy };
}

static Rectangle GUI_InternalRectFromVector2(Vector2 position, float width, float height)
{
    return (Rectangle){ position.x, position.y, width, height };
}

static float GUI_InternalSnapFloat(float value)
{
    return floorf(value + 0.5f);
}

static float GUI_InternalFloatMax(float a, float b) { return a > b ? a : b; }
static float GUI_InternalFloatMin(float a, float b) { return a < b ? a : b; }
static float GUI_InternalFloatAbs(float value) { return value < 0.0f ? -value : value; }
static int GUI_InternalIntMax(int a, int b) { return a > b ? a : b; }

static int GUI_InternalStringSize(const char *text)
{
    int length = 0;
    while (text != NULL && text[length] != '\0') length++;
    return length;
}

static void GUI_InternalBeginScissorModeRect(Rectangle shape)
{
    BeginScissorMode((int)shape.x, (int)shape.y, (int)shape.width, (int)shape.height);
}

static Rectangle GUI_InternalGetScreenRect(void)
{
    return (Rectangle){ 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
}
