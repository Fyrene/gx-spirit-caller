typedef unsigned int u32;
typedef struct { u32 id:13; u32 lo:1; u32 mid:8; u32 hi:8; u32 top:2; } Ent;
extern char gOv002_Duel[];
extern char gOv002_Duel_DeckCount[];
extern char gOv002_Duel_ExtraCount[];
extern int Card_HasSameName(int a, int b);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddToCardList(int a, int b, int c);
void Ov002_ListCardsForSameNameDeckOrExtra(int a, int b, int c) {
    (void)b;
    u32 off = (a & 1) * 0x868;



    u32 i = 0;
    Ent *p;
    char *base;
    if (i < *(u32 *)(gOv002_Duel_DeckCount + off)) {
        base = gOv002_Duel + off;
        p = (Ent *)(base + 0x260);
        do {
            if (Card_HasSameName(c, p->id) != 0) {
                if (Ov002_SlotHasEffectValue(a, 11, 0x12a1, p->hi * 2 + p->lo) == 0)
                    Ov002_AddToCardList(a, 13, i);
            }
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x10));
    }
    { Ent *q; char *base2; i = 0;
    if (i < *(u32 *)(gOv002_Duel_ExtraCount + off)) {
        base2 = gOv002_Duel + off;
        q = (Ent *)(base2 + 0x3a0);
        do {
            if (Card_HasSameName(c, q->id) != 0)
                Ov002_AddToCardList(a, 12, i);
            i++;
            q++;
        } while (i < *(u32 *)(base2 + 0x18));
    }
}
}
