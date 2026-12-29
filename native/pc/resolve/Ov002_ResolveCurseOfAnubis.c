#include "game/ov002_duel_bytes.h"
#include <string.h>
static int turn_player(void) { int side; memcpy(&side, gOv002_Duel + 0x1cec, sizeof side); return side; }
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_TryChangePosition(Ov002Effect *self, int player, int idx, int arg3, int arg4);
extern int Ov002_TryAddSlotEffect(Ov002Effect *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);

int Ov002_ResolveCurseOfAnubis(Ov002Effect *self) {
    int tag, j, i;

    Ov002_BeginEventGroup();

    for (i = 0; i < 2; i++) {
        tag = turn_player() ^ i;
        for (j = 0; j < 5; j++) {
            if (Ov002_EffectStillFitsSlot(self, tag, j) != 0) {
                Ov002_TryChangePosition(self, tag, j, 0, 0);
                Ov002_TryAddSlotEffect(self, tag, j, self->id, 2, 0);
            }
        }
    }

    Ov002_EndEventGroup();
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveCurseOfAnubis)
