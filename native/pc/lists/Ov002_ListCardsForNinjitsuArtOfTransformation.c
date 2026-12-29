typedef unsigned int u32;
struct Slot { u32 id:13; u32 flag:1; u32 pad:8; u32 index:8; u32 rest:2; };
extern char gOv002_Duel[];
extern char gOv002_HandCounts[];
extern char gOv002_Duel_DeckCount[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern unsigned int Ov002_GetHandCardLevel(int player, int index);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddToCardList(int player, int kind, int index);
void Ov002_ListCardsForNinjitsuArtOfTransformation(int player, int unused, int limitArg) {
    (void)unused;
    unsigned int limit = limitArg;
    int offset = (player & 1) * 0x868;
    unsigned int i = 0;
    if (i < *(unsigned int *)(gOv002_HandCounts + offset)) {
        int id;
        struct Slot *row;
        char *base = gOv002_Duel + offset;
        row = (struct Slot *)(base + 0x120);
        do {
            id = row->id;
            unsigned int type = Card_GetType(id);
            if (type == 10 || type == 11 || type == 16) {
                if (Ov002_GetHandCardLevel(player, row->index * 2 + row->flag) <= limit) {
                    if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                        if (Ov002_SlotHasEffectValue(player, 11, 0x12a1, row->index * 2 + row->flag) == 0) {
                            Ov002_AddToCardList(player, 11, i);
                        }
                    }
                }
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0xc));
    }
    i = 0;
    if (i < *(unsigned int *)(gOv002_Duel_DeckCount + offset)) {
        int id;
        struct Slot *row;
        char *base = gOv002_Duel + offset;
        row = (struct Slot *)(base + 0x260);
        do {
            id = row->id;
            unsigned int type = Card_GetType(id);
            if (type == 10 || type == 11 || type == 16) {
                if (Card_GetLevel(id) <= limit) {
                    if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                        if (Ov002_SlotHasEffectValue(player, 11, 0x12a1, row->index * 2 + row->flag) == 0) {
                            Ov002_AddToCardList(player, 13, i);
                        }
                    }
                }
            }
            i++;
            row++;
        } while (i < *(unsigned int *)(base + 0x10));
    }
}
