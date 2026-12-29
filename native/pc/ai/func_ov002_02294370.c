#include "predicates.h"

typedef unsigned short u16;
typedef struct {
    u16 f0;
    u16 side : 1;
    u16 rest : 15;
} Obj;

extern int Ov002_AiPickEquipTarget(Obj *o, int a, int b, int c);
extern int Ov002_GetSlotAttack(int a, int b);

int Ov002_AiHasEquipTargetWith1300Attack(void *source, int unused1) {
    Obj *self = source;
    (void)unused1;
    int slot = Ov002_AiPickEquipTarget(self, self->side, -1, 0);
    if (slot >= 0) {
        if (Ov002_GetSlotAttack(self->side, slot) >= 0x514) {
            return 1;
        }
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiHasEquipTargetWith1300Attack(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasEquipTargetWith1300Attack((void *)card, 0);
}
