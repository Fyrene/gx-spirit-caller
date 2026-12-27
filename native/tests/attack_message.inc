#include "game/ov002_battle.h"
#include "commands/screen.h"
#include "message/attack.h"
#include "field_draw.h"
#include "geometry_buffer.inc"
static int check_attack_message(int first, int direct, int integrated) {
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
    if (integrated && direct) {
        CHECK(func_ov002_022b809c(s, 26, 0));
        int intro = 0;
        while (s->mode) {
            CHECK(++intro <= 152);
            func_ov002_022b595c(s);
            pc_collect_effects(data_ov002_022d28fc.slots);
            CHECK(ScriptPlayer_Update());
            Object3d_Update();
            CHECK(ScriptPlayer_Draw());
            Object3d_Draw();
            CHECK(!swap_board());
            pc_move_resident_textures();
            int transfers = 0;
            while (func_02010b08() || func_0200c594())
                CHECK(++transfers < 512);
        }
        CHECK(intro == 152);
    }
    CHECK(func_ov002_0229ade0(12, other ? 0 : 500, other ? 500 : 0, 0));
    CHECK(s->mode == 2 && s->selected.side == first && s->selected.slot == 1);
    int before = 0;
    if (!integrated) {
        /* The wrong model must keep step zero blocked past its initial delay. */
        for (int i = 0; i < 18; i++)
            CHECK(func_ov002_022b9da4(s) && !s->step && !s->cutIn);
        s->first = 4007;
    }
    int ticks = 0, supports = 0, cutin = 0, damage_tick = 0;
    int ack = 0;
    while (s->mode) {
        CHECK(++ticks < 300);
        if (integrated) {
            int prior_model = s->first;
            func_ov002_022b595c(s);
            if (s->first == 4007 && !ack)
                ack = ticks;
            if (!cutin && !s->cutIn)
                before++;
            if (!cutin && s->cutIn)
                CHECK(prior_model == 4007);
        } else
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
        pc_collect_effects(data_ov002_022d28fc.slots);
        CHECK(ScriptPlayer_Update());
        Object3d_Update();
        CHECK(ScriptPlayer_Draw());
        Object3d_Draw();
        if (integrated)
            CHECK(!swap_board());
        if (integrated)
            pc_move_resident_textures();
        int transfers = 0;
        while (func_02010b08() || func_0200c594())
            CHECK(++transfers < 512);
    }
    CHECK(!s->cutIn && !s->supports && !data_ov002_022d1af8.showLoss && !s->waiting);
    CHECK(s->cooldown == 12 - integrated && s->reserved3[0] == 10 - integrated && s->strength[first] == 2);
    CHECK(supports == (direct ? 84 : 114) && cutin == ticks - before - 1 && damage_tick == before + 76);
    if (integrated)
        CHECK(before == 12 && ack == (direct ? 4 : 9));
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

/* A fresh script player keeps the camera and detail model alive for both
 * attacks. Its allocations are released before the isolated effect tests. */
static int check_board_attacks(void) {
    PcSoundDriver d = observer();
    void CardData_Free(void);
    CHECK(exercise_card_tables());
    CHECK(pc_sound_open(func_02006c0c("sound/ds_data_hed.sdat", 4, 0), 2880, d));
    CHECK(!check_exchange());
    pc_geometry_begin();
    CHECK(!check_attack_message(0, 1, 1));
    CHECK(!check_attack_message(1, 0, 1));
    CHECK(swaps == 152 + 182 + 212 && submitted >= swaps);
    printf("EUR board geometry: %u lists over %u swaps\n", submitted, swaps);
    pc_geometry_release();
    pc_bind_geometry(count_geometry);
    pc_sound_close();
    CardData_Free();
    return 0;
}
