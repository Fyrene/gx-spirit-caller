struct Slot { unsigned id:13; unsigned side:1; unsigned pad:8; unsigned index:8; unsigned rest:2; };
extern char data_ov002_022cf16c[];
extern unsigned int Card_GetType(int id);
extern int Card_IsRoid(int x);
extern int func_ov002_021c38c4(int side, int index);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForWonderGarage(int playerArg, int unused, int idxArg) {
    (void)unused;
    unsigned player = playerArg;
    unsigned idx = idxArg;
    struct Slot *slots;
    unsigned id;
    slots = (struct Slot *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x120);
    id = slots[idx].id;
    if (Card_IsRoid(id) != 0 &&
        Card_GetType(id) == 7 &&
        func_ov002_021c38c4(player, slots[idx].index * 2 + slots[idx].side) <= 4 &&
        func_ov002_021ca440(player, id) != 0)
        Ov002_AddToCardList(player, 11, idx);
}
