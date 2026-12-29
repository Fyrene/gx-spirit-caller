struct Slot { unsigned id:13; unsigned side:1; unsigned pad:8; unsigned index:8; unsigned rest:2; };
extern char gOv002_Duel[];
extern unsigned int Card_GetType(int id);
extern int Card_IsRoid(int x);
extern int Ov002_GetHandCardLevel(int side, int index);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForWonderGarage(int playerArg, int unused, int idxArg) {
    (void)unused;
    unsigned player = playerArg;
    unsigned idx = idxArg;
    struct Slot *slots;
    unsigned id;
    slots = (struct Slot *)(gOv002_Duel + (player & 1) * 0x868 + 0x120);
    id = slots[idx].id;
    if (Card_IsRoid(id) != 0 &&
        Card_GetType(id) == 7 &&
        Ov002_GetHandCardLevel(player, slots[idx].index * 2 + slots[idx].side) <= 4 &&
        Ov002_CanSpecialSummonCard(player, id) != 0)
        Ov002_AddToCardList(player, 11, idx);
}
