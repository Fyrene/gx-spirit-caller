#include "game/ov002_effect.h"
/* Ov002_StartSkullDescoveryKnight: Ov002_FindCard(field9) result decomposed into
 * byte1 (gate <=4) and hi u16; if hi!=0, dispatch Ov002_QueueTributeCardInBattleBuffer with
 * a flag from comparing cd3f4.f_4/f_20 against self->player/field5; else
 * forward to Ov002_TributeOwnSlot(bit0, field5). Always returns 1. */
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_FindCard(int val);
extern int Ov002_QueueTributeCardInBattleBuffer(int flag);
extern void Ov002_TributeOwnSlot(int bit0, int field5);

int Ov002_StartSkullDescoveryKnight(Ov002Effect *self) {
    int field9 = ((unsigned)*(unsigned short *)((char *)self + 4) << 17) >> 23;
    int result = Ov002_FindCard(field9);
    unsigned short lo = (unsigned short)result;
    int byte1 = (lo >> 8) & 0xff;

    if ((unsigned)byte1 <= 4) {
        unsigned short hi = (unsigned short)((unsigned)result >> 16);
        if (hi != 0) {
            int flag = 0;
            if (self->player == *(int *)(gOv002_Battle + 4)) {
                int field5 = ((unsigned)*(unsigned short *)((char *)self + 2) << 26) >> 27;
                if (field5 == *(int *)(gOv002_Battle + 0x20))
                    flag = 1;
            }
            Ov002_QueueTributeCardInBattleBuffer(flag);
        } else {
            int bit0 = self->player;
            int field5 = ((unsigned)*(unsigned short *)((char *)self + 2) << 26) >> 27;
            Ov002_TributeOwnSlot(bit0, field5);
        }
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartSkullDescoveryKnight)
