struct Node {
    unsigned short id;
    unsigned short side:1;
    unsigned short index:5;
    unsigned short :10;
    unsigned short :2;
    unsigned short blocked:1;
    unsigned short :3;
    unsigned short value:9;
    unsigned short :1;
};
extern int Ov002_DestroySlots(void *a, int b);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int idx, int value);
extern int Ov002_DrawCards(int a, int b);
extern int Ov002_GetFittingSlots(void *self);
int Ov002_ResolveBlockEffectAndApplyFollowUp(struct Node *self, struct Node *other) {
    other->blocked = 1;
    switch (self->id) {
    case 0x12f5:
        Ov002_DestroySlots(self, 0x1f << ((1-self->side)*16));
        return 0;
    case 0x12f6:
        Ov002_DisableSlotCopyAndShowNegation(other->side, other->index, other->value);
        return 0;
    case 0x12f7:
        {
            int side = self->side;
            unsigned bit = 1u << (side * 16 + self->index);
            unsigned mask = 0x1fu << ((1 - side) * 16);
            Ov002_DestroySlots(self, mask | bit);
        }
        return 0;
    case 0x131c:
        Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
        return 0;
    case 0x162a:
        Ov002_DisableSlotCopyAndShowNegation(other->side, other->index, other->value);
        Ov002_DrawCards(self->side, 1);
        return 0;
    }
    return 0;
}



#include "adapter.h"

GX_RECORDS(Ov002_ResolveBlockEffectAndApplyFollowUp, 1)
