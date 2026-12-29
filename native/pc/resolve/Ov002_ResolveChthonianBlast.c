typedef unsigned short u16;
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
extern unsigned Ov002_DestroySlots(void *, unsigned);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ResolveDestroyByExtremeStat(void *);
extern struct { char pad[0x5a8]; int state; int value; } gOv002_Chain;
int Ov002_ResolveChthonianBlast(Card *card) {
    if (gOv002_Chain.state != 0x78)
        return Ov002_ResolveDestroyByExtremeStat(card);
    Ov002_BeginEventGroup();
    Ov002_DestroySlots(card, gOv002_Chain.value);
    Ov002_DealEffectDamage(card, 1 - card->side, (unsigned)card->pad[1] >> 1);
    Ov002_DealEffectDamage(card, card->side, (unsigned)card->pad[1] >> 1);
    Ov002_EndEventGroup();
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveChthonianBlast)
