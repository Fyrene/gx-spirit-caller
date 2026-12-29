typedef struct {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int pad : 8;
    unsigned int kind : 8;
    unsigned int top : 2;
} Card;
typedef struct { char pad[0x1da2]; unsigned short ids[5]; } Global;
extern Global gOv002_Duel;
typedef struct { unsigned int count; char pad[0x864]; } CountRow;
extern CountRow gOv002_Duel_DeckCount[];
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForPainfulChoice(int player, int unused, int mode) {
    (void)unused;
    if (mode != 0) {
        int i;
        int other = 1 - player;
        char *base = (char *)&gOv002_Duel + (other & 1) * 0x868;
        for (i = 0; i < 5; i++) {
            unsigned int j;
            for (j = 0; j < *(unsigned int *)(base + 0x10); j++) {
                if (gOv002_Duel.ids[i] == ((Card *)(base + 0x260))[j].id) break;
            }
            Ov002_AddToCardList(other, 13, j);
        }
        return;
    }
    {
        Card *p;
        char *base;
        unsigned int i = 0;
        if (gOv002_Duel_DeckCount[player & 1].count > i) {
            base = (char *)&gOv002_Duel + 0x868 * (player & 1);
            p = (Card *)(base + 0x260);
            do {
                if (Ov002_SlotHasEffectValue(player, 11, 0x12a1, p->kind * 2 + p->flag) == 0) {
                    Ov002_AddToCardList(player, 13, i);
                }
                i++;
                p++;
            } while (i < *(unsigned int *)(base + 0x10));
        }
    }
}
