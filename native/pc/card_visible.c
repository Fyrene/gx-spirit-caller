/* CardText_SetVisible with native text and graphics owners. */
#include "card_text.h"
#include "game/scene2d.h"
#include "resources.h"
#include <string.h>

extern unsigned char host_io[8192];
extern char gCardTextPageIconsPath[], gCardTextWifiIconsPath[], gCardTextWirelessIconsPath[];
extern int Layer_GetPlaneBit(int), Layer_IsOnSubEngine(int), Link_GetKind(void);
extern void *func_0201d530(int), *func_0201d4b4(int);
extern void Layer_SetScroll(unsigned, unsigned, unsigned);

static void page_tiles(const char *path, int offset, int palette) {
    GraphicsLoadRequest load;
    GraphicsLoad_Init(&load);
    load.file = duel_file_load(path, 4, 0);
    load.layer = gCardText.background;
    load.map = -1;
    load.tileOffset = offset;
    load.paletteOffset = palette;
    GraphicsLoad_Run(&load);
    duel_free(load.file);
}

void CardText_SetVisible(int active) {
    int a = gCardText.background, b = gCardText.foreground;
    gCardText.active = active;
    int sub = Layer_IsOnSubEngine(a);
    host_io[(sub ? 4096 : 0) + 1] &= ~(Layer_GetPlaneBit(a) | Layer_GetPlaneBit(b));
    if (!active)
        return;
    gCardText.x = gCardText.y = -1;
    Layer_SetScroll(a, 0, 0);
    memset(func_0201d530(a), 0, 32);
    memset(func_0201d4b4(a), 0, 0x600);
    Layer_SetScroll(b, -4, 0);
    memset(func_0201d4b4(b), 0, 0x600);
    for (unsigned pos = 0; pos < 64; pos += 32) {
        if (sub)
            GXS_LoadBGPltt(pc_text_palette(), pos, 32);
        else
            GX_LoadBGPltt(pc_text_palette(), pos, 32);
    }
    page_tiles(gCardTextPageIconsPath, 0x5200, 0x80);
    int mode = Link_GetKind();
    if (mode)
        page_tiles(mode == 2 ? gCardTextWifiIconsPath : gCardTextWirelessIconsPath, 0x20, 0xa0);
    gCardText.id = -1;
    gCardText.enabled = gCardText.id > 0;
}
