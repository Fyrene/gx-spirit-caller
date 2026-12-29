typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
extern int Ov002_AiAtRiskOfLethalAttack(int side);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_CanChangeControl(int side, int slot, int id);
extern int Ov002_GetSlotCardId(int side, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
int Ov002_AiUsesControlEquip(Card021c1e44 *self, int unused1) {
    (void)unused1;
    int i;
    int minimum;
    if (Ov002_AiAtRiskOfLethalAttack(self->flag0) != 0) return 1;
    minimum = 0x708;
    for (i = 0; i < 5; i++) {
        if (Ov002_EffectFitsSlot(self, 1 - self->flag0, i) != 0 &&
            Ov002_IsSlotUnaffectedByEffect(self, 1 - self->flag0, i) == 0 &&
            Ov002_CanChangeControl(1 - self->flag0, i, self->f0) != 0) {
            int id = Ov002_GetSlotCardId(1 - self->flag0, i);
            switch (id) { case 0x13c3: case 0x1596: continue; }
            if (Ov002_GetSlotAttack(1 - self->flag0, i) >= minimum) return 1;
        }
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiUsesControlEquip(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesControlEquip((void *)card, 0);
}
