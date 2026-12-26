#include "game/ov002_battle.h"
#include "commands/screen.h"
#include "message/attack.h"
#include "field_draw.h"
static int check_attack_message(int first, int direct) {
    extern char data_ov002_022d1410[];
    BoardMessage *s = &data_ov002_022d1b7c, saved = *s;
    Ov002Battle previous = gOv002_Battle;
    PcFieldSequence sequence = data_ov002_022d1400;
    PcLifeHud hud = data_ov002_022d1af8;
    PcFieldMenu *menu = (void *)data_ov002_022d1410, prior = *menu;
    Ov002Duel duel = data_ov002_022cf16c;
    int local = data_ov002_022cd73c[1];
    int other = 1 - first;
    data_ov002_022cd73c[1] = 0;
    gOv002_Battle = (Ov002Battle){
        .player = first, .other = other, .direct = direct, .slot = 1, .otherSlot = direct ? 5 : 2};
    memset(menu, 0, sizeof *menu);
    data_ov002_022cf16c = (Ov002Duel){0};
    for (int i = 0; i < 2; i++) {
        int slot = i == first ? 1 : 2;
        if (direct && i == other)
            continue;
        int id = i == first ? 4007 : 4009;
        unsigned char *card = (unsigned char *)menu + i * 0xdc + slot * 20;
        card[0] = 1;
        card[11] = 0x40;
        memcpy(card + 12, &id, 4);
        Ov002Slot *cell = &data_ov002_022cf16c.players[i].slots[slot];
        cell->card.id = id;
        cell->card.player = i;
        cell->active = 1;
        gOv002_Battle.sides[i].atk = i == first ? 2500 : 1300;
    }
    for (int row = 0; row < 18; row++)
        for (int n = 0; n < 3; n++) {
            s->attackEffect[first] = data_ov002_022cce28[row].effect;
            s->strength[first] = n;
            CHECK(func_ov002_022b9544(s, first, 0));
            CHECK(!func_ov002_022b9544(s, first, -1));
        }
    data_ov002_022d1af8.change[other] = 0;
    s->first = -1;
    CHECK(func_ov002_0229ade0(12, other ? 0 : 500, other ? 500 : 0, 0));
    CHECK(s->mode == 2 && s->selected.side == first && s->selected.slot == 1);
    /* Isolate the message while board rendering is being brought up.
       The wrong model must keep step zero blocked past its initial delay. */
    for (int i = 0; i < 18; i++)
        CHECK(func_ov002_022b9da4(s) && !s->step && !s->cutIn);
    s->first = 4007;
    int ticks = 0, supports = 0, cutin = 0, damage_tick = 0;
    while (s->mode) {
        CHECK(++ticks < 300);
        func_ov002_022b9da4(s);
        if (s->cutIn) {
            CHECK(Script_IsOpen(s->cutIn));
            cutin++;
        }
        if (s->supports) {
            CHECK(Script_IsOpen(s->supports) && data_ov002_022d1af8.showLoss);
            supports++;
        }
        if (data_ov002_022d1af8.change[other] && !damage_tick)
            damage_tick = ticks;
        pc_collect_effects(data_ov002_022d28fc);
        CHECK(ScriptPlayer_Update());
        Object3d_Update();
        CHECK(ScriptPlayer_Draw());
        Object3d_Draw();
        int transfers = 0;
        while (func_02010b08() || func_0200c594())
            CHECK(++transfers < 512);
    }
    CHECK(!s->cutIn && !s->supports && !data_ov002_022d1af8.showLoss && !s->waiting);
    CHECK(s->cooldown == 12 && s->reserved3[0] == 10 && s->strength[first] == 2);
    CHECK(supports == (direct ? 84 : 114) && cutin == ticks - 1 && damage_tick == 76);
    CHECK(data_ov002_022d1af8.change[other] == -500 && data_02194340.users == 2);
    printf("EUR request 12: side %d direct %d, cut-in %d, supports %d, display damage at %d, end %d\n",
           first, direct, cutin, supports, damage_tick, ticks);
    data_ov002_022d1af8 = hud;
    data_ov002_022d1400 = sequence;
    data_ov002_022cf16c = duel;
    *menu = prior;
    data_ov002_022cd73c[1] = local;
    gOv002_Battle = previous;
    *s = saved;
    return 0;
}
