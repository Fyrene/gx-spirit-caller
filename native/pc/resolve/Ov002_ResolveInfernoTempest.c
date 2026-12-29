#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int side; };
extern struct State gOv002_Chain;

extern int Card_IsMonster(int x);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern void Ov002_QueueRemoveFromPlayByDeckId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateEffect(void *p, void *q);
extern void Ov002_RequestShowOtherDeck(int arg0);
static inline int otherSide(int side, const struct Self *self) {
    return side != self->side;
}

int Ov002_ResolveInfernoTempest(void *p, void *q) {
    const int side = gOv002_Chain.side;
    int i;
    int id;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (!Ov002_CanActivateEffect(p, q)) return 0;
        gOv002_Chain.side = gOv002_Duel.turnPlayer;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        i = 0;
        if ((unsigned)i < gOv002_Duel.players[side & 1].deckCount) {
            do {
                id = gOv002_Duel.players[side & 1].deck[i].id;
                if (Card_IsMonster(id) != 0) {
                    Ov002_QueueRemoveFromPlayByDeckId(side, id, 0, otherSide(side, p));
                    return 0x7f;
                }
            } while ((unsigned)++i < gOv002_Duel.players[side & 1].deckCount);
        }
        return 0x7e;
    }
    case 0x7e: {
        for (i = gOv002_Duel.players[side & 1].graveCount - 1; i >= 0; i--) {
            if (Card_IsMonster(gOv002_Duel.players[side & 1].grave[i].id)) {
                Ov002_QueueRemoveFromPlayByGraveCopy(side, &gOv002_Duel.players[side & 1].grave[i], otherSide(side, p));
                return 0x7e;
            }
        }
        return 0x78;
    }
    case 0x78:
        gOv002_Chain.side = 1 - side;
        if (gOv002_Chain.side != gOv002_Duel.turnPlayer) return 0x7f;
        Ov002_EndEventGroup();
        return 0x64;
    case 0x64:
        Ov002_RequestShowOtherDeck(1 - gOv002_Duel.turnPlayer);
        return 0x63;
    case 0x63:
        Ov002_RequestShowOtherDeck(gOv002_Duel.turnPlayer);
        return 0x62;
    case 0x62:
        Ov002_QueueDeckShuffle(gOv002_Duel.turnPlayer);
        return 0x61;
    case 0x61:
        Ov002_QueueDeckShuffle(1 - gOv002_Duel.turnPlayer);
        return 0;
    default:
        return 0;
    }
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveInfernoTempest, 0)
