#include "deck/game/ov006_core.h"
#include "card.h"
#include "resources.h"
#include "card_storage.h"
#include "sorted_array.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern int pc_deck_load_tables(void);
extern int Card_GetPasswordPrice(int),Card_FindByPassword(int);
#define gSharedState reference_state
#define Array_FindSorted reference_find
#include "../../src/main/Array_FindSorted.c"
#undef Array_FindSorted
#undef gSharedState
int reference_state[11];
_Static_assert(offsetof(SharedState,searchPlace)==40,"EUR search result");

static int compare(const void *p,const void *q) {
    return *(const unsigned char *)p-*(const unsigned char *)q;
}
static int arrays(void){
    unsigned char data[65*16],want[65*16];
    for(int width=1;width<=16;width++)for(int n=0;n<=64;n++)for(int copies=1;copies<=8;copies++){
        memset(data,0x55,sizeof data);
        memset(want,0xa5,sizeof want);
        int count=0;
        for(int i=0;i<n;i++){
            memset(data+i*width,i,width);
            data[i*width]=2*(i/copies)+1;
            if(!(i%copies))memcpy(want+width*count++,data+i*width,width);
        }
        if(n)for(int j=0;j<=2*n+1;j++){
            unsigned char key=j;
            int idx=reference_find(&key,(char *)data,n,width,compare);
            CHECK(Array_FindSorted(&key,data,n,width,compare)==idx);
            CHECK(gSharedState.searchPlace==reference_state[10]);
        }
        CHECK(Array_RemoveDuplicates(data,n,width,compare)==count);
        CHECK(!memcmp(data,want,width*count) && data[n*width]==0x55);
    }
    return 0;
}
typedef int Predicate(int);
extern Predicate func_0202b43c, func_0202b454, func_0202b46c, func_0202b484;
extern Predicate func_0202b49c, func_0202b4b4, func_0202b4d4, Card_HasToonName;
extern Predicate Card_IsArchfiend, Card_IsGravekeeper, func_0202e60c, Card_IsDarkScorpion;
extern Predicate Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero;
extern Predicate Card_IsDestinyHero, func_0202ed04, Card_IsOjama, func_0202ef08;
extern Predicate func_0202ef38, func_0202effc, Card_IsAncientGear, func_0202f164;
extern Predicate func_0202f1d8, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid;
extern Predicate func_0202f430, func_0202f410, func_0202f46c, func_0202f500;
extern Predicate Card_IsElementalOrDestinyHero, func_0202f59c, Card_IsGadget;

static Predicate *const predicates[35] = {
    func_0202b43c, func_0202b454, func_0202b46c, func_0202b484,
    func_0202b49c, func_0202b4b4, func_0202b4d4, Card_HasToonName,
    Card_IsArchfiend, Card_IsGravekeeper, func_0202e60c, Card_IsDarkScorpion,
    Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero,
    Card_IsDestinyHero, func_0202ed04, Card_IsOjama, func_0202ef08,
    func_0202ef38, func_0202effc, Card_IsAncientGear, func_0202f164,
    func_0202f1d8, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid,
    func_0202f430, func_0202f410, func_0202f46c, func_0202f500,
    Card_IsElementalOrDestinyHero, func_0202f59c, Card_IsGadget,
};
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(!arrays());
    DuelCardTables cards={0};
    gSave.language=1;
    pc_bind_card_tables(&cards);
    CardData_Load(1);
    CardStore *s=&gOv006_CardStore;
    CHECK(pc_deck_load_tables());
    Ov006_LoadGenres(s);
    CHECK(Ov006_AllocRelatedCards(s));
    Ov006_SetSortOrder(s,LIST_RELATED,SORT_FRAME);
    ClearFilters(s,LIST_RELATED);
    int baseline=duel_live_bytes(0);
    int *codes=File_Load("bin/CARD_Pass.bin",4,0);
    CHECK(codes);
    int saved[1460];
    memcpy(saved,codes,sizeof saved);
    Task_InvokeLocked(codes);
    CHECK(gCardTableLength==1460);
    for(int i=0;i<1460;i++){
        int id=Card_GetId(i);
        unsigned long long mask=0;
        for(int bit=0;bit<35;bit++) if(predicates[bit](id)) mask|=1ull<<bit;
        printf("%d %d %d %d %llx\n",id,saved[i],Card_FindByPassword(saved[i]),Card_GetPasswordPrice(id),mask);
    }
    CHECK(duel_live_bytes(0)==baseline && Card_FindByPassword(0)==-1 && Card_FindByPassword(-1)==-1);
    for(int mode=0;mode<4;mode++){
        for(int i=1;i<1460;i++)Card_SetMark(Card_GetId(i),0,mode==3 || (mode && (i&1)==mode-1));
        for(int i=1;i<1460;i++){
            int id=Card_GetId(i);
            u16 out[TRUNK_SIZE+1];
            memset(out,0xa5,sizeof out);
            int n=Card_ListLinked(id,out);
            CHECK(n>=0 && n<=TRUNK_SIZE && out[n]==0xa5a5);
            CHECK(Ov006_FindRelatedCards(s,id,1,0) && s->relatedCount==!!n);
            CHECK(Ov006_FindRelatedCards(s,id,0,1));
            CHECK(s->counts[LIST_RELATED]==s->relatedCount && s->relatedCount<=RELATED_SIZE);
            printf("%d %d %d",mode,id,n);
            for(int j=0;j<n;j++)printf(" %d",out[j]);
            printf(" %d",s->relatedCount);
            for(int j=0;j<s->relatedCount;j++){
                CHECK(s->relatedCards[j].id==s->related[j] && s->relatedCards[j].amount==1);
                printf(" %d",s->related[j]);
            }
            puts("");
        }
    }
    CHECK(duel_live_bytes(0)==baseline);
    Ov006_FreeRelatedCards(s);
    Ov006_FreeGenres(s);
    CardData_Free();
    return 0;
}
