#include "game/ov002_duel.h"

struct Self0222d230 {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short _pad : 15;
};

extern char gOv002_Chain[];

extern void Ov002_RequestRandomHandChoice(int a, int b);
extern void Ov002_QueueMoveCopyHandToDeck(int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int a);

int Ov002_ResolveShuffleRandomHandCardIntoDeck(struct Self0222d230 *self) {
    int v = *(int *)(gOv002_Chain + 0x5a8);

    if (v == 0x7f) {
        goto handle_7f;
    }
    if (v == 0x80) {
        int q = 1 - self->b0;
        int p = q & 1;
        if (gOv002_Duel.players[p].handCount == 0) {
            return 0;
        }
        Ov002_RequestRandomHandChoice(q, 0);
        return 0x7f;
    }
    goto out;
handle_7f:
    {
        int q = 1 - self->b0;
        int p = q & 1;
        unsigned short idx = gOv002_Duel.replyValues[0];
        int bit = gOv002_Duel.players[p].hand[idx].player;
        Ov002_QueueMoveCopyHandToDeck(q, idx, 1);
        Ov002_QueueDeckShuffle(bit);
        return 0;
    }
out:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveShuffleRandomHandCardIntoDeck)
