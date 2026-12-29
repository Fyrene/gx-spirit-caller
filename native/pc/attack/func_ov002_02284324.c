#include "choice.h"
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CanChangeBattlePosition(int, int);
extern int Ov002_CanAttackDirectlyWithoutBlockers(int arg0, int unused1);
extern int Ov002_AiChooseSlotPosition(int, int);
extern int Ov002_AiGetHighestCachedAttackExcept(int player, int arg1, int arg2);
int Ov002_AiShouldAttemptAttack(int player, int idx, int target, int flag) {
    int direct = target > 4;
    int opponent = 1 - player;
    int life;
    if (!((gOv002_Duel.players[player & 1].slots[idx].flags >> 6) & 1)) {
        switch (Ov002_GetSlotCardId(player, idx)) {
        case 0x1115:
            if (!Ov002_CanAttackDirectlyWithoutBlockers(player, idx) ||
                gOv002_AiState_BattleStats.cards[player][idx].attack <
                    gOv002_Duel.players[opponent & 1].lifePoints) {
                if (flag && gOv002_Duel.players[player & 1].lifePoints > 4000)
                    return 0;
            }
            break;
        case 0x128f:
        case 0x12a0:
            if (flag) {
                int i;
                int value = gOv002_AiState_BattleStats.cards[player][idx].attack;
                int found = 0;
                Ov002Slot *slot = gOv002_Duel.players[player & 1].slots;
                Ov002CardStats *entry = gOv002_AiState_BattleStats.cards[player];
                for (i = 0; i < 5; i++, slot++, entry++) {
                    if (slot->card.id && entry->attack < value)
                        found = 1;
                }
                if (!found)
                    return 0;
            }
            break;
        case 0x1419:
        case 0x1566:
        case 0x15d2:
        case 0x1912:
        case 0x1915:
            if (!direct) {
                if (gOv002_Duel.players[opponent & 1].slots[target].value) {
                    if (gOv002_AiState_BattleStats.cards[opponent][target].defense < 1900)
                        return 0;
                } else {
                    int v = gOv002_AiState_BattleStats.cards[opponent][target].attack;
                    if (v > 1000 && v < 1900)
                        return 0;
                }
            }
            break;
        case 0x13a7:
            if (gOv002_Duel.players[opponent & 1].slots[target].value)
                return 0;
            if (gOv002_Duel.players[player & 1].lifePoints <= 2000)
                return 0;
            break;
        case 0x14d7:
            if (gOv002_Duel.players[opponent & 1].slots[target].value)
                return 0;
            break;
        case 0x182d:
            if (direct)
                return 1;
            break;
        case 0x16bf:
            return 1;
        }
    }
    life = gOv002_Duel.players[player & 1].lifePoints;
    if (life >= 300)
        life = 300;
    if (!direct) {
        if (Ov002_GetSlotCardId(opponent, target) == 0x148a &&
            gOv002_Duel.players[opponent & 1].slots[target].active) {
            int i;
            for (i = 0; i <= 4; i++) {
                int id = Ov002_GetSlotCardId(opponent, i);
                if (id) {
                    if (!gOv002_Duel.players[opponent & 1].slots[i].active || id != 0x148a)
                        return 0;
                }
            }
        }
        if (Ov002_CanChangeBattlePosition(player, idx) && Ov002_AiChooseSlotPosition(player, idx) == 1) {
            int v = Ov002_AiGetHighestCachedAttackExcept(opponent, target, 1);
            if (gOv002_AiState_BattleStats.cards[player][idx].attack + 1000 <= v)
                return 0;
        }
    } else {
        const Ov002CardStats *row = gOv002_AiState_BattleStats.cards[player];
        if (row[idx].attack >= gOv002_Duel.players[opponent & 1].lifePoints)
            return 1;
        switch (Ov002_GetSlotCardId(player, idx)) {
        case 0x1419:
        case 0x14d6:
        case 0x1566:
        case 0x15d2:
        case 0x1912:
        case 0x1915:
        case 0x1993:
        case 0x1a52:
        case 0x1a61:
        case 0x1a78:
            break;
        default:
            if (Ov002_CanChangeBattlePosition(player, idx)) {
                if (row[idx].attack < life || row[idx].attack + 1000 <= Ov002_AiGetHighestCachedAttackExcept(opponent, -1, 1))
                    return 0;
            }
            break;
        }
    }
    return 1;
}
