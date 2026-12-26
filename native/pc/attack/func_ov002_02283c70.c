#include "choice.h"
extern void func_ov002_021aa558(int, int);
extern void func_ov002_021aba60(int, int);
extern int func_ov002_021b30ac(int arg0, int arg1, int arg2);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_CountCounters1439(int, int);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountMonstersByPosition(u32 side, u32 id);
extern int func_ov002_02283908(int player, int source, int target);
extern int func_ov002_02283bc8(int player, int arg1, int arg2);
void func_ov002_02283c70(int player, int source, int target, int flag, AttackChoice *out) {
    Ov002Battle save;
    int special;
    int i;
    u32 bits, value;
    out->direct = target >= 5;
    out->source = source;
    out->target = target;
    out->own_damage = 0;
    out->opponent_damage = 0;
    out->lose_source = 0;
    out->lose_target = 0;
    if (!out->direct) {
        bits = data_ov002_022cf16c.players[player & 1].slots[source].flags;
        value = data_ov002_022cf16c.players[player & 1].slots[source].active;
        if ((value & ~((bits >> 6) & 1)) & ~(((bits >> 1) | (bits >> 2)) & 1)) {
            if (func_ov002_02283908(player, source, target)) {
                out->result = 1;
                out->lose_target = 1;
                return;
            }
        }
    }
    save = gOv002_Battle;
    gOv002_Battle.direct = out->direct;
    gOv002_Battle.player = player;
    gOv002_Battle.slot = source;
    gOv002_Battle.other = (1 - player);
    special = 0;
    gOv002_Battle.otherSlot = target;
    func_ov002_021aa558(0, 1);
    i = Ov002_CountActiveCardsOf((1 - player), 0x1381, -1);
    if (i) {
        do {
            gOv002_Battle.sides[player].atk /= 2;
        } while (--i);
    }
    func_ov002_021aba60(0, 1);
    for (int j = 0; j < 2; ++j) {
        if (player == gOv002_Battle.damage[j].target)
            out->own_damage += gOv002_Battle.damage[j].amount;
        else
            out->opponent_damage += gOv002_Battle.damage[j].amount;
    }
    if (out->direct)
        out->result = 1;
    else {
        if (!((data_ov002_022cf16c.players[player & 1].slots[source].flags >> 6) & 1)) {
            switch (Ov002_GetSlotCardId(player, source)) {
            case 0x10a6:
                out->lose_target = 1;
                out->lose_source = 1;
                break;
            case 0x1657:
            case 0x172c:
                if (out->lose_source)
                    out->lose_target = 1;
                break;
            case 0x13cb:
                if (!data_ov002_022cf16c.players[(1 - player) & 1].slots[target].value &&
                    Ov002_CountMonstersByPosition(player, 0) > 1)
                    out->opponent_damage += 500;
                break;
            case 0x16bf:
                special = 1;
                break;
            }
        }
        bits = data_ov002_022cf16c.players[(1 - player) & 1].slots[target].flags;
        value = data_ov002_022cf16c.players[(1 - player) & 1].slots[target].active;
        if ((value & ~((bits >> 6) & 1)) & ~(((bits >> 1) | (bits >> 2)) & 1)) {
            switch (Ov002_GetSlotCardId((1 - player), target)) {
            case 0x10a6:
            case 0x1657:
                out->lose_target = 1;
                out->lose_source = 1;
                break;
            case 0x172c:
                if (out->lose_target)
                    out->lose_source = 1;
                break;
            case 0x129a:
                if (!data_ov002_022cf16c.players[(1 - player) & 1].slots[target].value) {
                    out->own_damage += data_ov002_022cd538.cards[player][source].attack;
                    out->lose_target = 1;
                }
                break;
            }
        }
        if (Ov002_SlotHasEffect(player, 11, 0x1669))
            special = 1;
        if (Ov002_SlotHasEffect(player, 11, 0x14a6))
            special = 1;
        out->lose_source |= gOv002_Battle.sides[player].destroy | gOv002_Battle.sides[player].unk30;
        out->lose_target |=
            gOv002_Battle.sides[(1 - player)].destroy | gOv002_Battle.sides[(1 - player)].unk30;
        out->result = out->opponent_damage > 0 || out->lose_target > out->lose_source;
        if (out->lose_target && out->lose_source) {
            if (data_ov002_022cd538.cards[player][source].attack >
                data_ov002_022cd538.cards[player][source].defense) {
                i = data_ov002_022cd538.cards[player][source].unk10;
                if (i <= 4 || i <= data_ov002_022cd538.cards[(1 - player)][target].unk10) {
                    int max = func_ov002_02283bc8(player, source, 1);
                    if (max <= data_ov002_022cd538.cards[player][source].attack && max >= 1600) {
                        if (max > func_ov002_02283bc8((1 - player), target, 1))
                            out->result = 1;
                    }
                }
            }
        }
        if (!out->lose_source && !out->lose_target && !Ov002_CountActiveCards(0x166c)) {
            if (func_ov002_021b30ac(player, source, 0x143a)) {
                if (Ov002_CountCounters1439((1 - player), target))
                    out->result = 1;
            }
            switch (Ov002_GetSlotCardId((1 - player), target)) {
            case 0x129c:
                if (func_ov002_02283bc8(player, source, 1) >= 1000 &&
                    data_ov002_022cf16c.players[player & 1].lifePoints > 1000 &&
                    out->own_damage <= 1000)
                    out->result = 1;
                break;
            case 0x152e:
                if (!data_ov002_022cf16c.players[(1 - player) & 1].slots[target].active &&
                    data_ov002_022cf16c.players[player & 1].lifePoints > 1000 &&
                    out->own_damage <= 1000)
                    out->result = 1;
                break;
            }
        }
        if (data_ov002_022cf16c.players[player & 1].lifePoints <= out->own_damage)
            out->result = 0;
        if (flag && special)
            out->result = 1;
    }
    gOv002_Battle = save;
}
