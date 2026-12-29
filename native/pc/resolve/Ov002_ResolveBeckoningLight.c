#include "game/ov002_duel.h"

struct RecF2 {
    u16 bit0 : 1;
    u16 _rest : 15;
};

struct Self0222ccb8 {
    u16 f0;
    struct RecF2 f2;
};

struct Ce288 {
    char _pad0[0x5a8];
    int f5a8;
    int f5ac;
};

extern struct Ce288 gOv002_Chain;

extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetListCardByOrder(int);
extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern int Ov002_ReturnGraveCardToHandOrExtra(void *, int, int *);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CountListableCards(int, int, int);

int Ov002_ResolveBeckoningLight(struct Self0222ccb8 *self) {
    switch (gOv002_Chain.f5a8 - 0x7d) {
    case 3: {
        /* state == 0x80 */
        int val = gOv002_Duel.players[self->f2.bit0 & 1].handCount;
        gOv002_Chain.f5ac = val;
        return val != 0 ? 0x7f : 0;
    }
    case 2: {
        /* state == 0x7f */
        int val = gOv002_Duel.players[self->f2.bit0 & 1].handCount;
        if (val == 0) {
            return 0x7e;
        }
        Ov002_DiscardHandCard(self->f2.bit0, 0, 0);
        return 0x7f;
    }
    case 1: {
        /* state == 0x7e */
        int local = gOv002_Chain.f5ac;
        int result = Ov002_CountListableCards(self->f2.bit0, self->f0, 0);
        int clamped;
        if (result < local) {
            return 0;
        }
        clamped = local;
        if (clamped >= 0x20) {
            clamped = 0x20;
        }
        Ov002_OpenCardList(self->f2.bit0, clamped + 6, self->f0, 0);
        gOv002_Chain.f5ac = 0;
        Ov002_BeginEventGroup();
        return 0x7d;
    }
    case 0: {
        /* state == 0x7d */
        unsigned int local = gOv002_Chain.f5ac;
        unsigned int other = gOv002_Duel.dialogResult;
        if (local < other) {
            int *r = Ov002_GetListCardByOrder(local + 1);
            Ov002_ReturnGraveCardToHandOrExtra(self, self->f2.bit0, r);
            gOv002_Chain.f5ac++;
            return 0x7d;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveBeckoningLight)
