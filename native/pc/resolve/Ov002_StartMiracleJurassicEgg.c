typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short pad6 : 10;
    char pad2[4];
    unsigned short field8;
} S021fbbc4;

extern void Ov002_TributeOwnSlot(int, int);
extern int Ov002_GetUncappedSlotCounterCount(int, int);

int Ov002_StartMiracleJurassicEgg(S021fbbc4 *p) {
    Ov002_TributeOwnSlot(p->bit0, p->field1_5);
    p->field8 = Ov002_GetUncappedSlotCounterCount(p->bit0, p->field1_5);
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartMiracleJurassicEgg)
