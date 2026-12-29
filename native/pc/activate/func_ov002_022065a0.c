typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
} S022065a0;

extern char gOv002_Duel_DeckCount[];
extern int Ov002_GetCardListArgument(S022065a0 *);
extern int Ov002_CountListableCards(int, unsigned short, int);

int Ov002_CanActivateWithDeckOrListEntry(S022065a0 *p, int unused1) {
    (void)unused1;
    int player = p->bit0 & 1;
    if (*(int *)(gOv002_Duel_DeckCount + player * 0x868) == 0) {
        int r = Ov002_GetCardListArgument(p);
        if (Ov002_CountListableCards(p->bit0, p->w0, r) == 0) {
            return 0;
        }
    }
    return 1;
}

#include "checks.h"

int check_Ov002_CanActivateWithDeckOrListEntry(void *card, void *context)
{
    return Ov002_CanActivateWithDeckOrListEntry(card, context != 0);
}
