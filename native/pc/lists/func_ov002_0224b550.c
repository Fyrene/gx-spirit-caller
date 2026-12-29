extern int gOv002_Duel_GraveCount[];
extern char gOv002_Duel[];
extern void Ov002_AddToCardList(int a, int b, int c);

void Ov002_ListCardsForEntireOpponentGrave(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    unsigned int p = 1 - player;
    unsigned int n = *(unsigned int *)((char *)gOv002_Duel_GraveCount + (p & 1) * 0x868);

    if (i >= n) {
        return;
    }
    do {
        Ov002_AddToCardList(p, 14, i);
        i++;
    } while (i < *(unsigned int *)(gOv002_Duel + (p & 1) * 0x868 + 0x14));
}
