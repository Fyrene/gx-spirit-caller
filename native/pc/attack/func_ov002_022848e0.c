#include "choice.h"
extern int func_ov002_021c031c(int arg0, int);
extern int func_ov002_021c034c(int, int, int);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CanAttackMonster(int, int, int, int, int);
extern int func_ov002_02284324(int, int, int, int);
int func_ov002_022848e0(int player, int idx, int arg, AttackChoice *out, int flag) {
    int opponent, i, replace;
    const Ov002Slot *row;
    const Ov002CardStats *table;
    AttackChoice tmp;
    if (func_ov002_021c031c(player, idx) ||
        (func_ov002_021c034c(player, idx, 1) && !Ov002_CountActiveCardsOf(1 - player, 0x17fe, -1))) {
        if (flag || func_ov002_02284324(player, idx, 5, arg)) {
            func_ov002_02283c70(player, idx, 5, flag, out);
            if (flag || out->opponent_damage > 0)
                return 1;
            else
                return 0;
        } else
            return 0;
    }
    opponent = 1 - player;
    row = data_ov002_022cf16c.players[opponent & 1].slots;
    table = data_ov002_022cd538.cards[opponent];
    out->result = 0;
    out->direct = 0;
    out->own_damage = 0;
    out->opponent_damage = -0x10000;
    for (i = 0; i < 5; i++) {
        if (!Ov002_CanAttackMonster(player, idx, opponent, i, 1))
            continue;
        if (!flag && !func_ov002_02284324(player, idx, i, arg))
            continue;
        replace = 0;
        func_ov002_02283c70(player, idx, i, flag, &tmp);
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
