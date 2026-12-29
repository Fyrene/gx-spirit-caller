#include "game/ov002_duel.h"

extern s32 Ov002_GetNormalSummonOrSetMaskByMode(s32 a, s32 b, s32 c, s32 d);

struct Hdr {
    u16 pad;
    u16 b0 : 1;
    u16 mid : 13;
    u16 b14 : 1;
    u16 b15 : 1;
};

s32 Ov002_CanActivateMausoleumOfTheEmperor(struct Hdr *arg)
{
    s32 player = arg->b0 ^ arg->b14;
    s32 side = player & 1;
    u32 j;
    s32 i;
    s32 limit;

    if ((gOv002_Duel.players[side].slots[11].flags >> 17) & 1) {
        return 0;
    }
    i = 1;
    limit = 1000;
    for (; i <= 3; i++) {
        if (gOv002_Duel.players[side].lifePoints <= limit) {
            break;
        }
        for (j = 0; j < gOv002_Duel.players[side].handCount; j++) {
            if (Ov002_GetNormalSummonOrSetMaskByMode(player, gOv002_Duel.players[side].hand[j].index * 2 + gOv002_Duel.players[side].hand[j].player, 1, i)) {
                return 1;
            }
        }
        limit += 1000;
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateMausoleumOfTheEmperor(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMausoleumOfTheEmperor(card);
}
