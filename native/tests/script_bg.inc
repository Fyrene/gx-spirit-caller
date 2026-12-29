#include "script_bg.h"
static int check_bg_pool(void) {
    extern unsigned char host_io[];
    extern int Script_InitShared(int);
    extern int Script_AllocMotionSlot(int), Script_FreeMotionSlot(int);
    unsigned commands[8] = {0};
    CHECK(Script_InitShared(1) && Script_InitBackgroundPool(8));
    PcScriptBg *layers[8];
    for (int i = 0; i < 8; i++) {
        PcScriptBg *o = layers[i] = Script_CreateBackground(commands + i);
        CHECK(o && o->state.pc == commands + i && !o->active);
        o->layer = i;
        o->priority = 3 - i % 4;
        o->visible = o->active = o->loaded = o->busy = 1;
        o->motion.id = Script_AllocMotionSlot(30 + i);
        o->motion.active = 1;
        CHECK(o->motion.id == i + 1);
        o->palette = Memory_AllocForGroup(32, 4, 0);
        Script_FinishBackgroundLoad(o);
        CHECK(!o->busy && o->loaded && Script_UpdateBackgroundPlanes(o));
        unsigned char *reg = host_io + 4096 * (i / 4) + 8 + 2 * (i % 4);
        *reg = 0xcc;
        CHECK(Script_SetBackgroundPriority(o) && *reg == 0xcc + o->priority);
    }
    CHECK(!Script_CreateBackground(commands));
    for (int i = 0; i < 2; i++) {
        unsigned char *planes = host_io + 4096 * i + 1;
        CHECK((*planes & 15) == 15);
        PcScriptBg *o = layers[4 * i + 1];
        CHECK(Script_ReleaseBackground(o) && !o->active && !o->visible && !o->palette && !Script_ReleaseBackground(o));
        CHECK(o->motion.id == -1 && !o->motion.active);
        CHECK((*planes & 15) == 13);
        CHECK(Script_CreateBackground(commands) == o && !o->loaded);
        memset(host_palette + 1024 * i, 0x55, 4);
    }
    CHECK(Script_FreeBackgroundPool() && !duel_live_bytes(0));
    for (int i = 1; i <= 8; i++)
        CHECK(!Script_FreeMotionSlot(i));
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
    extern unsigned char host_main_bg_ext[2][0x8000];
    extern unsigned Vram_GetBgExtPaletteBanks(void);
    unsigned char saved[10], main = host_io[3], sub = host_io[4099];
    memcpy(saved, host_io + 0x240, 10);
    /* This standalone map at 0xf000 uses A while E/F/G supply palettes. */
    GX_SetBankForLCDC(0x60);
    GX_SetBankForBG(1);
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
            CHECK(Script_DrawBackground(&o));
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
    GraphicsLoadRequest load;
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
        o.target.palette_slot = mask == 32 ? 1 : 3;
        o.input.palette = 0x1e00;
        unsigned char *end = host_main_bg_ext[mask != 16] + 8192 * (o.target.palette_slot + 1);
        unsigned char *sub_tile = host_vram + (mask == 16 ? 0x80000 : 0x90000) + 8192 * (o.target.palette_slot + 1) - 512;
        unsigned char saved_tile[512];
        memcpy(saved_tile, sub_tile, sizeof saved_tile);
        memset(end - 512, 0xaa, 512);
        load.extendedSlot = o.target.palette_slot;
        CHECK(pc_graphics_load(&load, NULL));
        CHECK(!memcmp(end - 512, (unsigned char *)load.file + 28, 512));
        CHECK(pc_main_bg_slot(o.target.palette_slot) + 8192 == end);
        CHECK(host_io[3] & 64);
        GraphicsLoadRequest only = load;
        only.map = only.tileOffset = -1;
        unsigned char tile = host_vram[0], cell = host_vram[0xf000];
        host_vram[0] ^= 1;
        host_vram[0xf000] ^= 1;
        memset(end - 512, 0xaa, 512);
        CHECK(pc_graphics_load(&only, NULL) &&
              !memcmp(end - 512, (unsigned char *)load.file + 28, 512));
        CHECK(host_vram[0] == (tile ^ 1) && host_vram[0xf000] == (cell ^ 1));
        host_vram[0] = tile;
        host_vram[0xf000] = cell;
        for (int j = 0; j < 3; j++) {
            o.counter = j;
            CHECK(Script_DrawBackground(&o));
            unsigned short c;
            memcpy(&c, end - 2, 2);
            CHECK(c == (2 - j) * 0x2108);
            CHECK(Vram_GetBgExtPaletteBanks() == (unsigned)mask && (host_io[3] & 64));
            if (mask & 64)
                CHECK(host_io[0x246] == 0x8c);
        }
        CHECK(!memcmp(saved_tile, sub_tile, sizeof saved_tile));
    }
    memcpy(host_io + 12, &prev, 2);
    duel_free(load.file);
    GX_SetBankForSubBGExtPltt(128);
    o.layer = 7;
    o.counter = 1;
    CHECK(Script_DrawBackground(&o) && host_sub_bg_ext[0x7ffe] == 8 && host_sub_bg_ext[0x7fff] == 0x21);
    memcpy(host_io + 0x240, saved, 10);
    host_io[3] = main;
    host_io[4099] = sub;
    CHECK(!duel_live_bytes(0));
    puts("EUR BG scroll and fade: eight layers and E/F/G/FG/H palettes OK");
    return 0;
}

static int check_bg_input(void) {
    extern int Script_InitShared(int);
    extern unsigned char host_io[];
    unsigned script[] = {0xf0000000};
    char path[] = "duel2d/dialog_base.LZ5bg";
    for (int i = 0; i < 8; i++) {
        CHECK(Script_InitShared(1) && Script_InitBackgroundPool(1));
        PcScriptBg *o = Script_CreateBackground(script);
        o->layer = i;
        o->state.values[4] = 71;
        PcBgInput r = {
            .name = path, .colors = 1, .offset = 0x4060, .flags = 2, .position = {.x = -48, .y = 32}};
        CHECK(Script_ResetBackground(o, &r) && o->busy && o->motion.id == -1);
        CHECK(o->state.pc == script && o->state.values[4] == 71 && o->target.x == 125 && o->target.y == 2);
        const Request *q = duel_pending(0);
        CHECK(q && q->arg == o && q->sub == &o->target && q->type == 1 &&
              !strcmp((char *)q->name, path));
        CHECK(q->sub->a == 96 && !q->sub->b && q->sub->mode == i + (i >= 4));
        unsigned short ctrl;
        memcpy(&ctrl, host_io + 4096 * (i / 4) + 8 + 2 * (i % 4), 2);
        CHECK((ctrl & 0x1fbc) == (0x88 | ((i % 4) << 9)));
        unsigned local = i % 4;
        CHECK(q->sub->palette_slot == (local < 2 && (ctrl & 0x2000) ? local + 2 : local));
        CHECK(Script_SetBackgroundPaletteTransition(o, 16, 0) && o->palette && !o->animate && !o->duration);
        CHECK(q->sub->a == 96 && q->sub->b == -1 && q->arg == o && q->callback);
        unsigned char *p = host_palette + 1024 * (i / 4);
        CHECK(p[0] == 255 && p[1] == 127 && p[510] == 255 && p[511] == 127);
        q->callback(q->arg);
        CHECK(!o->busy);
        CHECK(Script_SetBackgroundPaletteTransition(o, -16, 4) && o->animate);
        CHECK(Script_DrawBackground(o) && !memcmp(p, o->palette, 512));
        CHECK(Script_DrawBackground(o) && Script_DrawBackground(o) && !p[0] && !p[1] && !p[510] && !p[511]);
        CHECK(Script_SetBackgroundPaletteTransition(o, 0, -1) && !o->palette && !o->animate);
        CHECK(Script_InitShared(1) && Script_FreeBackgroundPool() && !duel_live_bytes(0));
    }
    puts(
        "EUR background requests: cursor, callback, palette cancellation and fades on eight layers OK");
    return 0;
}
static int check_bg_commands(const PcScriptPools *pools) {
    extern int Script_InitShared(int), Script_SetPath(int, void *);
    extern unsigned char host_io[];
    char path[] = "duel2d/dialog_base.LZ5bg";
    for (unsigned side = 0; side < 2; side++) {
        unsigned cmds[] = {0x74000001 + side * 4,
                           0x78000003,
                           0x75000001,
                           0x76000000,
                           0xfffe0003,
                           0,
                           0x4e020006,
                           0x6e000000,
                           0x6c000000,
                           4,
                           8,
                           0x00020001,
                           3,
                           0x6d000000,
                           0x00040010,
                           0x6b000000,
                           0,
                           0,
                           0,
                           0xf0000000};
        CHECK(Script_InitShared(1) && Script_InitBackgroundPool(1) && Script_SetPath(6, path));
        PcScriptBg *o = Script_CreateBackground(cmds);
        o->active = o->loaded = o->input.colors = 1;
        o->motion.id = -1;
        unsigned char *p = host_palette + 1024 * side;
        memset(p, 0xcc, 16);
        CHECK(pc_update_bg(o, pools) && o->busy && o->state.pc == cmds + 7 && o->state.timer == 1);
        CHECK(o->input.name == path && o->position.x == 48 && o->position.y == -32 &&
              o->motion.vector.y == -32);
        CHECK((host_io[4096 * side + 10] & 3) == 3 && (host_io[4096 * side + 1] & 2));
        CHECK(pc_update_bg(o, pools) && o->state.pc == cmds + 7 && o->state.timer == 2 && p[4] == 0xcc);
        const Request *q = duel_pending(0);
        CHECK(q && q->callback && q->arg == o);
        q->callback(q->arg);
        CHECK(pc_update_bg(o, pools) && !o->busy && o->state.pc == cmds + 19 && o->state.timer == 1);
        CHECK(o->animate && o->palette && o->duration == 4 && o->value == 16);
        CHECK(p[3] == 0xcc && p[12] == 0xcc);
        for (int i = 4; i < 12; i += 2)
            CHECK(p[i] == 0x41 && p[i + 1] == 0x0c);
        unsigned release[] = {0x77000000, 0x0003ffff, 4, 0x73000000, 0xf0000000};
        o->state.pc = release;
        CHECK(pc_update_bg(o, pools) && !o->active && !o->palette && o->state.pc == release + 4);
        CHECK(o->position.x == -16 && o->position.y == 48 && o->position.z == 64);
        CHECK(Script_InitShared(1) && Script_FreeBackgroundPool() && !duel_live_bytes(0));
    }
    puts("BG commands: blocked cursor, callback, 32-bit size, motion and release on both engines OK");
    return 0;
}
