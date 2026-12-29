#include "summon.h"
#include "game/ov002_core.h"
#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountsAsTwoTributes(int self, int id, int player, int slot);
extern int Ov002_GetHandCardLevel(int side, int index);
extern int Ov002_GetNormalSummonOrSetMask(int a, int b);
extern int Ov002_AiWeighBattlePosition(int player, int attack, int defense);
extern int Ov002_AiGetCardPositionPreference(int a, int b, int c, int d);
extern int Ov002_AiShouldKeepCard(int a, int b, int c);
extern int Ov002_AiFindPreferredTribute(int self, int arg);
extern int Ov002_AiPickNextTribute(int a, int card, int mode, int count, u16 *list);
extern int Ov002_AiGetTributeCount(int player, int slot, int flag);
extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defense, int flag);
extern int Ov002_AiPrefersMonsterForSummonOrSet(int player, int card);
extern int Ov002_AiAtRiskOfLethalAttack(int player);
int Ov002_AiPickMonsterToSummonOrSet(int player, int *out) {
    Ov002CardStats stats;
    unsigned int i;
    int otherAttack;
    int ownAttack;
    int ownDefense;
    u16 list[4]; /* Three tributes, plus the repeated entry of a double tribute. */
    int selected = -1;
    int flags;
    int valid;
    int can;
    int max;
    int id;
    int count;
    int n;
    int packed;
    int power;
    int mode;
    Ov002Player *row;
    can = Ov002_AiFindPreferredTribute(player, 1) != -1;
    Ov002_AiGetHighestAttackAndDefense(1 - player, &otherAttack, (int *)&i, 0);
    Ov002_AiGetHighestAttackAndDefense(player, &ownAttack, &ownDefense, 0);
    max = ownAttack > ownDefense ? ownAttack : ownDefense;
    i = 0;
    if (i < gOv002_Duel.players[player & 1].handCount) {
        row = &gOv002_Duel.players[player & 1];
        do {
            id = row->hand[i].id;
            if (Card_IsMonster(id) == 0)
                continue;
            if (Ov002_AiShouldKeepCard(player, 2, (u16)id) != 0)
                continue;
            flags = Ov002_GetNormalSummonOrSetMask(player, row->hand[i].index * 2 + row->hand[i].player);
            if (!flags)
                continue;
            count = Ov002_AiGetTributeCount(player, row->hand[i].index * 2 + row->hand[i].player, 1);
            valid = 1;
            for (n = 0; n < count; n++) {
                packed = Ov002_AiPickNextTribute(player, id, 0, n, list);
                if (packed < 0) {
                    valid = 0;
                    break;
                }
                if (Ov002_CountsAsTwoTributes(player, id, (unsigned char)packed,
                                              (unsigned char)((u16)packed >> 8)))
                    list[n++] = packed;
                list[n] = packed;
            }
            if (!valid)
                continue;
            mode = Ov002_AiGetCardPositionPreference(player, id, 0, 0);
            Ov002_AiPredictSummonedStats(player, id, count, list, &stats);
            if (mode == -1) {
                mode = Ov002_AiWeighBattlePosition(player, stats.attack, stats.defense);
                if (mode == -1)
                    mode = stats.attack <= stats.defense;
            }
            mode = !mode;
            if (flags == 0x10 && mode == 0)
                continue;
            if (flags == 0x40 && mode != 0)
                continue;
            power = stats.attack > stats.defense ? stats.attack : stats.defense;
            if (can && count != 0) {
                selected = i;
                *out = mode == 0;
            }
            if (power > otherAttack) {
                selected = i;
                *out = mode == 0;
            }
            if (Ov002_AiPrefersMonsterForSummonOrSet(player, id)) {
                selected = i;
                *out = mode == 0;
            }
            if (power > max) {
                selected = i;
                *out = mode == 0;
            }
            if (count == 0) {
                selected = i;
                *out = mode == 0;
            }
        } while (++i < row->handCount);
    }
    if (selected > -1)
        return selected;
    if (Ov002_CountFreeMonsterZones(player)) {
        unsigned int card;
        mode = Ov002_AiAtRiskOfLethalAttack(player) ? 1 : 2;
        i = 0;
        if (i < gOv002_Duel.players[player & 1].handCount) {
            row = &gOv002_Duel.players[player & 1];
            do {
                card = row->hand[i].id;
                if (!Card_IsMonster(card))
                    continue;
                if (Ov002_GetHandCardLevel(player, row->hand[i].index * 2 + row->hand[i].player) > 4)
                    continue;
                if (Ov002_AiShouldKeepCard(player, mode, (u16)card))
                    continue;
                flags = Ov002_GetNormalSummonOrSetMask(player, row->hand[i].index * 2 + row->hand[i].player);
                if (!flags)
                    continue;
                *out = (flags & 0x40) != 0;
                return i;
            } while (++i < row->handCount);
        }
    }
    return -1;
}
