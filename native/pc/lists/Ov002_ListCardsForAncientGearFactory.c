typedef unsigned short u16;
struct Card { unsigned int id:13; unsigned int flag:1; unsigned int pad:8; unsigned int index:8; unsigned int tail:2; };
struct Player { char pad[0x120]; struct Card cards[80]; char tail[0x608]; };
struct State { char pad[0x494]; int idx; u16 tbl[128]; };
extern struct State gOv002_Chain;
extern char gOv002_Duel[];
extern unsigned int gOv002_Duel_GraveCount[];
extern int Card_IsMonster(int x);
extern int Card_IsAncientGear(int x);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetHandCardLevel(int side, int index);
extern int Ov002_CanMakeCardListLevelSum(int n, int target);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForAncientGearFactory(int player, int unused, int argArg) {
    (void)unused;
    unsigned int arg = argArg;
    int counts[13];
    int target = (u16)(arg >> 16);
    u16 index = arg;
    int off;
    struct Card *entry;
    char *base;
    unsigned int i;
    int j, k, n, c;
    if (target == 0) {
        int offset = player & 1;
        struct Card *entries;
        offset *= 0x868;
        entries = (struct Card *)(gOv002_Duel + offset + 0x120);
        int id = entries[index].id;
        if (Card_IsMonster(id) == 0) return;
        if (Card_IsAncientGear(id) == 0) return;
        target = Ov002_GetHandCardLevel(player, entries[index].index * 2 + entries[index].flag);
        if (target <= 4) return;
        target *= 2;
    }
    for (j=1; j<=12; j++) counts[j]=0;
    off=(player & 1)*0x868;
    i=0;
    if (*(unsigned int *)((char *)gOv002_Duel_GraveCount+off)>i) {
        base=gOv002_Duel+off;
        entry=(struct Card *)(base+0x418);
        do {
            int id=entry->id;
            if (Card_IsMonster(id)!=0 && Card_IsAncientGear(id)!=0) counts[Card_GetLevel(id)]++;
            i++;
            entry++;
        } while (i<*(unsigned int *)(base+0x14));
    }
    for (j=12; j>=1; j--) {
        if (counts[j]!=0) {
            n=0;
            for (k=12; k>=1; k--) {
                for (c=(j==k); c<counts[k]; c++) {
                    gOv002_Chain.tbl[(gOv002_Chain.idx+n)&0x7f]=(u16)k;
                    n++;
                }
            }
            if (Ov002_CanMakeCardListLevelSum(n-1,target-j)==0) counts[j]=0;
        }
    }
    i=0;
    if (*(unsigned int *)((char *)gOv002_Duel_GraveCount+off)>i) {
        struct Card *entry;
        char *base;
        base=gOv002_Duel+off;
        entry=(struct Card *)(base+0x418);
        do {
            int id=entry->id;
            if (Card_IsMonster(id)!=0 && Card_IsAncientGear(id)!=0 && counts[Card_GetLevel(id)]!=0)
                Ov002_AddToCardList(player,14,i);
            i++;
            entry++;
        } while (i<*(unsigned int *)(base+0x14));
    }
}
