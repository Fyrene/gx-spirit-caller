typedef unsigned int u32;
extern char gOv002_Duel[];
typedef struct { u32 count; char pad[0x864]; } Counts;
extern Counts gOv002_Duel_GraveCount[];
extern int Card_HasSameName(int a, int b);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_AddToCardList(u32 a, u32 b, u32 c);
typedef struct { u32 id:13; u32 rest:19; } Ent;
void Ov002_ListCardsForEitherNamedGraveSummon(int sideArg, int kindArg, int unused2)
{
    (void)unused2;
    u32 side = sideArg;
    u32 kind = kindArg;
    int ids[2];
    u32 i;
    int j;
    Ent *e;
    char *base;


    int id;
    switch (kind) {
    case 0x1294: ids[0] = 0x1291; ids[1] = 0x1293; break;
    case 0x1631: ids[0] = 0xfc9; ids[1] = 0x1377; break;
    }

    i = 0;
    kind = side & 1;
    if (i >= gOv002_Duel_GraveCount[kind].count) return;
    base = gOv002_Duel + kind * 0x868;
    e = (Ent *)(base + 0x418);
    do {
        for (j = 0; j < 2; j++) {
            id = ids[j];
            if (Card_HasSameName(e->id, id) != 0 && Ov002_IsSummonTypeAndAttributeAllowed(side, id) != 0) {
                Ov002_AddToCardList(side, 0xe, i);
                break;
            }
        }
        i++;
        e++;
    } while (i < *(u32 *)(base + 0x14));
}
