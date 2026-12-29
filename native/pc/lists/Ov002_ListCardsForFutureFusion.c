struct Slot { unsigned int id : 13; };
extern char gOv002_Duel[];
struct CountRow { unsigned int count; char padding[0x864]; };
extern struct CountRow gOv002_Duel_DeckCount[];
extern struct CountRow gOv002_Duel_ExtraCount[];
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern int Ov002_CanFuseFromDeck(int player, int id);
extern int Ov002_GetDeckFusionMaterialAction(int player, int kind, int idx);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForFutureFusion(int playerArg, int unused, int modeArg) {
    (void)unused;
    unsigned int player = playerArg;
    unsigned int mode = modeArg;
    unsigned int side;
    unsigned int offset;
    unsigned int i;
    if (mode == 0) {
        unsigned int count;
        side = player & 1;
        offset = side * 0x868;
        count = gOv002_Duel_ExtraCount[side].count;
        i = 0;
        if (count > i) {
            struct Slot *slot;
            char *base = offset + gOv002_Duel;
            slot = (struct Slot *)(base + 0x3a0);
            do {
                int id = slot->id;
                if (Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                    if (Ov002_CanFuseFromDeck(player, id) != 0)
                        Ov002_AddToCardList(player, 12, i);
                }
                i++;
                slot++;
            } while (i < *(unsigned int *)(base + 0x18));
        }
    } else {
        unsigned int count;
        side = player & 1;
        offset = side * 0x868;
        count = gOv002_Duel_DeckCount[side].count;
        i = 0;
        if (count > i) {
            char *base = offset + gOv002_Duel;
            do {
                if (Ov002_GetDeckFusionMaterialAction(player, 13, i) != 0)
                    Ov002_AddToCardList(player, 13, i);
                i++;
            } while (i < *(unsigned int *)(base + 0x10));
        }
    }
}
