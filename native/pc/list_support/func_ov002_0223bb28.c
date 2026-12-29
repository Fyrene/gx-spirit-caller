typedef unsigned int u32;
typedef unsigned short u16;
typedef union { u32 word; struct { u32 id:13; u32 rest:19; } bits; } Entry;
struct S {
    char pad0[0x494];
    int head;
    u16 entries[128];
    char pad1[0x104];
    int key, f6a0, count, f6a8, used, flag;
};
extern struct S gOv002_Chain;
extern int Card_GetFrame(int unused0);
extern int Card_AllowsFusionSummon(int a0);
extern int Card_AllowsFusionSubstitute(int x);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_GetFusionMaterialCount(int key);
extern void Ov002_LoadFusionRequirements(void);
extern void *Ov002_FindHandOrFieldFusionMaterial(int a);
extern int Ov002_FindInHand(u32 a, u32 b);
extern int Ov002_MatchFusionMaterialCard(int arg0, int arg1);
extern int Ov002_FindCard(int a);
extern int Ov002_MatchFusionMaterialSlot(int arg0, int arg1, int arg2);
int Ov002_CanFuseFromHandOrField(int arg0, int arg1)
{
    int i;
    Entry *p;
    int result;
    if (Card_GetFrame(arg1) != 3) return 0;
    if (Ov002_IsCardProhibited(arg1, -1) != 0) return 0;
    if (Card_AllowsFusionSummon(arg1) == 0) return 0;
    gOv002_Chain.key = arg1;
    gOv002_Chain.count = Ov002_GetFusionMaterialCount(arg1);
    gOv002_Chain.used = 0;
    gOv002_Chain.flag = Card_AllowsFusionSubstitute(arg1) == 0;
    Ov002_LoadFusionRequirements();
    for (i = 0; i < gOv002_Chain.count; i++) {
        p = Ov002_FindHandOrFieldFusionMaterial(arg0);
        if (p == 0) return 0;
        gOv002_Chain.entries[(u32)(gOv002_Chain.head + gOv002_Chain.used++) % 128] = ((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31);
        if (Ov002_FindInHand(arg0, ((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31)) >= 0) {
            Ov002_MatchFusionMaterialCard(p->bits.id, 1);
        } else {
            result = Ov002_FindCard(((p->word << 2) >> 24) * 2 + ((p->word << 18) >> 31));
            Ov002_MatchFusionMaterialSlot(result & 255, ((u16)result >> 8) & 255, 1);
        }
    }
    return 1;
}
