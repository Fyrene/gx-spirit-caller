#include "attack/choice.h"

extern void func_ov002_02280a1c(int, int *, int *, int);
extern int func_ov002_0227b0b8(int, int, int);

static int check_attacks(void)
{
    Ov002Duel *d = &data_ov002_022cf16c;
    REQUIRE((uintptr_t)&data_ov002_022cd71c == (uintptr_t)&data_ov002_022cd538 + sizeof(AttackStatsBank));
    REQUIRE(pc_battle_stats(0, 5) == &data_ov002_022cd538.cards[1][0]);
    REQUIRE(pc_battle_stats(1, 5) == &data_ov002_022cd538.trailing);
    AttackChoice *choice = &data_ov002_022cd71c;
    for (int side = 0; side < 2; ++side) {
        memset(d, 0, sizeof *d);
        d->turnPlayer = side;
        d->players[0].lifePoints = d->players[1].lifePoints = 8000;
        Ov002Slot *source = &d->players[side].slots[1];
        Ov002Slot *target = &d->players[1-side].slots[3];
        source->card = (Ov002CardWord){.id=4007, .index=1, .player=side};
        source->active = 1;
        const Ov002Battle saved = gOv002_Battle;
        REQUIRE(Ov002_AiChooseAttackTarget(side, 1, 0, 0));
        REQUIRE(!memcmp(&saved, &gOv002_Battle, sizeof saved));
        REQUIRE(choice->direct && choice->source == 1 && choice->opponent_damage == 3000);
        REQUIRE(data_ov002_022cd538.cards[side][1].attack == 3000 && data_ov002_022cd538.cards[side][1].defense == 2500);

        target->card = (Ov002CardWord){.id=4009, .index=2, .player=1-side};
        target->active = 1;
        REQUIRE(Ov002_AiChooseAttackTarget(side, 1, 0, 0));
        REQUIRE(!memcmp(&saved, &gOv002_Battle, sizeof saved));
        REQUIRE(!choice->direct && choice->source == 1 && choice->target == 3);
        REQUIRE(choice->opponent_damage == 1800 && !choice->own_damage);
        REQUIRE(choice->lose_target && !choice->lose_source);
        REQUIRE(d->players[0].lifePoints == 8000 && d->players[1].lifePoints == 8000);

        Ov002Slot *alternative = &d->players[1-side].slots[4];
        alternative->card = (Ov002CardWord){.id=4008, .index=3, .player=1-side};
        alternative->active = 1;
        REQUIRE(Ov002_AiChooseAttackTarget(side, 1, 0, 0));
        REQUIRE(choice->target == 4 && choice->opponent_damage == 2200);
        unsigned mask = 24u << ((1-side)*16);
        REQUIRE(func_ov002_0228c584(1-side, mask, 1, 0) == 3);
        REQUIRE(func_ov002_0228c584(1-side, mask, 0, 1) == 4);
        REQUIRE(func_ov002_0228c584(1-side, 0, 1, 1) == -1);
        alternative->value = 1;
        REQUIRE(Ov002_AiChooseAttackTarget(side, 1, 0, 0));
        REQUIRE(choice->target == 3 && choice->opponent_damage == 1800);
        REQUIRE(!memcmp(&saved, &gOv002_Battle, sizeof saved));
        *alternative = (Ov002Slot){0};
        target->active = 0;
        int attack, defense;
        func_ov002_02280a1c(1-side, &attack, &defense, 1);
        REQUIRE(!attack && !defense);
        d->players[side].lifePoints = 999;
        func_ov002_02280a1c(1-side, &attack, &defense, 0);
        REQUIRE(attack == 1300 && defense == 2000 && !target->active);
        target->flags = 1u << 8;
        func_ov002_02280a1c(1-side, &attack, &defense, 0);
        REQUIRE(attack == 1200 && defense == 1000 && !target->active);
        REQUIRE(func_ov002_0227b0b8(side, -1, 0) == 3000);
        REQUIRE(func_ov002_0227b0b8(side, 1, 0) == -1);
    }
    memset(d, 0, sizeof *d);
    puts("EUR AI direct and monster attack estimates, both sides, hidden stats and battle restoration OK");
    return 0;
}
