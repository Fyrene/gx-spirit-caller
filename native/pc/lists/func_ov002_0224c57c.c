extern int Card_IsMonster(int x);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);
extern char gOv002_Duel[];
extern char gOv002_Duel_GraveCount[];
struct Slot { unsigned int id:13; unsigned int rest:19; };

void Ov002_ListCardsForOpponentGraveRevival(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i;
    struct Slot *slot;
    char *row;
    int other = 1 - player;
    i = 0;
    if (*(unsigned int *)(gOv002_Duel_GraveCount + (other & 1) * 0x868) <= i) return;
    row = gOv002_Duel + (other & 1) * 0x868;
    slot = (struct Slot *)(row + 0x418);
    do {
        if (Card_IsMonster(slot->id) != 0 && Ov002_CanSpecialSummonFromGrave(player, other, i) != 0)
            Ov002_AddToCardList(other, 0xe, i);
        i++;
        slot++;
    } while (i < *(unsigned int *)(row + 0x14));
}
