#include "screen.h"
#include "game/ov002_duel.h"

typedef struct Misc {
    unsigned short flags;
    char pad[0x80a];
    int f80c;
} Misc;

extern Misc gOv002_CommandQueue;

extern void Ov002_ExpireTurnEffects(void);

void Ov002_CommandClearTurnFlags(void) {
    int p;
    unsigned i;

    Ov002_StartScreenCommand(0x48, (gOv002_CommandQueue.flags & 0x8000) ? 1 : 0, 0, 0);
    for (p = 0; p < 2; p++) {
        for (i = 0; i <= 11; i++) {
            gOv002_Duel.players[p & 1].slots[i].flags = (unsigned short)gOv002_Duel.players[p & 1].slots[i].flags;
        }
    }
    gOv002_Duel.flags = (unsigned short)gOv002_Duel.flags;
    for (p = 0; p < 2; p++) {
        for (i = 0; i < gOv002_Duel.players[p & 1].graveCount; i++) {
            gOv002_Duel.players[p & 1].grave[i].fromEarlierTurn = 1;
        }
        for (i = 0; i < gOv002_Duel.players[p & 1].removedCount; i++) {
            gOv002_Duel.players[p & 1].removed[i].fromEarlierTurn = 1;
        }
    }
    Ov002_ExpireTurnEffects();
    gOv002_CommandQueue.f80c = 0;
}
