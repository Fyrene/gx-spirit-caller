#include "list_owner.h"
#include "effects/effects.h"

/* In the cartridge these filters read a 32-bit pointer at 022ce714.
 * Human and AI selection use the same native list owner. */
int func_ov002_0221292c(int player, int area, int index) {
    (void)index;
    return player == pc_list_owner()->side && area == 11 ? 0x800 : 0;
}

/* The original two-instruction predicate always rejects a target. */
int func_ov002_02213654(int player, int area, int index) {
    (void)player;
    (void)area;
    (void)index;
    return 0;
}

int func_ov002_02229dcc(int player, int kind, int index) {
    PcTrigger *p = pc_list_owner();
    if (player == p->side && kind == 11) {
        unsigned flags = p->target_slots[0];
        int card = data_ov002_022cf16c.players[player & 1].hand[index].id;
        switch (card) {
        case 0x1531: if (!(flags & 1)) return 0x800; break;
        case 0x161e: if (!(flags & 2)) return 0x800; break;
        case 0x1656: if (!(flags & 4)) return 0x800; break;
        case 0x1685: if (!(flags & 8)) return 0x800; break;
        case 0x1686: if (!(flags & 16)) return 0x800; break;
        }
    }
    return 0;
}

int func_ov002_0222ca78(int player, int area, int index) {
    PcTrigger *p = pc_list_owner();
    if (player != p->side) {
        if (area == 11) return 0x800;
        if (area <= 10 && func_ov002_0225764c(p, player, area + index)) return 0x800;
    }
    return 0;
}

extern int func_ov002_0223b864(int, int, int);

int func_ov002_0223ba28(int player, int area, int index) {
    PcTrigger *p = pc_list_owner();
    if (player == (p->side ^ p->flag14)) return func_ov002_0223b864(player, area, index);
    return 0;
}

extern int Card_IsMonster(int);
extern int func_ov002_021ca440(int, int);

int func_ov002_0221beac(int side, int kind, int slot) {
    PcTrigger *state = pc_list_owner();
    int card;
    int flag;
    if (side == state->side && kind == 0xb) {
        card = data_ov002_022cf16c.players[side & 1].hand[slot].id;
        flag = 0;
        switch (state->target_base) {
        case 0:
            if (Card_IsMonster(card) && func_ov002_021ca440(side, card)) flag = 1;
            else flag = 0;
            break;
        case 1:
            flag = Card_IsMonster(card) == 0;
            break;
        case 2:
            if (Card_IsMonster(card) == 0 && slot != state->target_slots[1]) flag = 1;
            else flag = 0;
            break;
        }
        if (flag) return 0x800;
    }
    return 0;
}
