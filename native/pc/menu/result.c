#include "menu.h"
#include "graphics.h"
#include "resources.h"
#include <nitro/gx_load.h>
#include <string.h>
extern u8 host_obj_tiles[2][0x40000], host_palette[2048];
extern const u8 data_ov002_022ca528[28];
extern char data_ov002_022cc8a8[], data_ov002_022cc8c4[];
extern int Link_GetKind(void);

/* 022b1494 and 022af1f0 upload labels in groups of four columns.
 * Each sprite consumes both rows before advancing to the next group. */
int pc_sprite_label(char *text, unsigned offset, int font, unsigned groups) {
    unsigned row = groups * 128;
    char *tiles = Task_PostLocked(row * 2, 4, 0);
    Text_InitArea(&gTextState, groups * 4, 2);
    memset(tiles, 0, row * 2);
    Text_DrawWithOutline(&gTextState, text, tiles, 1, 2, font);
    for (unsigned i = 0; i < groups; i++) {
        GXS_LoadOBJ(tiles + i * 128, offset + i * 256, 128);
        GXS_LoadOBJ(tiles + row + i * 128, offset + i * 256 + 128, 128);
    }
    Task_InvokeLocked(tiles);
    return gTextState.x;
}
int func_ov002_022b1494(char *text, unsigned offset, int font) {
    return pc_sprite_label(text, offset, font, 4);
}
static void upload(const char *path, int tile, int palette) {
    BackgroundLoad b;
    GraphicsLoad_Init(&b);
    b.file = File_Load(path, 4, 0);
    b.layer = 9;
    b.tileOffset = tile;
    b.paletteOffset = palette;
    GraphicsLoad_Run(&b);
    Task_Invoke(b.file);
}
void func_ov002_022b1570(PcMenu *m) {
    upload(data_ov002_022cc8a8, 0xf980, 0x140);
    upload(data_ov002_022cc8c4, 0x10300, 0x160);
    memcpy(host_palette + 0x6e0, gTextPalette, 32);
    u16 colors[16];
    for (int i = 0; i < 2; i++) {
        u16 c = i ? 0x27e0 : 0x3ff;
        Palette_MakeGradient(colors, c, 0);
        memcpy(host_palette + 0x700 + i * 32, colors, 32);
        memcpy(host_palette + 0x420 + i * 32, colors, 32);
        Palette_MakeGradient(colors, 0, c);
        memcpy(host_palette + 0x460 + i * 32, colors, 32);
    }
    char *digits = (char *)host_obj_tiles[1] + 0x10900;
    memset(digits, 0, 0x500);
    Text_SetLanguage(0);
    for (int i = 0; i < 10; i++) {
        char code[3];
        memcpy(code, data_ov002_022ca528 + 3, 3);
        code[1] += i;
        Text_InitArea(&gTextState, 2, 2);
        Text_DrawWithOutline(&gTextState, code, digits + 128 * i, 1, 2, 12);
    }
    Text_LoadHalfWidthFonts(0x26);
    Text_SetLanguage(gSave.language);
    func_ov002_022b1494(GameText_Get(0x835), 0x10500, 12);
    m->f5c = Text_GetWidth(GameText_Get(0x835), 12);
    int friend = Link_GetKind() == 2 && gSharedState.opponentFriend < 0;
    func_ov002_022b1494(GameText_Get(0x6c6 + friend), 0x10e00, 10);
    if (gSave.looks & 0x1f00000)
        func_ov002_022b1494(GameText_Get(0x8b6), 0x11600, 10);
    func_ov002_022b1494(GameText_Get(0x836), 0x11200, 12);
}
