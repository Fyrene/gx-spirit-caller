typedef unsigned short u16;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
typedef struct Card { u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1; u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15; } Card;
struct Row { unsigned id:13; unsigned rest:19; char tail[16]; };
struct SideRow { char prefix[48]; struct Row row; };
extern char gOv002_Duel[];
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Card_GetAttack(int unused0);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_TryDestroyFirstTarget(void *self);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
int Ov002_ResolveAncientGearExplosive(Card *self) {
    int packed, player, row, amount;
    char *base;
    if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
        packed = Ov002_GetTargetSlot((struct node *)self, 0);
        player = packed & 0xff;
        row = ((int)(u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, player, row) != 0) {
            base = gOv002_Duel + (player & 1) * 0x868;
            amount = Card_GetAttack(((struct SideRow *)(base + row * 0x14))->row.id) / 2;
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroyFirstTarget(self) != 0) {
                Ov002_DealEffectDamage(self, 1 - self->side, amount);
            }
            Ov002_EndEventGroup();
            return 0;
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveAncientGearExplosive)
