#include "summon.h"
#include "attack/stats.h"
#include "effects/effects.h"
#include "ai/tests.h"

extern int gOv002_Battle[];
int Ov002_CountActiveCards(int);
int Ov002_CountMonsters(int);
int Ov002_CountSpellsAndTraps(int);
int Ov002_CountMonstersInHand(int);
int Ov002_CountInHandAtOrAboveLevel(int, int);
int Ov002_GetSlotAttack(int, int);
int Ov002_GetSlotCardId(int, int);
int func_ov002_021ca3f0(int, int);
int func_ov002_021feb08(PcTrigger *);
int func_ov002_0223f6c4(PcTrigger *);
int Ov002_CountListableCards(int, int, int);
int func_ov002_0227db10(int, int, int);
int func_ov002_0227dce4(int);
int func_ov002_02280df4(PcTrigger *, int, int, int);
int func_ov002_0228c864(int, unsigned, int (*)(int, int));

int func_ov002_0228dde0(int side, int slot) {
    Ov002CardStats stats;
    Ov002_ComputeCardStats(side, slot, &stats);
    return stats.defense - stats.attack;
}

int func_ov002_0227dd6c(int side, int (*fn)(int)) {
    int count = 0;
    Ov002Slot *slots = data_ov002_022cf16c.players[side & 1].slots;
    for (int i = 0; i < 5; i++) {
        u32 w = slots[i].flags;
        if (slots[i].active & ~((w >> 6) & 1) & ~(((w >> 1) | (w >> 2)) & 1))
            if (fn(Ov002_GetSlotCardId(side, i)))
                count++;
    }
    return count;
}

/* 0227ddf8. Keep the original trigger as a pointer through the slot
 * filters and scoring callback. EUR player aliases are typed fields. */
int func_ov002_0227ddf8(PcTrigger *self) {
    int side = self->side ^ self->flag14;
    Ov002Player *players = data_ov002_022cf16c.players;
    Ov002Player *owner = players + self->side;
    data_ov002_022cd524 = side;
    switch (self->id) {
    case 0x10d6:
        return Ov002_CountMonsters(side) > 1;
    case 0x12a3:
        return owner->slots[self->slot].value == 0;
    case 0x1200:
    case 0x17e2:
        return Ov002_CountFittingSlotsOf(self, 1 - self->side) > 0;
    case 0x13e3:
        return func_ov002_02280df4(self, 1 - self->side, -1, 0) >= 0;
    case 0x1657:
        if (gOv002_Battle[0] != gOv002_Battle[1]) {
            Ov002CardWord card = owner->slots[self->slot].card;
            if (self->index != card.index * 2 + card.player)
                return 1;
            if (self->side == gOv002_Battle[0] &&
                players[gOv002_Battle[1] & 1].slots[gOv002_Battle[8]].card.id)
                return 1;
        }
        return 0;
    case 0x14ab:
        return owner->lifePoints >= 0x1194;
    case 0x19cb:
        if (!func_ov002_021ca3f0(self->side, self->id) || Ov002_CountActiveCards(0x1398))
            return 0;
        /* fall through */
    case 0x1181:
        return !func_ov002_021feb08(self);
    case 0x18e0:
        return Ov002_CountSpellsAndTraps(1 - side) > 0;
    case 0x1593:
        return !owner->slots[10].card.id;
    case 0x1333:
    case 0x1335:
    case 0x133c:
    case 0x133e:
    case 0x133f:
    case 0x1342:
    case 0x18f4:
    case 0x1939:
        if (func_ov002_0227dd6c(1 - side, func_ov002_0227dce4))
            return 0;
        /* fall through */
    case 0x1293:
    case 0x136a:
    case 0x139d:
    case 0x152f:
    case 0x15b6:
    case 0x1612:
    case 0x17c5:
    case 0x17e5:
    case 0x17e6:
    case 0x1807:
    case 0x180b:
    case 0x180c:
    case 0x183d:
    case 0x1867:
    case 0x1919:
    case 0x194f:
    case 0x19c5:
    case 0x1a1a:
        return Ov002_CountListableCards(side, self->id, func_ov002_0223f6c4(self)) > 0;
    case 0x16cb:
    case 0x17e3:
    case 0x1826:
    case 0x1861:
    case 0x19d3:
    case 0x19d4: {
        int count = 0;
        int value = Ov002_GetSlotAttack(self->side, self->slot);
        int other = 1 - side;
        for (int i = 0; i <= 4; i++) {
            Ov002Slot *slot = players[other].slots + i;
            if (slot->card.id) {
                Ov002CardStats stats;
                func_ov002_0227b090(other, i, &stats);
                if (value > (slot->value ? stats.defense : stats.attack))
                    return 1;
                count++;
            }
        }
        return count == 0;
    }
    case 0x1967:
        for (unsigned i = 0; i < players[side].handCount; i++)
            if (func_ov002_0227db10(players[side].hand[i].id, 0, 0))
                return 1;
        return 0;
    case 0x14c4:
    case 0x1a97:
        if (Ov002_CountListableCards(side, self->id, func_ov002_0223f6c4(self)))
            return Ov002_CountMonstersInHand(side) < 2;
        return 0;
    case 0x1984:
        if (players[side].deckCount == 1)
            return 1;
        return test_func_ov002_02296fa4(self, NULL);
    case 0x16cd:
        return players[side].deckCount >= 5;
    case 0x175d:
        return func_ov002_0228c864(self->side, func_ov002_022576d8(self), func_ov002_0228dde0) >= 0;
    case 0x1a6d:
    case 0x1a6e:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        return 0;
    case 0x1a61:
        if (Ov002_CountInHandAtOrAboveLevel(self->side, 5))
            return 1;
        return Ov002_CountMonstersInHand(self->side) >= 3;
    default:
        return 1;
    }
}
