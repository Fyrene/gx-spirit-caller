struct CountBlock { unsigned int count; char pad[0x864]; };
extern char gOv002_Duel[];
extern struct CountBlock gOv002_Duel_GraveCount[];
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForSoulRelease(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    int p = 1 - player;
    char *base;
    if (gOv002_Duel_GraveCount[p & 1].count > i) {
        base = gOv002_Duel + (p & 1) * 0x868;
        do {
            Ov002_AddToCardList(p, 14, i);
            i++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
    i = 0;
    if (gOv002_Duel_GraveCount[player & 1].count > i) {
        base = gOv002_Duel + (player & 1) * 0x868;
        do {
            Ov002_AddToCardList(player, 14, i);
            i++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}
