extern char gOv002_Duel[];
extern char gOv002_HandCounts[];
extern char gOv002_Duel_DeckCount[];
extern int Card_IsElementalHero(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetHandCardLevel(int player, int cat);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int type, int idx);
struct Entry {
    unsigned int id:13;
    unsigned int flag:1;
    unsigned int unused:8;
    unsigned int category:8;
    unsigned int rest:2;
};
void Ov002_ListCardsForHeroSignal(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int offset = (player & 1) * 0x868;
    unsigned int i = 0;
    if (*(unsigned int *)(gOv002_HandCounts + offset) > i) {
        int id;
        struct Entry *row;
        char *base = gOv002_Duel + offset;
        row = (struct Entry *)(base + 0x120);
        do {
            id = row->id;
            if (Card_IsElementalHero(id) != 0 &&
                Ov002_GetHandCardLevel(player, row->category * 2 + row->flag) <= 4 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, 11, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0xc));
    }
    i = 0;
    if (*(unsigned int *)(gOv002_Duel_DeckCount + offset) > i) {
        struct Entry *row;
        char *base = gOv002_Duel + offset;
        int id;
        row = (struct Entry *)(base + 0x260);
        do {
            id = row->id;
            if (Card_IsElementalHero(id) != 0 &&
                (int)Card_GetLevel(id) <= 4 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, 13, i);
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
}
