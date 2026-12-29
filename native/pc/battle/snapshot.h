#pragma once
#include "game/ov002_duel.h"
#include "game/ov002_battle.h"
#include <stddef.h>



_Static_assert(sizeof(AttackSnapshot)==68 &&
               offsetof(AttackSnapshot,targetCopy)==8 &&
               offsetof(AttackSnapshot,targetCount)==28,"EUR attack choices");
extern AttackSnapshot gOv002_AttackSnapshot;

int Ov002_HaveBattleParticipantsChanged(void);

static inline unsigned attack_copy(int player, int slot)
{
    Ov002CardWord card=gOv002_Duel.players[player & 1].slots[slot].card;
    return 2u*card.index + card.player;
}
