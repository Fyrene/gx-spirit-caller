#include "departure.h"
#include "game/ov002_battle.h"

extern unsigned int Card_GetType(int), Card_GetIcon(int);
extern int Card_IsMonster(int), Card_IsFusion(int), Card_IsToken(int), Card_IsSpirit(int),
    Card_IsArchfiend(int), Card_IsDestinyHero(int), Card_IsRoid(int);
extern int Ov002_GetEquippedSlot(int, int);
extern u16 Ov002_GetLinkedBattleSlot(int, int);
extern int Ov002_CountSlotEffects(int, int, int), Ov002_SlotHasEffect(int, int, int),
    Ov002_SlotHasEffectValue(int, int, int, int), Ov002_CopyHasEffect(int, int);
extern int Ov002_GetSlotCardId(int, int), Ov002_FindInDeckById(int, int),
    Ov002_IsCardActiveAt(int, int, int), Ov002_CountActiveCardsOf(int, int, int);
extern int Ov002_IsCardProhibited(int, int);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3,
                                     unsigned short arg4);
extern void Ov002_QueueCardActivation(int, int, int);
extern int Ov002_QueueLoseLifePointsByEffect(int, int, int, int);
extern void Ov002_AddPlayerEffect(int, int, int, int);
extern void Ov002_QueueSetSlotFlag(int, int, int, int);
extern int Ov002_TryTriggerEffect(int, int, int);
extern void Ov002_AddCountersToActiveCards(int, int), Ov002_QueueMarkPlayerActiveCardsById(int, int), Ov002_QueueMarkBothPlayersActiveCardsById(int);
#define SLOT_CARD(p, i) (&gOv002_Duel.players[(p) & 1].slots[i].card)
#define TOKEN(p) ((u16)((p)->player + (p)->index * 2))
#define PACK(s, t, k, id, mode)                                                                        \
    ((((u32)(s) << 31 & 0x80000000) | ((u32)(t) << 25 & 0x7e000000) | (mode)) |                        \
     ((u32)(k) << 16 & 0x1f0000) | (u16)(id))
void Ov002_HandleSlotDepartureEffects(DepartureEvent event, Ov002Slot *self, int arg2, u32 flags) {
    int side = event.b.side;
    int index = event.b.index;
    int id = self->card.id;
    int owner = self->card.player;
    int pos = self->card.index;
    int token = owner + pos * 2;
    int diff = event.b.other != event.b.side;
    int normal = !event.b.f23;
    int kind = event.b.kind == 14;
    int f15 = event.b.f15;
    int f16 = event.b.f16;
    int f19 = (flags & 0x80000) != 0;
    int f20 = (flags & 0x100000) != 0;
    int f21 = (flags & 0x200000) != 0;
    int f22 = (flags & 0x400000) != 0;
    int result = 0;
    int type = event.b.f16 ? 22 : 27;
    int attr;
    int p, allow;
    Ov002CardWord *rec;
    Ov002Node *node;
    u32 value;
    int i, j;
    if (f16)
        attr = gOv002_Battle.sides[gOv002_Battle.sides[1].packed == token].type;
    else
        attr = Ov002_GetSlotType(side, index);
    switch (id) {
    case 0xfd6:
    case 0x10d6:
    case 0x10dd:
    case 0x10df:
    case 0x10e0:
    case 0x10e7:
    case 0x11e4:
    case 0x13e9:
    case 0x1467:
    case 0x15b9:
    case 0x16cc:
    case 0x1796:
    case 0x17a5:
    case 0x1946:
        result = normal && kind;
        break;
    case 0x12a4:
        result = normal && kind && owner == side;
        break;
    case 0x1a8e:
        result = normal && kind && !f16;
        break;
    case 0x191a:
        result = self->active && normal && kind && (!f16 || gOv002_Battle.revealedId != id);
        break;
    case 0x1a90:
        if (!f16)
            break;
        /* fall through */
    case 0x1174:
    case 0x133b:
        if (normal && kind) {
            if ((f16 && gOv002_Battle.revealedId == id) || ((self->flags >> 5) & 1))
                result = 1;
            else if (Ov002_SlotHasEffect(side, index, 0x1174)) {
                result = 1;
                event.raw |= 0x800000;
            }
        }
        break;
    case 0x1185:
    case 0x12a2:
    case 0x1309:
    case 0x13e3:
    case 0x1687:
    case 0x16f5:
    case 0x17c5:
    case 0x19fe:
        result = kind;
        break;
    case 0x1294:
        result = f15;
        break;
    case 0x165c:
        result = f19 && f15 && kind && Ov002_GetEquippedSlot(side, index) != 0xffff &&
                 !(gOv002_Duel.flags & 1);
        break;
    case 0x14e9:
    case 0x163f:
    case 0x1aba:
        result = f15 && kind;
        break;
    case 0x1a8f:
        result = f15 && kind && !f16;
        break;
    case 0x1919:
    case 0x194a:
        if (owner != side)
            break;
        /* fall through */
    case 0x130b:
    case 0x1333:
    case 0x1335:
    case 0x1339:
    case 0x133a:
    case 0x133c:
    case 0x133e:
    case 0x133f:
    case 0x1342:
    case 0x139d:
    case 0x139e:
    case 0x13c7:
    case 0x14ab:
    case 0x14dd:
    case 0x14e7:
    case 0x14f6:
    case 0x152f:
    case 0x156c:
    case 0x156d:
    case 0x1591:
    case 0x1616:
    case 0x1642:
    case 0x16c7:
    case 0x16c8:
    case 0x17c3:
    case 0x17d6:
    case 0x17e5:
    case 0x17e6:
    case 0x1867:
    case 0x188f:
    case 0x18b7:
    case 0x18c5:
    case 0x18f4:
    case 0x18f7:
    case 0x1939:
    case 0x1950:
    case 0x196a:
    case 0x19c5:
    case 0x1a94:
    case 0x1b18:
    case 0x1b19:
    case 0x1b45:
    case 0x1b46:
    case 0x1b47:
    case 0x1b48:
    case 0x1b49:
    case 0x1b4a:
        result = f16 && f15 && kind;
        break;
    case 0x13ad:
    case 0x13b0:
    case 0x13b4:
    case 0x1612:
    case 0x172f:
        result = f16 && f15;
        break;
    case 0x174e:
    case 0x1a07:
        result = f16 && f15 && kind && gOv002_Battle.revealedId != id;
        break;
    case 0x1914:
        result = f15 && self->active && normal && (!f16 || gOv002_Battle.revealedId != id);
        break;
    case 0x16f6:
    case 0x1869:
    case 0x18aa:
    case 0x1951:
        result = normal && f15 && kind;
        break;
    case 0x19d2:
        result = !self->active && self->value && f15 && !f16 && kind;
        break;
    case 0x1435:
    case 0x1543:
    case 0x1544:
    case 0x1a5d:
        result = !self->active && f15 && kind;
        break;
    case 0x1a7d:
        result = !self->active && f15 && kind && diff && !Card_IsMonster(arg2);
        break;
    case 0x18d7:
        if (!self->active && f15 && !((gOv002_Duel.players[side].slots[index].flags >> 6) & 1))
            result = 3;
        break;
    case 0x150d:
        if (f19 && f15 && Ov002_GetEquippedSlot(side, index) != 0xffff &&
            !((gOv002_Duel.players[side].slots[index].flags >> 6) & 1))
            result = 3;
        break;
    case 0x1514:
        if (f19 && f15 && Ov002_GetEquippedSlot(side, index) != 0xffff &&
            !(gOv002_Duel.flags & 1) &&
            !((gOv002_Duel.players[side].slots[index].flags >> 6) & 1))
            result = 3;
        break;
    case 0x16fe:
        result = self->active && !f16 && f15;
        if (result) {
            DepartureEvent next;
            next.raw =
                (u16)(side ^ diff) | ((u16)gOv002_Duel.players[side].slots[index].counter << 16);
            event = next;
        }
        break;
    case 0x183d:
        result = self->active && normal;
        break;
    case 0x1841:
        if (f21 && kind && side == owner && side == (u8)Ov002_GetLinkedBattleSlot(side, index))
            result = 1;
        break;
    case 0x1842:
        result = f20 && kind;
        break;
    case 0x19b0:
        result = f20 && !f21 && f22;
        break;
    case 0x1a0c:
        result = f15 && kind && gOv002_Duel.players[side].slots[index].counter >= 4;
        break;
    case 0x1aa9:
        result = f15 && arg2 == id;
        break;
    case 0x1aad:
    case 0x1b2d:
        result = f15 && !f16 && diff && side == owner && kind;
        break;
    case 0x164f:
        if (normal && f15 && kind) {
            i = self->chain;
            while (i) {
                node = &gOv002_Duel.nodes[i];
                i = node->next;
                if (node->pair == 0x164f) {
                    Ov002_TryTriggerEffect(PACK(owner, type, event.b.kind, id, 0x400000), (u16)token,
                                        node->value);
                    break;
                }
            }
        }
        break;
    case 0x1668:
        if (normal && f15 && kind) {
            value = 0;
            i = self->chain;
            while (i) {
                node = &gOv002_Duel.nodes[i];
                i = node->next;
                if (node->pair == 0x1668)
                    value = node->value | (value << 16);
            }
            if (value)
                Ov002_TryTriggerEffect(PACK(owner, type, event.b.kind, id, 0x400000), (u16)token, value);
        }
        break;
    case 0x13a1:
        if (self->active && event.b.kind == 13)
            Ov002_TryTriggerEffect(PACK(owner, type, 13, id, 0x400000), (u16)token, event.raw);
        break;
    }
    if (Ov002_SlotHasEffect(side, index, 0x19ae))
        result = 0;
    if (!f16 && f15 && kind && index < 5 && Card_IsMonster(id) && Card_IsArchfiend(id)) {
        for (int slot1 = 0; slot1 < 2; slot1++)
            if (Ov002_IsCardActiveAt(slot1, 10, 0x169f)) {
                rec = SLOT_CARD(slot1, 10);
                Ov002_TryTriggerEffect(
                    PACK(slot1, type, 10, 0x169f, (((u32)(owner != slot1) << 24 & 0x1000000))) |
                        0x200000,
                    TOKEN(rec), event.raw);
            }
    }
    if (f15 && kind && index < 5 && Card_IsFusion(id)) {
        if (!f16)
            for (int slot2 = 0; slot2 < 2; slot2++)
                if (Ov002_IsCardActiveAt(slot2, 10, 0x187f)) {
                    rec = SLOT_CARD(slot2, 10);
                    Ov002_TryTriggerEffect(
                        PACK(slot2, type, 10, 0x187f, (((u32)(owner != slot2) << 24 & 0x1000000))) |
                            0x200000,
                        TOKEN(rec), event.raw);
                }
        for (j = 0; j < 2; j++) {
            i = gOv002_Duel.turnPlayer ^ j;
            for (int slot3 = 5; slot3 < 10; slot3++)
                if (Ov002_IsCardActiveAt(i, slot3, 0x1971))
                    Ov002_TryTriggerEffect(PACK(i, type, slot3, 0x1971, 0x200000), TOKEN(SLOT_CARD(i, slot3)),
                                        event.raw);
        }
    }
    if (f16 && kind && Ov002_CountActiveCardsOf(1 - side, 0x18d1, -1))
        Ov002_FindNodeWhereFromSlot(self, Ov002_TryTriggerLinkedNitroUnit, &event);
    if (f16 && kind && Card_IsRoid(id)) {
        for (int slot4 = 0; slot4 <= 4; slot4++)
            if (Ov002_IsCardActiveAt(side, slot4, 0x1a59))
                Ov002_TryTriggerEffect(PACK(side, type, slot4, 0x1a59, 0x200000), TOKEN(SLOT_CARD(side, slot4)),
                                    event.raw);
    }
    if (f16 && kind) {
        for (int slot5 = 0; slot5 <= 4; slot5++)
            if (Ov002_IsCardActiveAt(side, slot5, 0x1a58))
                Ov002_TryTriggerEffect(PACK(side, type, slot5, 0x1a58, 0x200000), TOKEN(SLOT_CARD(side, slot5)),
                                    event.raw);
    }
    if (id == 0x18aa && f15 && Ov002_FindInDeckById(side, 0x1445) >= 0)
        Ov002_TryTriggerEffect(PACK(side, type, 16, 0x1445, 0x400000), 0, event.raw);
    if (Card_GetType(id) == 11 && f15 && kind) {
        int slot6;
        for (slot6 = (int)gOv002_Duel.players[side].graveCount - 1; slot6 >= 0; slot6--) {
            rec = &gOv002_Duel.players[side & 1].grave[slot6];
            if (rec->id == 0x18ec && !rec->used)
                Ov002_TryTriggerEffect(PACK(side, type, 14, 0x18ec, 0x400000), TOKEN(rec), event.raw);
        }
        for (slot6 = (int)gOv002_Duel.players[side].handCount - 1; slot6 >= 0; slot6--) {
            rec = &gOv002_Duel.players[side & 1].hand[slot6];
            if (rec->id == 0x18ec)
                Ov002_TryTriggerEffect(PACK(side, type, 16, 0x18ec, 0x400000), TOKEN(rec), event.raw);
        }
    }
    if (f16 && kind && ((self->flags >> 25) & 1) && Ov002_CountSlotEffects(side, 11, 0x197d) == 1) {
        for (int slot8 = (int)gOv002_Duel.players[side].handCount - 1; slot8 >= 0; slot8--) {
            rec = &gOv002_Duel.players[side & 1].hand[slot8];
            if (rec->id == 0x197d)
                Ov002_TryTriggerEffect(PACK(side, type, 16, 0x197d, 0x400000), TOKEN(rec), event.raw);
        }
    }
    if (Card_GetType(id) == 9 && kind)
        for (int slot9 = 0; slot9 <= 4; slot9++)
            if (Ov002_IsCardActiveAt(owner, slot9, 0x1a8d))
                Ov002_QueueSetSlotFlag(owner, slot9, 5, 1);
    allow = Ov002_IsCardProhibited(id, token) == 0;
    if (Ov002_SlotHasEffectValue(gOv002_Duel.turnPlayer, 11, 0x15ff, token))
        allow = 0;
    switch (id) {
    case 0x14a5:
        if (allow && kind && !self->card.used) {
            Ov002_QueueCardActivation(owner, 14, token);
            Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)token);
        }
        break;
    case 0x1571:
        if (!allow)
            Ov002_AddPlayerEffect(owner, (u16)id, 5, (u16)token);
        break;
    case 0x15bd:
        if (f16 && f15)
            Ov002_QueueLoseLifePointsByEffect(self->counter, 500, 1, 0x1595);
        break;
    case 0x1670:
    case 0x1671:
    case 0x1672:
        if (f15)
            Ov002_QueueLoseLifePointsByEffect(side, 300, 0, 0x166a);
        break;
    case 0x16f9:
        if (allow && kind)
            Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)token);
        break;
    case 0x13a6:
        if (allow && normal && f15 && kind && !Ov002_CopyHasEffect(token, self->card.id))
            Ov002_AddPlayerEffect(owner, (u16)self->card.id, 1, (u16)token);
        break;
    case 0x1466:
        if (allow && side == owner && index < 5 && f15 && kind && diff)
            Ov002_AddPlayerEffect(side, (u16)id, 1, (u16)token);
        break;
    case 0x156b:
        if (!self->active)
            break;
    /* fall through */
    case 0x1522:
        if (allow && side == owner && index < 5 && !f16 && f15 && kind && diff) {
            p = owner == gOv002_Duel.turnPlayer
                    ? (gOv002_Duel.phase != 0) * 2
                    : 1;
            Ov002_AddPlayerEffect(owner, (u16)id, (u16)(((u8)(p & 15) << 4) | 1), (u16)token);
        }
        break;
    case 0x17de:
        if (allow && normal && kind && Card_GetType(arg2) == 22 && Card_GetIcon(arg2) == 4) {
            p = owner == gOv002_Duel.turnPlayer
                    ? (gOv002_Duel.phase != 0) * 2
                    : 1;
            Ov002_AddPlayerEffect(owner, (u16)id, (u16)(((u8)(p & 15) << 4) | 1), (u16)token);
        }
        break;
    case 0x185c:
        if (allow && index < 5 && !f16 && f15 && kind) {
            p = owner == gOv002_Duel.turnPlayer
                    ? (gOv002_Duel.phase != 0) * 2
                    : 1;
            Ov002_AddPlayerEffect(owner, (u16)id, (u16)(((u8)(p & 15) << 4) | 1), (u16)token);
        }
        break;
    case 0x18bc:
        if (allow && normal && event.b.kind == 15 && self->active &&
            (!f16 || gOv002_Battle.revealedId != id))
            Ov002_AddPlayerEffect(side, (u16)id, 1, (u16)token);
        break;
    case 0x19f7:
    case 0x19f8:
        if (allow && f16 && f15 && kind)
            Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)token);
        break;
    case 0x1a62:
        if (allow && f15 && kind)
            Ov002_AddPlayerEffect(
                owner, (u16)id,
                (u16)((((u8)((owner == gOv002_Duel.turnPlayer) + 1)) << 4) | 1),
                (u16)token);
        break;
    case 0x1a64:
        if (allow && f16 && f15 && kind)
            Ov002_AddPlayerEffect(
                owner, (u16)id,
                (u16)((((u8)((owner == gOv002_Duel.turnPlayer) + 1)) << 4) | 1),
                (u16)token);
        break;
    case 0x1a9f:
        if (owner == side && index >= 5 && !self->active && diff && f15 && !f16 && kind)
            Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)token);
        break;
    }
    if (normal) {
        if (f15 && attr == 17 && Ov002_CountFaceUpCardsOf(side, 0x1782)) {
            for (j = 5; j <= 10; j++)
                if (Ov002_IsCardActiveAt(side, j, 0x1843)) {
                    Ov002_QueueAddSlotEffect(side, j, 0x1843, 2, 0);

                    for (i = 0; i <= 4; i++)
                        if (Ov002_GetSlotCardId(side, i) == 0x1782 && gOv002_Duel.players[side].slots[i].active &&
                            !(gOv002_Duel.leavingSlots & (1 << (i + (side << 4)))))
                            Ov002_QueueAddSlotEffect(side, i, (u16)((u8)side | ((u8)j << 8)), 8, 0);
                }
        }
        if (f15 && self->active) {
            if (attr == 11)
                Ov002_QueueMarkBothPlayersActiveCardsById(0x1862);
            if (attr == 16)
                Ov002_QueueMarkPlayerActiveCardsById(side, 0x1875);
        }
        if (attr == 1 && (flags & 0x1000))
            Ov002_AddPlayerEffect(side, 0x14e2, 2, 0);
    }
    if (f16 && kind && Card_IsDestinyHero(id))
        for (int slot11 = 0; slot11 <= 4; slot11++)
            if (slot11 != index && Ov002_IsCardActiveAt(side, slot11, 0x1a03)) {
                p = owner == gOv002_Duel.turnPlayer ? 2 : 1;
                Ov002_QueueAddSlotEffect(side, slot11, 0x1a03, (u16)(((u8)(p & 15) << 4) | 2),
                                         (u16)token);
            }
    if (event.b.kind == 11 && index < 5 && !Card_IsToken(id)) {
        Ov002_QueueMarkBothPlayersActiveCardsById(0x142c);
        if (event.b.f17 && Card_IsSpirit(id))
            Ov002_QueueMarkBothPlayersActiveCardsById(0x151a);
        Ov002_AddCountersToActiveCards(0x18b2, 1 << (owner * 8));
    }
    switch (result) {
    case 1:
        Ov002_TryTriggerEffect(PACK(owner, type, event.b.kind, id, 0x400000), (u16)token, event.raw);
        return;
    case 2:
        return;
    case 3:
        Ov002_TryTriggerEffect(PACK(side, type, index, id, 0x200000), (u16)token, event.raw);
        return;
    }
}
