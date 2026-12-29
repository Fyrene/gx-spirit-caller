#include "attack/choice.h"
#include "pick/target.h"
extern int Ov002_FilterAttackTribute(int, int, int);
extern int Ov002_FilterHandDiscardOrSend(int, int, int);

extern void Ov002_AiGetHighestAttackAndDefense(int, int *, int *, int);
extern int Ov002_AiGetHighestEligibleAttack(int, int, int);

#include "request_eur.inc"
#include "trial_eur.inc"
#include "links_eur.inc"
#include "replies_eur.inc"
#include "inbox_eur.inc"
#include "scene_eur.inc"
static int check_attacks(void)
{
    REQUIRE(!check_requests());
    REQUIRE(!check_summon_trials());
    REQUIRE(!check_trigger_links());
    REQUIRE(!check_ai_replies());
    REQUIRE(!check_duel_inbox());
    REQUIRE(!check_shared_scene());
    Ov002Duel *d = &gOv002_Duel;
    REQUIRE((uintptr_t)&gOv002_AiState_AttackPrediction == (uintptr_t)&gOv002_AiState_BattleStats + sizeof(AttackStatsBank));
    REQUIRE(pc_battle_stats(0, 5) == &gOv002_AiState_BattleStats.cards[1][0]);
    REQUIRE(pc_battle_stats(1, 5) == &gOv002_AiState_BattleStats.trailing);
    AttackChoice *choice = &gOv002_AiState_AttackPrediction;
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
        REQUIRE(gOv002_AiState_BattleStats.cards[side][1].attack == 3000 && gOv002_AiState_BattleStats.cards[side][1].defense == 2500);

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
        REQUIRE(Ov002_AiPickMaskedMonsterByStats(1-side, mask, 1, 0) == 3);
        REQUIRE(Ov002_AiPickMaskedMonsterByStats(1-side, mask, 0, 1) == 4);
        REQUIRE(Ov002_AiPickMaskedMonsterByStats(1-side, 0, 1, 1) == -1);
        alternative->value = 1;
        REQUIRE(Ov002_AiChooseAttackTarget(side, 1, 0, 0));
        REQUIRE(choice->target == 3 && choice->opponent_damage == 1800);
        REQUIRE(!memcmp(&saved, &gOv002_Battle, sizeof saved));
        *alternative = (Ov002Slot){0};
        target->active = 0;
        int attack, defense;
        Ov002_AiGetHighestAttackAndDefense(1-side, &attack, &defense, 1);
        REQUIRE(!attack && !defense);
        d->players[side].lifePoints = 999;
        Ov002_AiGetHighestAttackAndDefense(1-side, &attack, &defense, 0);
        REQUIRE(attack == 1300 && defense == 2000 && !target->active);
        target->flags = 1u << 8;
        Ov002_AiGetHighestAttackAndDefense(1-side, &attack, &defense, 0);
        REQUIRE(attack == 1200 && defense == 1000 && !target->active);
        REQUIRE(Ov002_AiGetHighestEligibleAttack(side, -1, 0) == 3000);
        REQUIRE(Ov002_AiGetHighestEligibleAttack(side, 1, 0) == -1);

        gOv002_Battle.player = side;
        gOv002_Battle.slot = 1;
        d->players[side].slots[2] = (Ov002Slot){
            .card={.id=4008, .index=4, .player=side}, .active=1};
        d->selectionDone = 0;
        d->selectionPlayer = 1 - side;
        d->actionSlot = 123;
        d->actionRunning = 42;
        Ov002_AiPickTarget(side, 1, Ov002_FilterAttackTribute);
        REQUIRE(d->selectionDone && d->selectedAction == 11);
        REQUIRE(d->actionSlot == 123 && d->actionRunning == 42 && d->selectionPlayer == side);
        REQUIRE(d->selectedPlayer == side && d->selectedArea == 2 && d->selectedIndex == 0);
        REQUIRE(d->selectedCopy == 8 + side && d->selectedId == 4008);
        gOv002_Battle = saved;

        d->requestPlayer = side;
        d->players[side].handCount = 2;
        d->players[side].hand[0] = (Ov002CardWord){.id=4009, .index=5, .player=side};
        d->players[side].hand[1] = (Ov002CardWord){.id=4007, .index=6, .player=side};
        d->selectionDone = 0;
        Ov002_AiPickTarget(side, 0x1678, Ov002_FilterHandDiscardOrSend);
        REQUIRE(d->selectionDone && d->selectedArea == 11 && d->selectedIndex == 1);
        REQUIRE(d->selectedCopy == 12 + side && d->selectedId == 4007);
        d->selectionDone = 0;
        d->requestValues[1] = 8;
        Ov002_AiPickTarget(side, 0x1678, Ov002_FilterHandDiscardOrSend);
        REQUIRE(!d->selectionDone);
        d->players[side].hand[0].id = 0x1537;
        Ov002_AiPickTarget(side, 0x1678, Ov002_FilterHandDiscardOrSend);
        REQUIRE(d->selectionDone && d->selectedArea == 11 && d->selectedIndex == 0);
        REQUIRE(d->selectedCopy == 10 + side && d->selectedId == 0x1537);
    }
    memset(d, 0, sizeof *d);
    puts("EUR AI attack estimates, hidden stats, battle restoration, tribute and hand filters for both sides OK");
    return 0;
}
