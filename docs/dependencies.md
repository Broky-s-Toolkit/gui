# Dependency inventory

The reusable module depends on raylib 5.x and its `raymath.h`. The bundled
`3rd/stb_truetype.h` is used only for the optional ASCII font atlas.

The extraction copied these small helpers from Broky's former `rayext`
dependency into `_internal.h`: assertions, strict float parsing, color and
rectangle constructors, rectangle limiting/intersection, snapping, scalar
min/max/absolute helpers, scissor setup and the screen rectangle query.

The module no longer includes Broky's `global.h`, game headers, Box2D or
`rayext`. Broky asset roots are caller configuration through
`GUI_AssetPaths`; a setup without external assets uses raylib's built-in font
and draws controls without custom icons or cursors.
