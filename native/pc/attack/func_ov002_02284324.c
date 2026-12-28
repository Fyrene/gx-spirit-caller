#include "choice.h"
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CanChangeBattlePosition(int, int);
extern int func_ov002_021c031c(int arg0, int unused1);
extern int func_ov002_0227b37c(int, int);
extern int func_ov002_02283bc8(int player, int arg1, int arg2);
int func_ov002_02284324(int player, int idx, int target, int flag) {
    int direct = target > 4;
    int opponent = 1 - player;
    int life;
    if (!((data_ov002_022cf16c.players[player & 1].slots[idx].flags >> 6) & 1)) {
        switch (Ov002_GetSlotCardId(player, idx)) {
        case 0x1115:
            if (!func_ov002_021c031c(player, idx) ||
                data_ov002_022cd538.cards[player][idx].attack <
                    data_ov002_022cf16c.players[opponent & 1].lifePoints) {
                if (flag && data_ov002_022cf16c.players[player & 1].lifePoints > 4000)
                    return 0;
            }
            break;
        case 0x128f:
        case 0x12a0:
            if (flag) {
                int i;
                int value = data_ov002_022cd538.cards[player][idx].attack;
                int found = 0;
                Ov002Slot *slot = data_ov002_022cf16c.players[player & 1].slots;
                Ov002CardStats *entry = data_ov002_022cd538.cards[player];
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
                if (data_ov002_022cf16c.players[opponent & 1].slots[target].value) {
                    if (data_ov002_022cd538.cards[opponent][target].defense < 1900)
                        return 0;
                } else {
                    int v = data_ov002_022cd538.cards[opponent][target].attack;
                    if (v > 1000 && v < 1900)
                        return 0;
                }
            }
            break;
        case 0x13a7:
            if (data_ov002_022cf16c.players[opponent & 1].slots[target].value)
                return 0;
            if (data_ov002_022cf16c.players[player & 1].lifePoints <= 2000)
                return 0;
            break;
        case 0x14d7:
            if (data_ov002_022cf16c.players[opponent & 1].slots[target].value)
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
    life = data_ov002_022cf16c.players[player & 1].lifePoints;
    if (life >= 300)
        life = 300;
    if (!direct) {
        if (Ov002_GetSlotCardId(opponent, target) == 0x148a &&
            data_ov002_022cf16c.players[opponent & 1].slots[target].active) {
            int i;
            for (i = 0; i <= 4; i++) {
                int id = Ov002_GetSlotCardId(opponent, i);
                if (id) {
                    if (!data_ov002_022cf16c.players[opponent & 1].slots[i].active || id != 0x148a)
                        return 0;
                }
            }
        }
        if (Ov002_CanChangeBattlePosition(player, idx) && func_ov002_0227b37c(player, idx) == 1) {
            int v = func_ov002_02283bc8(opponent, target, 1);
            if (data_ov002_022cd538.cards[player][idx].attack + 1000 <= v)
                return 0;
        }
    } else {
        const Ov002CardStats *row = data_ov002_022cd538.cards[player];
        if (row[idx].attack >= data_ov002_022cf16c.players[opponent & 1].lifePoints)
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
                if (row[idx].attack < life || row[idx].attack + 1000 <= func_ov002_02283bc8(opponent, -1, 1))
                    return 0;
            }
            break;
        }
    }
    return 1;
}
