/* The current map already owns this Story. A window callback must see
 * the same field through both names, even when host pointers widen. */
#include "game/ov000_story.h"
#include "build/scene_regs.h"
#undef SCROLL_Y
#define SCROLL_Y(y) (((unsigned)(y) << 16) & 0x01ff0000u)
/* The list is a pointer in the current overlay, not the four-byte slot
 * of the old map archive. Both clear and free use this definition. */
ListedBlock *gOv000_BlockList;
_Static_assert(sizeof(PathOwner)<=0xc8 && _Alignof(PathOwner)<=_Alignof(void *),"room owner");
extern Story host_view_story;
#define gOv000_Story host_view_story
#define gOv000_Story_Window host_view_story.window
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
#include "../src/overlay000/Ov000_SetWindowFlag13.c"
#include "../src/overlay000/Ov000_FreeWindow.c"

/* Both aliases in the original update must access the native Story. */
#define gOv000_Story_Background host_view_story.background
#define Ov000_DrawChosenLabel func_ov000_021ae2cc
extern void func_ov000_021ae2cc(int);
u16 gOv000_ShiftedColours[256];
#include "../src/overlay000/Ov000_SendGraphics.c"
#include "../src/overlay000/Ov000_SetMenuPlanes.c"
#include "../src/overlay000/Ov000_ShowFinger.c"

/* Keep both clear operations in the same wide layer address space. */
extern void *G2S_GetBG3CharPtr(void);
void Ov000_ClearText(void) {
    unsigned offset=host_view_story.window.textTiles;
    __builtin_memset((char *)G2S_GetBG3CharPtr()+(offset?offset:TEXT_TILES),0,32*6*TILE_SIZE);
}
void Ov000_ClearName(void) {
    unsigned offset=host_view_story.window.textTiles;
    __builtin_memset((char *)G2S_GetBG3CharPtr()+(offset?offset:NAME_TILES),0,12*3*TILE_SIZE);
}

/* The menu ticker owns these two packed words. No pointers in this view. */
#undef gOv000_Story
typedef struct {
    struct {
        unsigned :13,cursorTime:8,:11;
        unsigned :12,choice:4,:8,menuPhase:8;
    } window;
} MenuFlags;
_Static_assert(sizeof(MenuFlags)==8,"EUR menu status");
extern unsigned char data_ov000_021c758c[];
#define gOv000_Story (*(MenuFlags *)(data_ov000_021c758c+0x2a4))
extern void func_ov000_021ae510(unsigned);
#define Ov000_DrawMenuCursor func_ov000_021ae510
#include "../src/overlay000/Ov000_GetMenuPhase.c"
#include "../src/overlay000/Ov000_SetMenuChoice.c"

/* The archived text ticker and current window loader have different
 * pointer layouts before flags. Their control words have identical widths. */
_Static_assert(__builtin_offsetof(StoryWindow,textFlags)==
               __builtin_offsetof(StoryWindow,flags)+4,"text control");
int story_attach_window(void) {
    extern void event_attach_window(void **,const void *);
    int result=Ov000_OpenWindow();
    StoryWindow *w=&host_view_story.window;
    if (result) {
        void *icons[3]={w->icons[0],w->icons[ICON_TOUCH],w->icons[ICON_FINGER]};
        event_attach_window(icons,&w->flags);
    }
    return result;
}
void story_show_finger(unsigned shown) {
    extern void window_finger(unsigned);
    Ov000_ShowFinger(shown);
    window_finger(shown);
}
