#include "summon.h"
extern int Ov002_AiIsGraveBenefitCard(int);
extern int Ov002_CanSetMonster(int);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountInGraveByType(int, int);
extern int Ov002_AiCompareBoards(int);
#include "game/ov002_duel.h"

int Ov002_AiPrefersMonsterForSummonOrSet(int player, int card) {
    if (Ov002_AiIsGraveBenefitCard(card))
        return 1;
    if (Ov002_CanSetMonster(player)) {
        switch (card) {
        case 0x119b:
        case 0x11c3:
        case 0x179a:
            return Ov002_CountMonsters(1 - player) > 0;
        case 0x1152:
            return Ov002_CountInGraveByType(player, 0x16) > 0;
        case 0x100c:
            return Ov002_CountInGraveByType(player, 0x17) > 0;
        case 0x11c2:
        case 0x11f5:
            return gOv002_Duel.players[player & 1].handCount < 3;
        case 0x1331:
        case 0x1369:
            return Ov002_AiCompareBoards(player) < 0;
        }
    }
    return 0;
}
