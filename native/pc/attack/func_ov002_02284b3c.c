#include "choice.h"
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountMonstersByPosition(unsigned int side, unsigned int id);
extern int Ov002_HasAttackOption(int, int, int);
extern int Ov002_HasPiercingDamage(int self, int idx);
extern int Ov002_AiIsMultipleAttackMonster(int val);
extern int Ov002_AiIsRiskyBattleTarget(int id);
extern int Ov002_AiPredictRemovalByEffect(int player, int source, int target);
int Ov002_AiSelectAttack(int player, int flag) {
    int slots[5];
    int count;
    int special = 0;
    int i, j, k;
    unsigned int best, key;
    int bestidx, swap;
    int score, value;
    Ov002Slot *p;
    int idx;
    gOv002_AiState_AttackPrediction.result = 0;
    gOv002_AiState_AttackPrediction.direct = 0;
    gOv002_AiState_AttackPrediction.own_damage = 0;
    gOv002_AiState_AttackPrediction.opponent_damage = 0;
    gOv002_AiState_AttackPrediction.lose_source = 0;
    gOv002_AiState_AttackPrediction.lose_target = 0;
    count = 0;
    for (i = 0; i < 5; i++) {
        if (!Ov002_HasAttackOption(player, i, 1))
            continue;
        if (flag < 0 && ((gOv002_Duel.players[player & 1].slots[i].flags >> 22) & 1)) {
            unsigned int f, active;
            int id;
            if (Ov002_SlotHasEffect(player, 11, 0x15ff))
                continue;
            if (Ov002_SlotHasEffect(player, 11, 0x195b))
                continue;
            f = gOv002_Duel.players[player & 1].slots[i].flags;
            active = gOv002_Duel.players[player & 1].slots[i].active;
            active &= ~((f >> 6) & 1);
            if (active & ~(((f >> 1) | (f >> 2)) & 1)) {
                id = Ov002_GetSlotCardId(player, i);
                if (Ov002_AiIsMultipleAttackMonster(id)) {
                    switch (id) {
                    case 0x1a79:
                        if (gOv002_Duel.players[player & 1].slots[i].counter)
                            continue;
                        break;
                    default:
                        continue;
                    }
                }
            }
        }
        slots[count] = i;
        count++;
    }
    if (!count)
        return 0;
    for (i = 0; i < count - 1; i++) {
        bestidx = i;
        best = 0xffffffff;
        for (j = i; j < count; j++) {
            idx = slots[j];
            value = gOv002_AiState_BattleStats.cards[player][idx].attack;
            score = 10;
            if (value >= 0xffff)
                value = 0xffff;
            if (!((gOv002_Duel.players[player & 1].slots[idx].flags >> 6) & 1)) {
                switch (Ov002_GetSlotCardId(player, idx)) {
                case 0x1505:
                case 0x1644:
                case 0x186c:
                case 0x1958:
                case 0x19c1:
                case 0x1a4e:
                    score -= 5;
                    break;
                case 0x13b1:
                case 0x147a:
                case 0x14d5:
                case 0x1520:
                case 0x1529:
                case 0x158f:
                case 0x1592:
                case 0x15dc:
                case 0x1641:
                case 0x164d:
                case 0x16c5:
                case 0x16cb:
                case 0x1704:
                case 0x170b:
                case 0x172a:
                case 0x172b:
                case 0x174a:
                case 0x174b:
                case 0x1791:
                case 0x1792:
                case 0x17c7:
                case 0x17c8:
                case 0x17d2:
                case 0x17d3:
                case 0x17d7:
                case 0x17d8:
                case 0x17da:
                case 0x17e3:
                case 0x1826:
                case 0x1861:
                case 0x18ae:
                case 0x18c8:
                case 0x193b:
                case 0x1943:
                case 0x194f:
                case 0x1987:
                case 0x19a4:
                case 0x19d3:
                case 0x19d4:
                case 0x19f8:
                case 0x1a23:
                case 0x1a93:
                case 0x1a95:
                    if (Ov002_CountMonsters((1 - player)))
                        score -= 2;
                    break;
                case 0x1524:
                case 0x15e0:
                case 0x1752:
                case 0x17df:
                case 0x1823:
                case 0x1829:
                case 0x18f3:
                case 0x1963:
                case 0x19c2: {
                    for (k = 0, p = gOv002_Duel.players[(1 - player) & 1].slots; k < 5;
                         p++, k++) {
                        if (p->card.id && Ov002_AiPredictRemovalByEffect(player, idx, k)) {
                            score--;
                            break;
                        }
                    }
                } break;
                case 0x1955:
                    if (Ov002_CountMonsters((1 - player)) == 2) {
                        if (Ov002_CountMonstersByPosition((1 - player), 0))
                            score -= 2;
                    }
                    break;
                case 0x147d:
                    score--;
                    break;
                case 0x11cd:
                case 0x128f:
                case 0x12a0:
                case 0x18a4:
                    score++;
                    break;
                }
            }
            if (Ov002_HasPiercingDamage(player, idx)) {
                score -= 3;
                value = 0xffff - value;
            }
            key = (unsigned short)value | ((unsigned)(unsigned short)score << 16);
            if (key < best) {
                bestidx = j;
                best = key;
            }
        }
        swap = slots[i];
        slots[i] = slots[bestidx];
        slots[bestidx] = swap;
    }
    if (Ov002_CountActiveCards(0x1469))
        special = 1;
    {
        int a = 0, b = 0, c = 0;
        {
            for (i = 0; i < 5; i++) {
                if (gOv002_Duel.players[(1 - player) & 1].slots[i].card.id) {
                    if (gOv002_Duel.players[(1 - player) & 1].slots[i].value)
                        a++;
                    else if (!Ov002_AiIsRiskyBattleTarget(
                                 gOv002_Duel.players[(1 - player) & 1].slots[i].card.id))
                        b++;
                    else
                        c++;
                }
            }
        }
        if (a && b == 1 && c == 0)
            special = 1;
    }
    {
        AttackChoice tmp;
        for (i = 0; i < count; i++) {
            if (Ov002_AiEvaluateAttackTargets(player, slots[i], 1, &tmp, 0)) {
                if (!gOv002_AiState_AttackPrediction.result ||
                    tmp.opponent_damage > gOv002_AiState_AttackPrediction.opponent_damage) {
                    gOv002_AiState_AttackPrediction = tmp;
                    if (!special)
                        return 1;
                }
            }
        }
    }
    if (special && gOv002_AiState_AttackPrediction.result)
        return 1;
    if (flag > 0) {
        for (i = count - 1; i >= 0; i--) {
            AttackChoice fallback;
            if (Ov002_AiEvaluateAttackTargets(player, slots[i], 1, &fallback, 1)) {
                gOv002_AiState_AttackPrediction = fallback;
                return 1;
            }
        }
    }
    return 0;
}
