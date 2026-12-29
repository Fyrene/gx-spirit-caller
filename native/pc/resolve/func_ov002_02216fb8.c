typedef unsigned int u32;
typedef unsigned short u16;

struct Hdr {
    u16 w0;
    u16 b0 : 1;
    u16 rest : 15;
};

extern int gOv002_Chain[];
extern char gOv002_Duel[];
extern int Ov002_FindInDeckById(int a, int b);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_QueueDeckShuffle(int a);
extern void Ov002_RequestShowOtherDeck(int a);

int Ov002_ResolveSearchPolymerization(struct Hdr *arg)
{
    switch (gOv002_Chain[0x5a8 / 4]) {
    case 0x80: {
        int idx = Ov002_FindInDeckById(arg->b0, 0x12e5);
        if (idx >= 0) {
            if (Ov002_AddDeckCardToHand(arg->b0, gOv002_Duel + (arg->b0 & 1) * 0x868 + 0x260 + idx * 4)) {
                return 0x64;
            }
        }
        Ov002_ShowPrompt(arg->b0, 0x15);
        return 0x6f;
    }
    case 0x6f:
        Ov002_RequestShowOtherDeck(1 - arg->b0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(arg->b0);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSearchPolymerization)
