/* The current map already owns this Story. A window callback must see
 * the same field through both names, even when host pointers widen. */
#include "game/ov000_story.h"
#include "build/scene_regs.h"
#undef SCROLL_Y
#define SCROLL_Y(y) (((unsigned)(y) << 16) & 0x01ff0000u)
extern Story host_view_story;
#define gOv000_Story host_view_story
#define data_ov000_021c75c4 host_view_story.window
#include "build/window_paths.inc"
#include "../src/overlay000/gOv000_CursorFiles.c"
#include "../src/overlay000/gOv000_TextIconFiles.c"
#include "../src/overlay000/Ov000_InitWindow.c"
#include "../src/overlay000/Ov000_OpenWindow.c"
#include "../src/overlay000/Ov000_LoadWindowGraphics.c"
#include "../src/overlay000/Ov000_LoadWindowFrame.c"
#include "../src/overlay000/Ov000_SetWindowOpen.c"
#include "../src/overlay000/Ov000_ShowWindow.c"
#include "../src/overlay000/Ov000_SetNameColour.c"
#include "../src/overlay000/Ov000_SetMenuTiles.c"
#include "../src/overlay000/Ov000_HideTimeBar.c"
#include "../src/overlay000/Ov000_RunWindowFree.c"
#include "../src/overlay000/func_ov000_021af3d0.c"
#include "../src/overlay000/Ov000_FreeWindow.c"

/* Both aliases in the original update must access the native Story. */
#define data_ov000_021c7594 host_view_story.background
#define Ov000_DrawChosenLabel func_ov000_021ae2cc
extern void func_ov000_021ae2cc(int);
u16 gOv000_ShiftedColours[256];
#include "../src/overlay000/Ov000_SendGraphics.c"
#include "../src/overlay000/Ov000_SetMenuPlanes.c"
#include "../src/overlay000/Ov000_ShowFinger.c"
