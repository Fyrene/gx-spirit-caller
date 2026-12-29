struct Slot { unsigned id:13; unsigned side:1; unsigned pad:8; unsigned index:8; unsigned rest:2; };
struct Entry { unsigned index:9; unsigned player:1; unsigned rest:22; };
extern char gOv002_Duel[];
extern char gOv002_Chain[];
extern struct Entry gOv002_Chain_EventDetails[];
extern int Card_IsMonster(int x);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForDestinyHeroDasher(int playerArg, int unused, int idxArg) {
    (void)unused;
    unsigned player = playerArg;
    unsigned idx = idxArg;
    struct Slot *slots;
    int id;
    unsigned i;
    char *p;
    struct Entry *entry;
    unsigned count;
    int key;
    slots = (struct Slot *)(gOv002_Duel + (player & 1) * 0x868 + 0x120);
    id = slots[idx].id;
    if (Card_IsMonster(id) == 0) return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
    key = slots[idx].index * 2 + slots[idx].side;
    p = gOv002_Chain;
    count = *(unsigned *)(p + 0x5d4);
    i = 0;
    if (i < count) {
        entry = gOv002_Chain_EventDetails;
        do {
            if (*(unsigned char *)(p + 0x5dc) == 0x19 && player == entry->player && key == entry->index) {
                Ov002_AddToCardList(player, 11, idx);
                break;
            }
            i++;
            p++;
            entry++;
        } while (i < count);
    }
}
