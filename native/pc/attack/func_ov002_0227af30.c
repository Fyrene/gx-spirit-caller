#include "stats.h"
#include "game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);

void func_ov002_0227af30(int a, int b, Ov002CardStats *out) {
    u32 id;
    if (data_ov002_022cf16c.players[a & 1].slots[b].active == 0) {
        id = data_ov002_022cf16c.players[a & 1].slots[b].card.id;
        if ((data_ov002_022cf16c.players[a & 1].slots[b].flags >> 8) & 1) {
            data_ov002_022cf16c.players[a & 1].slots[b].active = 1;
            Ov002_ComputeCardStats(a, b, out);
            data_ov002_022cf16c.players[a & 1].slots[b].active = 0;
            return;
        }
        out->unk10 = Card_GetLevel(id);
        if (data_ov002_022cf16c.players[(1 - a) & 1].lifePoints < 1000 ||
            Ov002_CountActiveCardsOf(a, 0x130c, -1)) {
            if (out->unk10 <= 4) {
                out->attack = 1300;
                out->defense = 2000;
            } else {
                out->attack = 1700;
                out->defense = 2400;
            }
        } else {
            if (out->unk10 <= 4) {
                out->attack = 1200;
                out->defense = 1000;
            } else {
                out->attack = 2100;
                out->defense = 1800;
            }
        }
        out->unk08 = 0;
        out->kind = 0;
        out->id = 0;
    } else {
        Ov002_ComputeCardStats(a, b, out);
    }
}
