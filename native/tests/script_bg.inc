#include "script_bg.h"
static int check_bg_pool(void) {
    extern unsigned char host_io[];
    extern int Script_InitShared(int);
    extern int func_02022540(int), func_02022580(int);
    unsigned commands[8] = {0};
    CHECK(Script_InitShared(1) && func_02026fd8(8));
    PcScriptBg *layers[8];
    for (int i = 0; i < 8; i++) {
        PcScriptBg *o = layers[i] = func_020270d0(commands + i);
        CHECK(o && o->state.pc == commands + i && !o->active);
        o->layer = i;
        o->priority = 3 - i % 4;
        o->visible = o->active = o->loaded = o->busy = 1;
        o->motion.id = func_02022540(30 + i);
        o->motion.active = 1;
        CHECK(o->motion.id == i + 1);
        o->palette = Task_PostLocked(32, 4, 0);
        func_02027ed4(o);
        CHECK(!o->busy && o->loaded && func_02027ee4(o));
        unsigned char *reg = host_io + 4096 * (i / 4) + 8 + 2 * (i % 4);
        *reg = 0xcc;
        CHECK(func_02028024(o) && *reg == 0xcc + o->priority);
    }
    CHECK(!func_020270d0(commands));
    for (int i = 0; i < 2; i++) {
        unsigned char *planes = host_io + 4096 * i + 1;
        CHECK((*planes & 15) == 15);
        PcScriptBg *o = layers[4 * i + 1];
        CHECK(func_02027144(o) && !o->active && !o->visible && !o->palette && !func_02027144(o));
        CHECK(o->motion.id == -1 && !o->motion.active);
        CHECK((*planes & 15) == 13);
        CHECK(func_020270d0(commands) == o && !o->loaded);
        memset(host_palette + 1024 * i, 0x55, 4);
    }
    CHECK(func_02027048() && !duel_live_bytes(0));
    for (int i = 1; i <= 8; i++)
        CHECK(!func_02022580(i));
    for (int i = 0; i < 2; i++) {
        CHECK(!(host_io[4096 * i + 1] & 15));
        const unsigned char *p = host_palette + 1024 * i;
        CHECK(!p[0] && !p[1] && p[2] == 85 && p[3] == 85);
    }
    puts("EUR BG pool: eight layers, priority, visibility, reuse and release OK");
    return 0;
}
#include <nitro/gx.h>
static int check_bg_draw(void) {
    extern unsigned char host_vram[], host_sub_bg_ext[], host_io[];
    extern unsigned func_0208cc08(void);
    unsigned char saved[10], main = host_io[3], sub = host_io[4099];
    memcpy(saved, host_io + 0x240, 10);
    unsigned short palette[256];
    for (unsigned i = 0; i < 256; i++)
        palette[i] = 0x4210;
    PcScriptBg o = {
        .active = 1, .loaded = 1, .animate = 1, .palette = palette, .duration = 4, .value = 16};
    o.position.x = -48;
    o.position.y = 17;
    for (int i = 0; i < 8; i++) {
        o.layer = i;
        unsigned short colors[4] = {0x4210, 0x5ef7, 0x7fff, 0x5ef7};
        for (int j = 0; j < 4; j++) {
            CHECK(func_02027738(&o));
            unsigned short c;
            memcpy(&c, host_palette + 1024 * (i / 4) + 30, 2);
            CHECK(c == colors[j]);
        }
        unsigned scroll;
        memcpy(&scroll, host_io + 4096 * (i / 4) + 16 + 4 * (i % 4), 4);
        CHECK(!o.counter && scroll == 0x01ff0003);
    }
    o.input.colors = o.input.flags = 1;
    o.value = -16;
    o.layer = 2;
    int masks[] = {16, 32, 64, 96};
    BackgroundLoad load;
    GraphicsLoad_Init(&load);
    load.file = duel_file_load("duel2d/dialog_base.LZ5bg", 4, 0);
    unsigned short ctrl = 0x1e80, prev;
    memcpy(&prev, host_io + 12, 2);
    memcpy(host_io + 12, &ctrl, 2);
    GX_SetGraphicsMode(1, 0, 0);
    load.layer = 2;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x1e00;
    for (int i = 0; i < 4; i++) {
        int mask = masks[i];
        GX_SetBankForBGExtPltt(mask);
        o.slot = mask == 32 ? 1 : 3;
        o.input.palette = 0x1e00;
        unsigned char *end = host_vram + (mask == 16 ? 0x80000 : 0x90000) + 8192 * (o.slot + 1);
        memset(end - 512, 0xaa, 512);
        load.extendedSlot = o.slot;
        CHECK(pc_graphics_load(&load, NULL));
        CHECK(!memcmp(end - 512, (unsigned char *)load.file + 28, 512));
        CHECK(pc_main_bg_slot(o.slot) + 8192 == end);
        CHECK(host_io[3] & 64);
        BackgroundLoad only = load;
        only.map = only.tileOffset = -1;
        unsigned char tile = host_vram[0], cell = host_vram[0xf000];
        host_vram[0] ^= 1;
        host_vram[0xf000] ^= 1;
        memset(end - 512, 0xaa, 512);
        CHECK(pc_graphics_load(&only, NULL) && !memcmp(end - 512, (unsigned char *)load.file + 28, 512));
        CHECK(host_vram[0] == (tile ^ 1) && host_vram[0xf000] == (cell ^ 1));
        host_vram[0] = tile;
        host_vram[0xf000] = cell;
        for (int j = 0; j < 3; j++) {
            o.counter = j;
            CHECK(func_02027738(&o));
            unsigned short c;
            memcpy(&c, end - 2, 2);
            CHECK(c == (2 - j) * 0x2108);
            CHECK(func_0208cc08() == (unsigned)mask && (host_io[3] & 64));
            if (mask & 64)
                CHECK(host_io[0x246] == 0x8c);
        }
    }
    memcpy(host_io + 12, &prev, 2);
    duel_free(load.file);
    GX_SetBankForSubBGExtPltt(128);
    o.layer = 7;
    o.counter = 1;
    CHECK(func_02027738(&o) && host_sub_bg_ext[0x7ffe] == 8 && host_sub_bg_ext[0x7fff] == 0x21);
    memcpy(host_io + 0x240, saved, 10);
    host_io[3] = main;
    host_io[4099] = sub;
    CHECK(!duel_live_bytes(0));
    puts("EUR BG scroll and fade: eight layers and E/F/G/FG/H palettes OK");
    return 0;
}
