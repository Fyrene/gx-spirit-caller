typedef unsigned int u32;

extern char gOv002_Duel[];
extern u32 gOv002_Duel_DeckCount[];

extern int Card_IsMonster(u32 id);
extern int Card_GetDefenceOrUnknown(u32 id);
extern int Ov002_SlotHasEffectValue(u32 a, u32 b, u32 c, u32 d);
extern void Ov002_AddToCardList(u32 a, u32 b, u32 c);

typedef struct {
    u32 id : 13;
    u32 bit : 1;
    u32 mid : 8;
    u32 hi : 8;
    u32 rest : 2;
} Ent;

void Ov002_ListCardsForWitchOfTheBlackForest(int sideArg, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    u32 side = sideArg;
    u32 i = 0;
    u32 off = (side & 1) * 0x868;
    Ent *e;
    char *base;

    if (i >= *(u32 *)((char *)gOv002_Duel_DeckCount + off)) {
        return;
    }
    base = gOv002_Duel + off;
    e = (Ent *)(base + 0x260);
    do {
        if (Card_IsMonster(e->id) != 0 && Card_GetDefenceOrUnknown(e->id) <= 0x5dc) {
            if (Ov002_SlotHasEffectValue(side, 0xb, 0x12a1, e->hi * 2 + e->bit) == 0) {
                Ov002_AddToCardList(side, 0xd, i);
            }
        }
        i++;
        e++;
    } while (i < *(u32 *)(base + 0x10));
}
