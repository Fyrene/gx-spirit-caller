#include "game/ov002_duel.h"
extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
int Ov002_ApplyMagicalThorn(void) {
    int result = 0;

    for (int i = 0; i < 2; i++) {
        int player = gOv002_Duel.turnPlayer ^ i;
        for (int j = 5; j < 10; j++) {
            Ov002Slot *p = &gOv002_Duel.players[player & 1].slots[j];
            if (p->card.id == 0x1306 && p->counter) {
                Ov002_QueueSetSlotCounter(player, j, 0);
                u32 f = p->flags;
                if (p->active & ~((f >> 6) & 1) & ~(((f >> 1) | (f >> 2)) & 1)) {
                    Ov002_QueueCardActivation(player, j, p->card.index * 2 + p->card.player);
                    Ov002_QueueLoseLifePointsByEffect(1 - player, p->counter * 500, 1, 0x1306);
                    result = 1;
                }
            }
        }
    }
    return result;
}
