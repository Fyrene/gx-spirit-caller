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
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern unsigned int Ov002_DestroySlots(void *a, unsigned int b);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_GetFittingSlots(void *self);
int Ov002_ResolveWingedKuribohLV10(Card *self) {
    int i, j;
    int total = 0;
    int mask;
    Ov002_BeginEventGroup();
    mask = Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (mask & (1 << (j + i * 16)))
                total += Ov002_GetSlotBaseAttack(i, j);
        }
    }
    Ov002_DealEffectDamage(self, 1 - self->side, total);
    Ov002_EndEventGroup();
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveWingedKuribohLV10)
