# Integration

GUI is a C99 unity-build module for raylib 5.x. Add this repository to the
include path and emit the implementation in exactly one translation unit:

```c
#define GUI_IMPLEMENTATION
#include "gui.h"
```

Other translation units include only `gui.h` without the macro.

After `InitWindow`, create and connect the explicit state:

```c
GUI_State state = GUI_MakeStateDefault((Vector2){ 1920, 1080 });
GUI_Setup setup = GUI_MakeSetupDefault();
GUI_Temp temp = GUI_MakeTempDefault();
GUI_SetContext(&state, &setup, &temp);
```

To load compatible assets, pass directories whose files follow the legacy
Broky names:

```c
GUI_Setup setup = GUI_LoadSetupFromAssets((GUI_AssetPaths){
    .font_root = "art/broky/fnt",
    .icon_root = "art/broky/ico"
});
```

The caller must keep those path strings alive if it uses
`GUI_ReloadFontSetupAsset`. A setup created with `GUI_MakeSetupDefault` owns no
asset; caller-assigned fonts and textures therefore remain caller-owned. A
setup returned by `GUI_LoadSetupFromAssets` owns every resource it successfully
loads.

Each frame calls `GUI_BeginDraw`, draws controls and windows, and calls
`GUI_EndDraw`. Before `CloseWindow`, release GUI-owned resources:

```c
GUI_UnloadSetup(&setup);
GUI_UnloadState(&state);
```

On Linux, `sh run/build-linux.sh` compiles the smoke demo as strict C99 and
checks both implementation and declaration-only translation units. Run it
with `sh run/run-linux.sh`.
