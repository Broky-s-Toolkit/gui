#pragma once

#define Assert(cond) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "Assert failed: %s, file %s, line %d\n", #cond, __FILE__, __LINE__); \
            exit(1); \
        } \
    } while (0)

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
 #define StaticAssert(cond, msg) _Static_assert((cond), #msg)
#else
 #define GUI_STATIC_ASSERT_JOIN_(a, b) a##b
 #define GUI_STATIC_ASSERT_JOIN(a, b) GUI_STATIC_ASSERT_JOIN_(a, b)
 #define StaticAssert(cond, msg) \
    enum { GUI_STATIC_ASSERT_JOIN(static_assert_failed_##msg##_line_, __LINE__) = 1 / ((cond) ? 1 : 0) }
#endif

static bool ParseFloatStrict(const char *text, float *value)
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

static Color MakeColor(unsigned char r, unsigned char g, unsigned char b)
{
    return (Color){ r, g, b, 255 };
}

static Rectangle LimitRect(Rectangle shape, Rectangle limits)
{
    shape.width  = fminf(shape.width, limits.width);
    shape.height = fminf(shape.height, limits.height);
    shape.x = fmaxf(shape.x, limits.x);
    shape.y = fmaxf(shape.y, limits.y);
    shape.x = fminf(shape.x, limits.x + limits.width - shape.width);
    shape.y = fminf(shape.y, limits.y + limits.height - shape.height);
    return shape;
}

static Vector2 LimitVector2Rect(Vector2 point, Rectangle limits)
{
    point.x = fmaxf(point.x, limits.x);
    point.y = fmaxf(point.y, limits.y);
    point.x = fminf(point.x, limits.x + limits.width);
    point.y = fminf(point.y, limits.y + limits.height);
    return point;
}

static void DrawDebugRect(Rectangle shape, Color color)
{
    DrawRectangleRec(shape, ColorAlpha(color, 0.5f));
    DrawRectangleLinesEx(shape, 1.0f, color);
}

static Rectangle RelativeToRect(Rectangle shape, Rectangle relative_to)
{
    return (Rectangle){
        shape.x + relative_to.x,
        shape.y + relative_to.y,
        shape.width > relative_to.width ? relative_to.width : shape.width,
        shape.height > relative_to.height ? relative_to.height : shape.height
    };
}

static Rectangle RectIntersection(Rectangle a, Rectangle b)
{
    float x = fmaxf(a.x, b.x);
    float y = fmaxf(a.y, b.y);
    float w = fminf(a.x + a.width, b.x + b.width) - x;
    float h = fminf(a.y + a.height, b.y + b.height) - y;
    return (w <= 0.0f || h <= 0.0f) ? (Rectangle){ 0 } : (Rectangle){ x, y, w, h };
}

static Rectangle AddRect(Rectangle shape, float dx, float dy, float dw, float dh)
{
    return (Rectangle){ shape.x + dx, shape.y + dy, shape.width + dw, shape.height + dh };
}

static Vector2 AddVector2(Vector2 value, float dx, float dy)
{
    return (Vector2){ value.x + dx, value.y + dy };
}

static Rectangle RectFromVector2(Vector2 position, float width, float height)
{
    return (Rectangle){ position.x, position.y, width, height };
}

static float SnapFloat(float value)
{
    return floorf(value + 0.5f);
}

static float FloatMax(float a, float b) { return a > b ? a : b; }
static float FloatMin(float a, float b) { return a < b ? a : b; }
static float FloatAbs(float value) { return value < 0.0f ? -value : value; }
static int IntMax(int a, int b) { return a > b ? a : b; }

static int StringSize(const char *text)
{
    int length = 0;
    while (text != NULL && text[length] != '\0') length++;
    return length;
}

static void BeginScissorModeRect(Rectangle shape)
{
    BeginScissorMode((int)shape.x, (int)shape.y, (int)shape.width, (int)shape.height);
}

static Rectangle GetScreenRect(void)
{
    return (Rectangle){ 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
}
