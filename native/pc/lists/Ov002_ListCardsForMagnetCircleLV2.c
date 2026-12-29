extern char gOv002_Duel[];
extern int Card_IsMonster(int x);
extern unsigned int Card_GetType(int id);
extern int Ov002_GetHandCardLevel(int player, int index);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
struct Entry {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int pad:8;
    unsigned int index:8;
    unsigned int tail:2;
};
void Ov002_ListCardsForMagnetCircleLV2(int player, int unused, int idx) {
    (void)unused;
    int off = (player & 1) * 0x868;
    struct Entry *entries = (struct Entry *)(off + gOv002_Duel + 0x120);
    int id = entries[idx].id;
    if (Card_IsMonster(id) == 0) return;
    if (Card_GetType(id) != 7) return;
    if (Ov002_GetHandCardLevel(player, entries[idx].index * 2 + entries[idx].flag) > 2) return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
    Ov002_AddToCardList(player, 11, idx);
}
