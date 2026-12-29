extern int Ov002_IsTargetStillThere(void *self, int a, int *b);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *self, int idx);
extern int Ov002_EffectStillFitsSlot(void *self, int a, int b);
extern int Ov002_TryChangePosition(void *self, int player, int idx, int arg3, int arg4);
extern unsigned short gOv002_Duel_BattlePosition[];
extern unsigned short gOv002_Duel_SlotActive[];

int Ov002_ResolveSwitchTargetByPosition(void *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int r = Ov002_GetTargetSlot(self, 0);
        int p = r & 0xff;
        int i = ((unsigned short)r >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, p, i) != 0) {
            int off = (p & 1) * 0x868;
            if (*(unsigned short *)((char *)gOv002_Duel_SlotActive + off + i * 0x14) == 0
                && *(unsigned short *)((char *)gOv002_Duel_BattlePosition + off + i * 0x14) != 0) {
                Ov002_TryChangePosition(self, p, i, 1, 2);
            } else {
                Ov002_TryChangePosition(self, p, i, 0, 0);
            }
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSwitchTargetByPosition)
