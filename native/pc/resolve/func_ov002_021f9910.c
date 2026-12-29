typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short pad6 : 10;
    char pad2[4];
    unsigned short field8;
} S021f9910;

extern void Ov002_TributeOwnSlot(int, int);
extern int Ov002_GetSlotCounterBelowLimit(int, int);

int Ov002_StartTributeSelfAndReadCounter(S021f9910 *p) {
    Ov002_TributeOwnSlot(p->bit0, p->field1_5);
    p->field8 = Ov002_GetSlotCounterBelowLimit(p->bit0, p->field1_5);
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartTributeSelfAndReadCounter)
