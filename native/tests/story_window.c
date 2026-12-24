#include "game/ov000_story.h"
extern Story host_view_story;
extern int trigger_failed(void);
extern unsigned char host_palette[];
int check_story_window(void) {
    StoryWindow *w=&host_view_story.window;
    for (int i=0;i<2;i++) {
        Ov000_InitWindow();
        if (w->loaded || w->load!=Ov000_LoadWindowGraphics || !w->loadMenu || w->free) return 0;
        Ov000_HideTimeBar(1);
        func_ov000_021af3d0(1);
        if (!Ov000_OpenWindow() || trigger_failed()) return 0;
        Ov000_SetNameColour(9);
        Ov000_RunWindowFree();
        Ov000_SetMenuTiles(0x120);
        if (!w->loaded || !w->spritesLoaded || !w->frameFile || !w->open || w->barFile ||
            !w->frameColoursWaiting || !w->unk274_13 || w->nameColour!=9 ||
            w->menuTiles!=0x120 || w->phase!=WINDOW_OPENS) return 0;
        if (__builtin_memcmp(host_palette+0x1a0,host_palette+0x400,32) ||
            __builtin_memcmp(host_palette+0x400,data_020b4748,32)) return 0;
        for (int j=0;j<7;j++) if (!w->icons[j]) return 0;
        if (!w->cursors[0] || !w->cursors[1] || !Ov000_OpenWindow()) return 0;
        /* The second load overwrites the bank field. Each loaded pair
         * retains its own NANR, as in SpriteSet_Free. */
        SpriteSet_Free(w->iconsLoaded[1],w->icons,w->iconsLoaded);
        SpriteSet_Free(w->cursorsLoaded[1],w->cursors,w->cursorsLoaded);
        Ov000_FreeWindow();
    }
    return 1;
}
