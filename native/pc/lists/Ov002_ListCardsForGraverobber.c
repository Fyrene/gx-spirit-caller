typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;
extern char gOv002_Duel[];
extern char gOv002_Duel_GraveCount[];
extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForGraverobber(int arg0, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i;
    Card *p;
    char *base;
    int player = 1 - arg0;
    i = 0;
    if (*(unsigned int *)(gOv002_Duel_GraveCount + (player & 1) * 0x868) > i) {
        base = gOv002_Duel + (player & 1) * 0x868;
        p = (Card *)(base + 0x418);
        do {
            if (Card_GetType(p->id) == 0x16) {
                Ov002_AddToCardList(player, 14, i);
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
