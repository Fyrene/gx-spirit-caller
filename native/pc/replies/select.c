#include "selector.h"
#include "tests.h"
#include "list_owner.h"
#include "links/reply.h"
extern int data_ov002_022cd524;
extern unsigned short data_ov002_022c863e[61], data_ov002_022c8610[23];
extern const PcAiEntry data_ov002_022c9ad0[276];
extern int Card_IsMonster(int id);

int func_ov002_02297d08(int player) {
    unsigned int i;
    for (i = 0; i < 0x114; i++) {
        if (Card_IsMonster(data_ov002_022c9ad0[i].card)) {
            if (func_ov002_0228bcd0(player, &data_ov002_022c9ad0[i], 0))
                return 1;
        }
    }
    return 0;
}
int func_ov002_0228c1d0(int player, PcTrigger *arg1) {
    PcAiEntry rec;
    unsigned int i;
    const PcAiEntry *p;
    data_ov002_022cd524 = player;
    if (data_ov002_022ce288.reactions.count != 0) {
        switch (data_ov002_022ce288.reactions.kind[0]) {
        case 0x12:
        case 0x13:
            rec.function = test_func_ov002_02288aa0;
            for (i = 0; i < 0x3d; i++) {
                rec.card = data_ov002_022c863e[i];
                if (func_ov002_0228bcd0(player, &rec, arg1))
                    return 1;
            }
            break;
        case 0x14:
            rec.function = test_func_ov002_02289dfc;
            for (i = 0; i < 0x17; i++) {
                rec.card = data_ov002_022c8610[i];
                if (func_ov002_0228bcd0(player, &rec, arg1))
                    return 1;
            }
            break;
        }
    }
    p = data_ov002_022c89a0;
    for (i = 0; i < 0xca; i++, p++) {
        if (func_ov002_0228bcd0(player, p, arg1))
            return 1;
    }
    if (arg1 == 0) {
        if (func_ov002_02297d08(player))
            return 1;
    }
    return 0;
}

int func_ov002_0228c330(int player, PcTrigger *arg1) {
    unsigned int i;
    const PcAiEntry *p;

    data_ov002_022cd524 = player;

    p = data_ov002_022c86b8;
    for (i = 0; i < 0x5d; i++, p++) {
        if (func_ov002_0228bcd0(player, p, arg1) != 0)
            return 1;
    }

    if (player == (int)(arg1->side ^ arg1->flag14) && Card_IsMonster(arg1->id) == 0 &&
        arg1->id != 0x13f9) {
        return 0;
    }
    return func_ov002_0228c1d0(player, arg1);
}
