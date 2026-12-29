#include "game/ov002_duel.h"
extern int Card_IsMonster(int x);
extern int Ov002_GetSlotCardId(int a, int b);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_TryTriggerEffect(int arg0, int arg1, int arg2);
int Ov002_TriggerMarkedCardEffect(int arg) {

    int first = Card_IsMonster(arg) ? 0 : 5;
    for (int i = 0; i < 2; i++) {
        int side = gOv002_Duel.turnPlayer ^ i;
        for (int j = first; j < first + 5; j++) {
            Ov002Slot *p = &gOv002_Duel.players[side & 1].slots[j];
            if (Ov002_GetSlotCardId(side, j) == arg && p->active && !(p->flags & 6) &&
                (p->flags & 32)) {
                Ov002_TryTriggerEffect(((u32)side << 31) | 0x200000 | (j << 16) | (u16)arg,
                                    p->card.index * 2 + p->card.player, 0);
                Ov002_QueueSetSlotFlag(side, j, 5, 0);
                return 1;
            }
        }
    }
    return 0;
}
