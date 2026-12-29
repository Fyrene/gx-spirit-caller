#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

typedef struct {
    char pad[4];
    unsigned short f4;
} SelfLocal_0221d864;

extern int Ov002_TryChangePosition(Ov002Effect *self, int player, int idx, int arg3, int arg4);
extern unsigned char gOv002_Duel_BattlePosition[];

int Ov002_ResolveShadowOfEyes(void *self) {
    unsigned int f4 = ((SelfLocal_0221d864 *)self)->f4;
    int raw;
    int player, idx;
    int rowOff;

    if ((int)((f4 << 29) >> 31)) {
        return 0;
    }

    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        raw = Ov002_GetTargetSlot(self, 0);
        player = raw & 0xff;
        idx = ((unsigned short)raw >> 8) & 0xff;

        rowOff = (player & 1) * 0x868;

        if (*(unsigned short *)(gOv002_Duel_BattlePosition + rowOff + idx * 0x14) == 0) {
            return 0;
        }
        if (*(unsigned short *)((unsigned char *)gOv002_Duel_SlotActive + rowOff + idx * 0x14) != 0) {
            return 0;
        }

        Ov002_TryChangePosition((Ov002Effect *)self, player, idx, 1, 2);
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ResolveShadowOfEyes)
