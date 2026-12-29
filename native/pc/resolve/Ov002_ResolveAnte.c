/* Ov002_ResolveAnte: duel-progress state tick, dispatch on
 * gOv002_Chain+0x5a8 (0x7e/0x7f/0x80), sibling of
 * Ov002_ResolveDarkWorldLightning/Ov002_ResolveMarkPlayerAndSummonFromList/Ov002_ResolveCallOfTheMummy (same
 * state field, same self struct shape: u16 f0 @0, bit0:1 bitfield @2).
 * Case order mirrors the .s comparison chain (0x7e, 0x7f, 0x80) per S-2.
 */
typedef unsigned short u16;

struct S {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
    u16 _pad4[2];
    u16 f8;
    u16 fA;
};

extern char gOv002_Chain[];
extern char gOv002_DuelRequestAndReply[];

extern int Ov002_CanActivateEffect(struct S *, void *);
extern void Ov002_RequestChooseHandCard(int arg0, int arg1);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern int Ov002_GetHandCardLevel(int flag, int field);
extern void Ov002_BeginEventGroup(void);
extern int Ov002_DealEffectDamage(void *self, int flag, int val);
extern void *Ov002_GetCardWordByCopy(int);
extern void Ov002_SendHandCardToGrave(int, void *, int);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveAnte(struct S *self, void *arg1) {
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, arg1) == 0) return 0;
        Ov002_RequestChooseHandCard(self->bit0, self->f0);
        return 0x7f;
    case 0x7f:
        self->f8 = *(u16 *)(gOv002_DuelRequestAndReply + 0xb2);
        Ov002_RequestChooseHandCard(1 - self->bit0, self->f0);
        return 0x7e;
    case 0x7e: {
        int r6, r5;
        self->fA = *(u16 *)(gOv002_DuelRequestAndReply + 0xb2);
        Ov002_QueueShowHandCard(self->bit0, self->f8);
        Ov002_QueueShowHandCard(1 - self->bit0, self->fA);
        r6 = Ov002_GetHandCardLevel(self->bit0, self->f8);
        r5 = Ov002_GetHandCardLevel(1 - self->bit0, self->fA);
        Ov002_BeginEventGroup();
        if (r6 > r5) {
            void *result;
            Ov002_DealEffectDamage(self, 1 - self->bit0, 1000);
            result = Ov002_GetCardWordByCopy(self->fA);
            Ov002_SendHandCardToGrave(1 - self->bit0, result, 0);
        } else if (r6 < r5) {
            void *result;
            Ov002_DealEffectDamage(self, self->bit0, 1000);
            result = Ov002_GetCardWordByCopy(self->f8);
            Ov002_SendHandCardToGrave(self->bit0, result, 0);
        }
        Ov002_EndEventGroup();
        break;
    }
    }
    return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveAnte, 0)
