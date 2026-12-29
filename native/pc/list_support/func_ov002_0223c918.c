typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 top:2; } Card;
struct Player { char pad[0x14]; u32 count; char rest[0x850]; };
struct State { char pad[0x494]; u32 start; u16 entries[128]; char gap[0x104]; int key; int unk; u32 max; int unk2; u32 count; int flag; };
extern struct State gOv002_Chain;
extern char gOv002_Duel[];
extern char gOv002_Duel_GraveCount[];
extern int Card_GetFrame(int unused0);
extern int Card_AllowsFusionSummon(int a0);
extern int Card_AllowsFusionSubstitute(int x);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_GetFusionMaterialCount(int key);
extern void Ov002_LoadFusionRequirements(void);
extern int Ov002_MatchFusionMaterialCard(int arg0, int arg1);
extern int Ov002_MatchFusionMaterialSlot(int arg0, int arg1, int arg2);
extern int Ov002_GetFieldOrGraveFusionAction(int, int, int);
int Ov002_CanFuseFromFieldOrGrave(int a, int b)
{
    int i;
    char *base;
    Card *p;
    u32 offset;
    if (Card_GetFrame(b) != 3) return 0;
    if (Ov002_IsCardProhibited(b, -1) != 0) return 0;
    if (Card_AllowsFusionSummon(b) == 0) return 0;
    gOv002_Chain.key = b;
    gOv002_Chain.max = Ov002_GetFusionMaterialCount(b);
    gOv002_Chain.count = 0;
    gOv002_Chain.flag = Card_AllowsFusionSubstitute(b) == 0;
    Ov002_LoadFusionRequirements();
    offset = (a & 1) * 0x868;
    base = gOv002_Duel + offset;
    p = (Card *)(base + 0x30);
    for (i = 0; i <= 4; i++, p = (Card *)((char *)p + 0x14)) {
        if (Ov002_GetFieldOrGraveFusionAction(a, i, 0)) {
            Ov002_MatchFusionMaterialSlot(a, i, 1);
            gOv002_Chain.entries[(gOv002_Chain.start + gOv002_Chain.count++) & 0x7f] = p->value * 2 + p->bit;
            if (gOv002_Chain.count >= gOv002_Chain.max) return 1;
        }
    }
    if (Ov002_CanRemoveFromGrave(a, a)) {
        Card *p2;
        struct Player *q;
        u32 j;
        j = 0;
        if (j < *(u32 *)(gOv002_Duel_GraveCount + offset)) {
        q = (struct Player *)(gOv002_Duel + offset);
        p2 = (Card *)(base + 0x418);
        do {
            if (Ov002_GetFieldOrGraveFusionAction(a, 14, j)) {
                Ov002_MatchFusionMaterialCard(p2->id, 1);
                gOv002_Chain.entries[(gOv002_Chain.start + gOv002_Chain.count++) & 0x7f] = p2->value * 2 + p2->bit;
                if (gOv002_Chain.count >= gOv002_Chain.max) return 1;
            }
            j++;
            p2++;
        } while (j < q->count);
        }
    }
    return 0;
}
