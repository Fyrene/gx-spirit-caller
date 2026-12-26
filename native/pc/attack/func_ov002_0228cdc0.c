#include "stats.h"
extern unsigned int Ov002_Random(unsigned int x);
extern int func_ov002_021be384(int a0, int a1, int a2);
extern int func_ov002_022815a4(int id, int flag);
extern int func_ov002_0228c584(int player, unsigned int mask, int attack, int defense);
extern int func_ov002_0228cba8(int player, unsigned int mask);
#include "game/ov002_duel.h"
int func_ov002_0228cdc0(int player, unsigned int mask, int flag) {
    int list[11];
    Ov002CardStats info;
    int i, shift, temp, slot;
    int count = 0;
    const Ov002Slot *entry;
    unsigned int valid;

    i = 0;

    for (; i <= 10; i++) {
        if (mask & (1u << (i + (player << 4)))) {
            list[count] = i;
            count++;
        }
    }
    for (shift = count - 1; shift > 0; shift--) {
        int random = Ov002_Random(shift + 1);
        temp = list[shift];
        list[shift] = list[random];
        list[random] = temp;
    }
    for (i = 0; i < count; i++) {
        slot = list[i];
        entry = &data_ov002_022cf16c.players[player & 1].slots[slot];
        if ((entry->flags >> 8) & 1) {
            if (func_ov002_022815a4(entry->card.id, flag))
                return slot;
        }
    }
    if (data_ov002_022cf16c.phase == 3 && data_ov002_022cf16c.turnPlayer == player) {
        valid = 0;

        for (i = 0; i <= 10; i++) {
            if (mask & (1u << (i + (player << 4)))) {
                if (func_ov002_021be384(player, i, 1))
                    valid |= 1u << (i + (player << 4));
            }
        }
        slot = func_ov002_0228c584(player, valid, 1, 0);
        if (slot >= 0) {
            func_ov002_0227b090(player, slot, &info);
            if (info.attack >= data_ov002_022cf16c.players[(1 - player) & 1].lifePoints)
                return slot;
        }
    }
    slot = func_ov002_0228c584(player, mask, 1, 1);
    if (slot >= 0)
        return slot;
    return func_ov002_0228cba8(player, mask);
}
