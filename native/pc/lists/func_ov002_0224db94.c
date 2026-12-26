typedef struct Slot {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int pad : 8;
    unsigned int kind : 8;
    unsigned int rest : 2;
} Slot;
typedef struct Side { char pad[0x120]; Slot slots[466]; } Side;
extern Side data_ov002_022cf16c[];
extern int Card_IsMonster(int x);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224db94(int player, int arg1, int idx) {
    (void)arg1;
    int side = player & 1;
    Slot *row = data_ov002_022cf16c[side].slots;
    unsigned int id = row[idx].id;
    if (Card_IsMonster(id) != 0) {
        if (Ov002_CardHasAttribute(id, 1) != 0) {
            if (Ov002_GoesToGrave(row[idx].kind * 2 + row[idx].flag) != 0) {
                Ov002_AddToCardList(player, 11, idx);
            }
        }
    }
}
