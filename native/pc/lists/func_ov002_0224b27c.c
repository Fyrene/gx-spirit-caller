extern unsigned int gOv002_Duel_GraveCount[];
extern char gOv002_Duel[];
extern void Ov002_AddToCardList(int player, int kind, int index);

void Ov002_ListCardsForEntireOwnGrave(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    unsigned int n = *(unsigned int *)((char *)gOv002_Duel_GraveCount + (player & 1) * 0x868);
    if (n <= i)
        return;
    do {
        Ov002_AddToCardList(player, 14, i);
        i++;
    } while (i < *(unsigned int *)(gOv002_Duel + (player & 1) * 0x868 + 0x14));
}
