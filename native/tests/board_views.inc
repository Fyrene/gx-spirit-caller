#include "message/views.h"
static int check_views(void) {
    extern int func_0202bcb0(int);
    int old = gSharedState.searchPlace;
    for (int i = 0; i < 29; i++) {
        const BoardTerrain *entry = func_ov002_022bdf30(data_020c7ac4[i].key);
        CHECK(entry == data_020c7ac4 + i && entry->idx == i && gSharedState.searchPlace == i);
    }
    CHECK(!func_ov002_022bdf30(-1) && !func_ov002_022bdf30(4007));
    BoardMessage m = {0};
    int calls = 0, changed = 0;
    for (int i = 0; i < 614; i++) {
        const BoardView *v = data_020c9694 + i;
        CHECK(func_ov002_022bddf0(v->id) == v && gSharedState.searchPlace == i);
        CHECK(func_ov002_022bdd54(v->id) == data_020c7b44 + i);
        for (int active = 0; active < 2; active++)
            for (int side = 0; side < 2; side++) {
                char path[32] = {0}, previous[32];
                for (m.tick = 0; m.tick < 240; m.tick += 5) {
                    memcpy(previous, path, sizeof path);
                    int code = func_ov002_022b88c4(&m, v->id, active, side, path, -1, -1);
                    calls++;
                    if (code < 0)
                        CHECK(!memcmp(path, previous, sizeof path));
                    else {
                        changed++;
                        CHECK(path[0] && memchr(path, 0, sizeof path));
                    }
                }
            }
        CHECK(calls == (i + 1) * 192);
    }
    CHECK(changed==16160);
    printf("EUR animations: %d lookups, %d paths written\n", calls, changed);
    for (int i = 0; i < 56; i++) {
        const BoardPopup *p = data_020c8e84 + i;
        CHECK(func_ov002_022bde90(p->id) == p && gSharedState.searchPlace == i);
    }
    const BoardView *masked = func_ov002_022bddf0(0x1362);
    const BoardView *monster = func_ov002_022bddf0(0xfe0);
    const BoardPopup *popup = func_ov002_022bde90(0xfa7);
    const BoardPopup *masked_popup = func_ov002_022bde90(0x1362);
    CHECK(masked && monster && popup);
    unsigned lookups = 0;
    for (int id = 4000; id < 7040; id++) {
        int key = func_0202bcb0(id);
        const BoardView *v = NULL;
        const BoardPopup *p = NULL;
        for (int j = 0; j < 614; j++)
            if (data_020c9694[j].id == key)
                v = data_020c9694 + j;
        for (int j = 0; j < 56; j++)
            if (data_020c8e84[j].id == key)
                p = data_020c8e84 + j;
        CHECK(func_ov002_022bddf0(id) == v && func_ov002_022bde90(id) == p);
        int is_monster = Card_IsMonster(id);
        for (int side = 0; side < 2; ++side)
        for (int slot = 0; slot < 12; ++slot) {
            Ov002Slot *target = &data_ov002_022cf16c.players[side].slots[slot];
            unsigned saved = target->flags;
            for (int reveal = 0; reveal < 2; ++reveal)
            for (int fallback = 0; fallback < 2; ++fallback) {
                target->flags = (saved & ~0x400u) | reveal*0x400u;
                const BoardView *want = (is_monster || reveal) ? v : masked;
                const BoardPopup *show = (is_monster || reveal) ? p : masked_popup;
                if (!want && fallback) want = is_monster ? monster : masked;
                if (!show && fallback) show = popup;
                CHECK(func_ov002_022b9420(&m,id,fallback,side,slot) == want);
                CHECK(func_ov002_022b94b8(&m,id,fallback,side,slot) == show);
                const BoardAnimation *animation = want ? data_020c7b44 + (want - data_020c9694) : NULL;
                CHECK(func_ov002_022b9388(id,fallback,side,slot) == animation);
                ++lookups;
            }
            target->flags = saved;
        }
    }
    for (int side = 0; side < 2; side++) {
        Ov002Slot *slot = &data_ov002_022cf16c.players[side].slots[4];
        unsigned prior = slot->flags;
        slot->flags &= ~0x400u;
        CHECK(!Card_IsMonster(0x10f0));
        CHECK(func_ov002_022b9420(NULL, 0x10f0, 0, side, 4)->id == 0x1362);
        slot->flags |= 0x400;
        CHECK(func_ov002_022b9420(NULL, 0x10f0, 0, side, 4) == func_ov002_022bddf0(0x10f0));
        CHECK(func_ov002_022b94b8(NULL, 0x10f0, 1, side, 4)->id == 0xfa7);
        slot->flags = prior;
    }
    CHECK(lookups == 291840);
    printf("EUR view/animation/popup triples=%u\n",lookups);
    gSharedState.searchPlace = old;
    puts("EUR views: 29 terrains, 614 models, 56 camera rows, 3040 keys and two owners OK");
    return 0;
}
