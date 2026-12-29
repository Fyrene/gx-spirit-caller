#include "game/ov002_duel_bytes.h"
#include "../../../src/overlay002/ov002_core.h"

struct RowFields {
    unsigned int id     : 13;
    unsigned int bit13  : 1;
    unsigned int _pad   : 8;
    unsigned int fieldA : 8;
    unsigned int _pad2  : 2;
};

struct Self {
    u16 f0;
    u16 b0    : 1;
    u16 p5    : 5;
    u16 _pad1 : 10;
    u16 _pad2 : 6;
    u16 nine  : 9;
    u16 _pad3 : 1;
};

extern int Ov002_SendSlotToGraveByCardId(int bit, int multi, int a, unsigned short b);

int Ov002_ResolveSendActiveSelfToGrave(struct Self *self) {
    char *rowBase = (char *)gOv002_Duel + (self->b0 & 1) * 0x868 + 0x30;
    struct RowFields *row = (struct RowFields *)(rowBase + self->p5 * 20);

    if (self->nine != row->fieldA * 2 + row->bit13)
        return 0;

    if (*(unsigned short *)((char *)gOv002_Duel_SlotActive + (self->b0 & 1) * 0x868 + self->p5 * 20) == 0)
        return 0;

    Ov002_SendSlotToGraveByCardId(self->b0, self->p5, 0, 0);
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSendActiveSelfToGrave)
