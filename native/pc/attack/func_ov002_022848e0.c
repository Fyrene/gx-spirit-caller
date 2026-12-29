#include "choice.h"
extern int Ov002_CanAttackDirectlyWithoutBlockers(int arg0, int);
extern int Ov002_GetDirectAttackEffectMode(int, int, int);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CanAttackMonster(int, int, int, int, int);
extern int Ov002_AiShouldAttemptAttack(int, int, int, int);
int Ov002_AiEvaluateAttackTargets(int player, int idx, int arg, AttackChoice *out, int flag) {
    int opponent, i, replace;
    const Ov002Slot *row;
    const Ov002CardStats *table;
    AttackChoice tmp;
    if (Ov002_CanAttackDirectlyWithoutBlockers(player, idx) ||
        (Ov002_GetDirectAttackEffectMode(player, idx, 1) && !Ov002_CountActiveCardsOf(1 - player, 0x17fe, -1))) {
        if (flag || Ov002_AiShouldAttemptAttack(player, idx, 5, arg)) {
            Ov002_AiPredictAttack(player, idx, 5, flag, out);
            if (flag || out->opponent_damage > 0)
                return 1;
            else
                return 0;
        } else
            return 0;
    }
    opponent = 1 - player;
    row = gOv002_Duel.players[opponent & 1].slots;
    table = gOv002_AiState_BattleStats.cards[opponent];
    out->result = 0;
    out->direct = 0;
    out->own_damage = 0;
    out->opponent_damage = -0x10000;
    for (i = 0; i < 5; i++) {
        if (!Ov002_CanAttackMonster(player, idx, opponent, i, 1))
            continue;
        if (!flag && !Ov002_AiShouldAttemptAttack(player, idx, i, arg))
            continue;
        replace = 0;
        Ov002_AiPredictAttack(player, idx, i, flag, &tmp);
        if (flag && out->result == 0)
            replace = 1;
        if (tmp.result > out->result)
            replace = 1;
        if (tmp.result == out->result) {
            if (tmp.opponent_damage > out->opponent_damage)
                replace = 1;
            else if (tmp.opponent_damage == out->opponent_damage) {
                if (tmp.lose_target > out->lose_target)
                    replace = 1;
                else if (row[tmp.target].active == 0)
                    replace = 1;
                else if (table[tmp.target].defense > table[out->target].defense)
                    replace = 1;
            }
        }
        if (replace)
            *out = tmp;
    }
    return flag || out->result != 0;
}
