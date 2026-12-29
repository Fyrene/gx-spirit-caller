#include "game/ov002_duel.h"

typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
typedef struct { int side; int pos; int f8; int packed; int pad[7]; int flag; int tail[2]; } Entry;

extern Entry gOv002_BattleSides[];

extern int Ov002_QueueRemoveFromPlayInBattleBuffer(Card021c1e44 *card, int idx, int flags);
extern int Ov002_RemoveSlotFromPlay(void *a, int b, int c, int unused3);
int Ov002_ResolveRemoveBothBattleMonsters(Card021c1e44 *card)
{
    int i;
    for (i = 0; i < 2; i++) {
        Entry *p = &gOv002_BattleSides[gOv002_Duel.turnPlayer ^ i];
        if (p->flag != 0) {
            Ov002_QueueRemoveFromPlayInBattleBuffer(card, i, 0);
        } else {
            int side = p->side;
            int pos = p->pos;
            Ov002Slot *obj = &gOv002_Duel.players[side & 1].slots[pos];
            if (p->packed == obj->card.index * 2 + obj->card.player)
                Ov002_RemoveSlotFromPlay(card, side, pos, 0);
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRemoveBothBattleMonsters)
