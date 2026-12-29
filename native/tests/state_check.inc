#include "state/departure.h"
extern void Ov002_QueueSetDuelFlag(int, int);
extern void Ov002_QueueSetPlayerFlag(int, int, int);
extern void Ov002_UpdateEffectNode(int, int, int, int, int);
extern u16 Ov002_FindActiveLinkSourceByFlag5(int, int, int, int);
extern int Ov002_HasPendingEffectForCopy(int);
extern int Ov002_RecheckFieldSpell(void);
extern int Ov002_RecheckConvulsionOfNature(void);
extern int Ov002_AiFindLevelUpCard(int, int);

extern int Ov002_EndPhaseSuperRejuvenation(int);
extern int Ov002_EndPhaseTwinHeadedBehemoth(int);
extern int Ov002_CountSlotEffectsByKind(int, int, int, int);
extern int Ov002_CountSlotEffectsByValue(int, int, int, int);

static int check_state_providers(Ov002Duel *d, LegacyEvents *events)
{
    const Ov002Battle old_battle = gOv002_Battle;
    const Ov002Duel original = *d;
    const LegacyEvents saved = *events;
    PcCommandQueue *q = &gOv002_CommandQueue;
    const PcCommandQueue previous = *q;
    memset(events, 0, sizeof *events);
    events->entries[0].copy_bits = (257u << 6) | 0x803f;
    events->entries[1].copy = 511;
    events->primary_count = 1;
    VERIFY(Ov002_HasPendingEffectForCopy(257) && !Ov002_HasPendingEffectForCopy(511));
    events->primary_count = 2;
    VERIFY(Ov002_HasPendingEffectForCopy(511) && !Ov002_HasPendingEffectForCopy(1));
    for (int side = 0; side < 2; ++side) {
        memset(d, 0, sizeof *d);
        Ov002Player *p = &d->players[side];
        d->battleStep = 77;
        d->unk1d24 = 99;
        VERIFY(Ov002_EndPhaseSuperRejuvenation(side) && d->scanIndex == 2);
        d->scanIndex = 1;
        VERIFY(Ov002_EndPhaseTwinHeadedBehemoth(side) && d->scanIndex == 2);
        VERIFY(d->unk1d24 == 99 && d->battleStep == 77);
        p->slots[11].chain = 6;
        d->nodes[6] = (Ov002Node){.kind=2, .pair=0x17b0, .value=4, .next=7};
        d->nodes[7] = (Ov002Node){.kind=1, .pair=0x17b0, .value=4, .next=8};
        d->nodes[8] = (Ov002Node){.kind=6, .pair=0x17b0, .value=4};
        VERIFY(Ov002_CountSlotEffectsByKind(side,11,0x17b0,1) == 1);
        VERIFY(Ov002_CountSlotEffectsByValue(side,11,0x17b0,4) == 2);
        VERIFY(!Ov002_CountSlotEffectsByValue(1-side,11,0x17b0,4));
        p->slots[11].chain = 0;
        q->count = 0;
        for (int repeat = 0; repeat < 2; ++repeat) {
            Ov002_QueueSetDuelFlag(2, 1);
            Ov002_QueueSetPlayerFlag(side, 7, 1);
        }
        VERIFY(d->flags == 4 && p->slots[11].flags == 128);
        VERIFY(!d->players[1-side].slots[11].flags && q->count == 2);
        VERIFY(q->entries[0].number == 9 && q->entries[0].kind == 2 && q->entries[0].id == 1);
        VERIFY(q->entries[1].number == (0x22 | side << 15) && q->entries[1].kind == 7);
        VERIFY(Ov002_RecheckConvulsionOfNature() && q->count == 3);
        VERIFY(q->entries[2].number == 0x59 && !q->entries[2].kind);
        Ov002_QueueSetDuelFlag(2, 0);
        Ov002_QueueSetPlayerFlag(side, 7, 0);
        VERIFY(!d->flags && !p->slots[11].flags && q->count == 5);
        VERIFY(!Ov002_RecheckConvulsionOfNature() && q->count == 5);

        p->slots[10].card.id = 0x150b;
        p->slots[10].active = 1;
        d->leavingSlots = 1u << (10 + side * 16);
        VERIFY(!Ov002_RecheckFieldSpell());
        d->leavingSlots = 0;
        VERIFY(Ov002_RecheckFieldSpell() && q->count == 6);
        VERIFY(q->entries[5].number == 0x14 && q->entries[5].kind == 0x150b);
        d->fieldSpell = 0x150b;
        VERIFY(!Ov002_RecheckFieldSpell());

        p->slots[1].chain = 4;
        p->slots[3].card.id = 0x184b;
        p->slots[3].active = 1;
        d->nodes[4].kind = 6;
        d->nodes[4].pair = 3 * 256 + side;
        VERIFY(Ov002_FindActiveLinkSourceByFlag5(side, 1, 0x184b, 0) == 768 + side);
        VERIFY(Ov002_FindActiveLinkSourceByFlag5(side, 1, 0x184b, 1) == 0xffff);
        Ov002_UpdateEffectNode(0, 0, 4, 2, 17);
        VERIFY(d->nodes[4].pair == 0x184b && d->nodes[4].value == 17);
        Ov002_UpdateEffectNode(0, 0, 4, 0, 9);
        VERIFY(!d->nodes[4].pair && d->nodes[4].kind == 1);

        Ov002Slot *target = &p->slots[2];
        target->card.id = 4001;
        target->card.index = 7;
        target->card.player = side;
        target->active = 1;
        target->value = 1;
        q->count = 0;
        d->leavingSlots = 1u << (2 + 16 * side);
        VERIFY(!Ov002_QueueSlotDeparture(side, 2, 14, 2, 0) && !q->count);
        d->leavingSlots = 0;
        VERIFY(Ov002_QueueSlotDeparture(side, 2, 14, 2, 0));
        const u32 expected = (14u + side) | ((u32)side << 9) | (2u << 10) |
                             (1u << 14) | (1u << 15) | (1u << 17) | ((u32)side << 18) | (14u << 19);
        VERIFY(events->reactions.kind[0] == 0x1b && events->reactions.value[0] == expected);
        VERIFY(q->count && q->entries[0].number == (0x31 | side << 15));
        gOv002_Battle = (Ov002Battle){.player=0, .other=1, .slot=2, .otherSlot=2};
        gOv002_SavedBattleSlots[side] = *target;
        Card021c1e44 request = {.f0=4000, .flag0=side};
        q->count = 0;
        VERIFY(Ov002_QueueDestroyCardInBattleBuffer(&request, side));
        VERIFY(q->count && q->entries[0].kind == 0xff02);
        VERIFY(events->reactions.kind[0] == 0x1b && events->reactions.value[0] == expected);
        q->count = 0;
        Ov002_SendBattleDestroyedMonster(target, expected);
        VERIFY(q->count && q->entries[0].number == (0x32 | side << 15));
        VERIFY(events->reactions.kind[0] == 0x16 && events->reactions.value[0] == expected);
        target->chain = 4;
        d->nodes[4].value = 55;
        int wanted = 55;
        VERIFY(Ov002_FindNodeWhereFromSlot(target, stop_on_value, &wanted) == &d->nodes[4]);
        wanted = 56;
        VERIFY(!Ov002_FindNodeWhereFromSlot(target, stop_on_value, &wanted));
        /* Pair of linked cards. Both sides point back to the other card.
         * The pending mask must stop recursion on the second visit. */
        d->nodes[4] = (Ov002Node){.kind=10, .pair=(5 << 8) | (1-side)};
        d->nodes[5] = (Ov002Node){.kind=10, .pair=(2 << 8) | side};
        Ov002Slot *linked = &d->players[1-side].slots[5];
        linked->chain = 5;
        linked->card.id = 4000;
        linked->card.player = 1-side;
        linked->card.index = 6;
        d->leavingSlots = 0;
        q->count = 0;
        VERIFY(Ov002_QueueSlotDeparture(side, 2, 14, 2, 0));
        VERIFY(q->count == 2 && q->entries[1].number == (0x31 | (1-side) << 15));
        VERIFY(q->entries[1].kind == 5 && q->entries[1].flags == 12 + (1-side));
        VERIFY(d->leavingSlots == ((1u << (2 + 16 * side)) | (1u << (5 + 16 * (1-side)))));
        VERIFY(!Ov002_QueueSlotDeparture(1-side, 5, 14, 2, 0) && q->count == 2);
        PcAiCard candidate = {.side=side};
        p->slots[3].card.id = 0x1823;
        VERIFY(!Ov002_AiFindLevelUpCard(side, 3));
        p->slots[3].card.id = 0x1906;
        VERIFY(!test_Ov002_AiUsesLevelUp(&candidate, NULL));
        p->slots[3].card.id = 0x1822;
        p->deckCount = 2;
        p->deck[1].id = 0x185e;
        VERIFY(Ov002_AiFindLevelUpCard(side, 3) == 0x185e);
        VERIFY(test_Ov002_AiUsesLevelUp(&candidate, NULL));
        p->deckCount = 0;
        VERIFY(!test_Ov002_AiUsesLevelUp(&candidate, NULL));
        p->handCount = 1;
        p->hand[0].id = 0x185e;
        VERIFY(test_Ov002_AiUsesLevelUp(&candidate, NULL));
    }
    gOv002_Battle = old_battle;
    *q = previous;
    *events = saved;
    *d = original;
    return 0;
}
