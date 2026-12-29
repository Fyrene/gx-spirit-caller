#include "game/ov002_duel.h"

extern int Card_HasSameName(int id, int other);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForNamedDeckSearch(int player, int id, int unused2)
{
    (void)unused2;
    u32 i;
    u32 side;
    Ov002CardWord *e;
    switch (id) {
    case 0x1293: id = 0x1291; break;
    case 0x1308: id = 0x12e5; break;
    case 0x139d: id = 0xfe4; break;
    case 0x1807: id = 0x180b; break;
    case 0x180b: id = 0x180c; break;
    case 0x180c: id = 0x1807; break;
    case 0x189f: id = 0x18a3; break;
    }
    i = 0;
    side = player & 1;
    if (i >= gOv002_Duel.players[side].deckCount) return;
    e = gOv002_Duel.players[side].deck;
    do {
        if (Card_HasSameName(e->id, id) != 0) {
            Ov002_AddToCardList(player, 13, i);
        }
        i++;
        e++;
    } while (i < gOv002_Duel.players[side].deckCount);
}
