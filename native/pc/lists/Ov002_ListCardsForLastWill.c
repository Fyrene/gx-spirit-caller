typedef struct {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int pad : 8;
    unsigned int kind : 8;
    unsigned int top : 2;
} Card;

extern char gOv002_Duel[];
extern unsigned int gOv002_Duel_DeckCount[];
extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Ov002_CanSpecialSummonCard(int player, int id);
extern int Ov002_SlotHasEffectValue(int a, int b, int c, int d);
extern void Ov002_AddToCardList(int a, int b, int c);

void Ov002_ListCardsForLastWill(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    int off = (player & 1) * 0x868;
    int id;
    Card *p;
    char *row;
    if (*(unsigned int *)((char *)gOv002_Duel_DeckCount + off) > i) {
        row = gOv002_Duel + off;
        p = (Card *)(row + 0x260);
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 0x5dc &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
                if (Ov002_SlotHasEffectValue(player, 0xb, 0x12a1, p->kind * 2 + p->flag) == 0) {
                    Ov002_AddToCardList(player, 0xd, i);
                }
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(row + 0x10));
    }
}
