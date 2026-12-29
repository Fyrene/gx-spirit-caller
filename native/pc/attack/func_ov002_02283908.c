#include "choice.h"
extern int Ov002_GetSlotCardId(int player, int slot);
int Ov002_AiPredictRemovalByEffect(int player, int source, int target) {
    int result;
    switch (Ov002_GetSlotCardId(player, source)) {
    case 0x1524:
    case 0x15e0:
    case 0x17d7:
    case 0x17d8:
    case 0x1823:
    case 0x1829:
        result = 0;
        if (gOv002_Duel.players[(1 - player) & 1].slots[target].active != 0)
            return result;
        if (gOv002_Duel.players[(1 - player) & 1].slots[target].value != 0)
            result = 1;
        return result;
    case 0x17df:
        result = 0;
        if (gOv002_Duel.players[(1 - player) & 1].slots[target].active == 0)
            return result;
        if (gOv002_Duel.players[(1 - player) & 1].slots[target].value != 0)
            result = 1;
        return result;
    case 0x1963:
        result = 0;
        if (gOv002_Duel.players[(1 - player) & 1].slots[target].active == 0)
            return result;
        if (gOv002_AiState_BattleStats.cards[1 - player][target].unk10 <= 3)
            result = 1;
        return result;
    case 0x1752:
        result = 0;
        if (gOv002_Duel.players[(1 - player) & 1].slots[target].value == 0)
            return result;
        if (gOv002_AiState_BattleStats.cards[1 - player][target].defense >= 0x7d0)
            result = 1;
        return result;
    case 0x18f3:
        return gOv002_Duel.players[(1 - player) & 1].slots[target].value;
    case 0x19c2:
        result = 0;
        if (gOv002_Duel.players[(1 - player) & 1].slots[target].active == 0)
            return result;
        if ((gOv002_AiState_BattleStats.cards[1 - player][target].flags &
             gOv002_Duel.players[player & 1].slots[source].counter) != 0)
            result = 1;
        return result;
    }
    return 0;
}
