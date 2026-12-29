extern int Card_IsDestinyHero(int a0);
extern int Ov002_GetHandCardLevel(int player, int index);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int index);
extern char gOv002_Duel[];
struct Slot {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int pad:8;
    unsigned int index:8;
    unsigned int tail:2;
};
void Ov002_ListCardsForDSpirit(int player, int unused, int idx)
{
    (void)unused;
    int offset = (player & 1) * 0x868;
    struct Slot *row = (struct Slot *)(offset + gOv002_Duel + 0x120);
    int id = row[idx].id;
    if (Card_IsDestinyHero(id) == 0) return;
    if (Ov002_GetHandCardLevel(player, row[idx].index * 2 + row[idx].flag) > 4) return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
    Ov002_AddToCardList(player, 11, idx);
}
