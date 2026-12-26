#pragma once
#include "game/ov002_duel.h"
#include "game/ov002_battle.h"
#include <stddef.h>

typedef struct {
    unsigned attacker, count;
    unsigned copies[5], counts[5];
    int allowed[5];
} AttackSnapshot;

_Static_assert(sizeof(AttackSnapshot)==68 &&
               offsetof(AttackSnapshot,copies)==8 &&
               offsetof(AttackSnapshot,counts)==28,"EUR attack choices");
extern AttackSnapshot gOv002_AttackSnapshot;
void Ov002_SaveAttackChoices(void *destination);
int Ov002_HaveBattleParticipantsChanged(void);

static inline unsigned attack_copy(int player, int slot)
{
    Ov002CardWord card=data_ov002_022cf16c.players[player & 1].slots[slot].card;
    return 2u*card.index + card.player;
}
