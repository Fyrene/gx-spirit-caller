#include "game/ov002_duel.h"

typedef struct Card {
    u16 id;
    u16 side : 1;
    u16 unused2 : 13;
    u16 flipped : 1;
    u16 unused3 : 1;
    u16 unused4 : 5;
    u16 active : 1;
    u16 unused5 : 10;
    u16 pad[9];
    u16 effect;
    u16 owner : 1;
    u16 unused6 : 15;
} Card;
struct Positions { int side0; int side1; int pad[5]; int pos0; int pos1; };

extern struct Positions gOv002_Battle;
extern int Ov002_DestroySlots(void *a, int b);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveClayCharge(Card *card) {
    unsigned int flags = gOv002_Duel.flags;
    int mask = 0;
    if (flags & 1) return 0;
    flags >>= 1;
    if (!(flags & 1)) return 0;
    Ov002_BeginEventGroup();
    mask |= 1 << (gOv002_Battle.pos0 + (gOv002_Battle.side0 << 4));
    mask |= 1 << (gOv002_Battle.pos1 + (gOv002_Battle.side1 << 4));
    Ov002_DestroySlots(card, mask);
    Ov002_DealEffectDamage(card, 1 - card->side, 0x320);
    Ov002_EndEventGroup();
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveClayCharge)
