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
