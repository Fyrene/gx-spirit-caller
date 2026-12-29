#include "game/ov002_duel.h"

struct Input { unsigned short code; unsigned short side:1; unsigned short rest:15; };
struct State { char pad[0x5a8]; int state; int count; int flag; };
extern struct State gOv002_Chain;

extern void Ov002_QueueMoveCopyHandToDeck(int, int, int);
extern void Ov002_QueueDeckShuffle(int);
extern int Ov002_DrawCards(int a, int b);
#include "adapter.h"
int Ov002_ResolveShuffleHandAndRedraw(struct Input *self) {
    int side;
    switch (self->code) {
    case 0x15aa: case 0x17f3: side = 1 - self->side; break;
    case 0x16d9: side = self->side; break;
    default: pc_bad_effect_id(__func__, self->code);
    }
    switch (gOv002_Chain.state) {
    case 0x80:
        gOv002_Chain.count = 0;
        gOv002_Chain.flag = 0;
        /* fall through */
    case 0x7f:
        if (gOv002_Duel.players[side & 1].handCount) {
            if (side != gOv002_Duel.players[side & 1].hand[0].player) {
                gOv002_Chain.flag = 1;
                if (self->code != 0x17f3) gOv002_Chain.count++;
            } else { gOv002_Chain.count++; }
            Ov002_QueueMoveCopyHandToDeck(side, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(side);
        if (gOv002_Chain.flag) Ov002_QueueDeckShuffle(1 - side);
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(side, gOv002_Chain.count);
        return 0x7c;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveShuffleHandAndRedraw)
