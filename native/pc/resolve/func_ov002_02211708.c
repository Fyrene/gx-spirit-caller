#include "game/ov002_duel.h"

struct Card {
    unsigned short w0;
    unsigned short side : 1;
    unsigned short pad1 : 15;
    unsigned short pad2;
    unsigned short cnt : 8;
    unsigned short pad3 : 8;
};

struct G {
    unsigned char pad[0x5a8];
    int mode;
};
extern struct G gOv002_Chain;

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_GetTargetCopy(struct Card *c, int n);
extern int Ov002_FindInGrave(int side, int v);
extern int Ov002_ReturnGraveCardToHandOrExtra(struct Card *c, int side, int *p);

int Ov002_ResolveRecoverGraveTargets(struct Card *c)
{
    int r;
    switch (gOv002_Chain.mode) {
    case 0x80:
        Ov002_BeginEventGroup();
        /* fall through */
    case 0x7f:
        if (c->cnt != 0) {
            r = Ov002_GetTargetCopy(c, c->cnt - 1);
            r = Ov002_FindInGrave(c->side, r);
            if (r >= 0)
                Ov002_ReturnGraveCardToHandOrExtra(c, c->side, (int *)&gOv002_Duel.players[c->side & 1].grave[r]);
            c->cnt = (unsigned short)(c->cnt + 0xffff);
            return 0x7f;
        }
        Ov002_EndEventGroup();
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRecoverGraveTargets)
