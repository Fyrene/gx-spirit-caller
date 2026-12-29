#pragma once
#include "effect_walk.h"

typedef union {
    u32 raw;
    struct {
        u32 id : 9, side : 1, index : 4, f14 : 1, f15 : 1, f16 : 1, f17 : 1, other : 1, kind : 4,
            f23 : 1, rest : 8;
    } b;
} DepartureEvent;
_Static_assert(sizeof(DepartureEvent) == sizeof(u32), "packed event");
void Ov002_HandleSlotDepartureEffects(DepartureEvent event, Ov002Slot *self, int cause, u32 flags);
Ov002Node *Ov002_FindNodeWhereFromSlot(Ov002Slot *self, PcEffectVisitor visit, void *context);
int Ov002_TryTriggerLinkedNitroUnit(Ov002Node *node, void *context);
void Ov002_QueueDependentDepartures(Ov002Slot *, int, int, int);
int Ov002_QueueSlotDeparture(int, int, int, int, int);
void Ov002_SendBattleDestroyedMonster(Ov002Slot *, u32);
typedef struct {
    u16 f0;
    u16 flag0 : 1;
    u16 field : 5;
    u16 : 10;
} Card021c1e44;
int Ov002_QueueDestroyCardInBattleBuffer(Card021c1e44 *, int);
/* Fixed interior of duel_storage.S, not a standalone vector. */
_Alignas(8) extern Ov002Slot gOv002_SavedBattleSlots[2];
