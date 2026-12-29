#include "game/ov002_duel.h"

struct Arg {
    u16 id;
    u16 side : 1;
    u16 rest : 15;
    u16 rest2 : 6;
    u16 val : 9;
    u16 pad : 1;
};

extern void Ov002_AddPlayerEffect(int, int, int, int);

#include "adapter.h"
int Ov002_ResolveApplyOwnPlayerEffectByTurn(struct Arg *p)
{
    u32 h = p->id;
    u32 v;

    switch (h) {
    case 0x137e:
        if (p->side == gOv002_Duel.turnPlayer) {
            v = (gOv002_Duel.phase >= 1) << 1;
        } else {
            v = 1;
        }
        break;
    case 0x14fd:
        v = (p->side == gOv002_Duel.turnPlayer) + 1;
        break;
    default: pc_bad_effect_id(__func__, h);
    }
    {
        unsigned char t = v & 0xf;
        Ov002_AddPlayerEffect(p->side, h, (t << 4) | 1, p->val);
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveApplyOwnPlayerEffectByTurn)
