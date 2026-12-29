#include "posture.h"
#include "game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_TryTriggerEffect(int arg0, int arg1, int arg2);
void Ov002_TriggerMysteriousPuppeteer(int a, int b) {
    int i, player, j;
    Ov002Slot *p;
    for (i = 0; i < 2; i++) {
        player = gOv002_Duel.turnPlayer ^ i;
        p = gOv002_Duel.players[player & 1].slots;
        for (j = 0; j < 5; j++) {
            if ((player != a || j != b) && Ov002_IsCardActiveAt(player, j, 0x104c)) {
                Ov002_TryTriggerEffect((((u32)player << 31) & 0x80000000) | 0x200000 |
                                        (((u32)j << 16) & 0x1f0000) | 0x104c,
                                    (unsigned short)(p->card.index * 2 + p->card.player), 0);
            }
            p++;
        }
    }
}
