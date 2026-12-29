struct Event { unsigned id:9; unsigned pad:7; unsigned flag16:1; unsigned pad17:2; unsigned kind:4; unsigned rest:9; };
struct Card { unsigned id:13; unsigned rest:19; };
extern char gOv002_Chain[];
extern struct Event gOv002_Chain_EventDetails[];
extern char gOv002_Duel[];
extern int Card_IsMonster(int x);
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForRopeOfLife(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned i = 0;
    char *types;
    struct Event *event;
    char *base;
    int idx;
    if (*(unsigned *)(gOv002_Chain + 0x5d4) <= i) return;
    base = gOv002_Duel + (player & 1) * 0x868;
    types = gOv002_Chain;
    event = gOv002_Chain_EventDetails;
    do {
        if ((unsigned char)types[0x5dc] == 0x16 && event->flag16 != 0 && ((*(unsigned *)event << 16) >> 31) != 0 && event->kind == 14) {
            idx = Ov002_FindInGrave(player, event->id);
            if (idx >= 0 && Card_IsMonster(((struct Card *)(base + 0x418))[idx].id) != 0 && Ov002_CanSpecialSummonFromGrave(player, player, idx) != 0) {
                Ov002_AddToCardList(player, 14, idx);
            }
        }
        i++;
        types++;
        event++;
    } while (i < *(unsigned *)(gOv002_Chain + 0x5d4));
}
