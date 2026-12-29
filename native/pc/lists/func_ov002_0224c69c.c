#include <stdlib.h>
typedef unsigned int u32;
struct Card { u32 id:13; u32 rest:19; };
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern int Card_HasSameName(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern char gOv002_Duel[];
extern char gOv002_HandCounts[];
extern char gOv002_Duel_DeckCount[];
extern char gOv002_Duel_GraveCount[];
void Ov002_ListCardsForNamedDeckGraveOrHandSummon(int player, int card, int unused2) {
    (void)unused2;
    u32 i;
    int offset;
    int id;
    struct Card *p;
    char *row;
    switch (card) {
    case 0x1610: id = 0x1377; break;
    case 0x1611: id = 0xfc9; break;
    case 0x167d: id = 0x167c; break;
    case 0x1713: id = 0x16f8; break;
    case 0x195c: id = 0x1951; break;
    case 0x19b1: id = 0x19a9; break;
    default: abort(); /* outside the EUR dispatch domain */
    }
    if (!Ov002_IsSummonTypeAndAttributeAllowed(player, id)) return;
    offset = (player & 1) * 0x868;
    i = 0;
    if (i < *(u32 *)(gOv002_Duel_DeckCount + offset)) {
        row = gOv002_Duel + offset;
        p = (struct Card *)(row + 0x260);
        do {
            if (Card_HasSameName(p->id, id))
                Ov002_AddToCardList(player, 13, i);
            i++;
            p++;

        } while (i < *(u32 *)(row + 0x10));
    }
    if (!Ov002_CountActiveCards(0x159d) || Ov002_CountActiveCardsOf(player, 0x158b, -1)) {
        struct Card *q;
        char *row2;
        i = 0;
        if (i < *(u32 *)(gOv002_Duel_GraveCount + offset)) {
            row2 = gOv002_Duel + offset;
            q = (struct Card *)(row2 + 0x418);
            do {
                if (Card_HasSameName(q->id, id))
                    Ov002_AddToCardList(player, 14, i);
                i++;
            q++;

            } while (i < *(u32 *)(row2 + 0x14));
        }
    }
    {
    struct Card *p3;
    char *row3;
    i = 0;
    if (i < *(u32 *)(gOv002_HandCounts + offset)) {
        row3 = gOv002_Duel + offset;
        p3 = (struct Card *)(row3 + 0x120);
        do {
            if (Card_HasSameName(p3->id, id))
                Ov002_AddToCardList(player, 11, i);
            i++;
            p3++;

        } while (i < *(u32 *)(row3 + 0xc));
    }
}











}
