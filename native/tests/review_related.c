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
        CHECK(Array_RemoveAdjacentDuplicates(data,n,width,compare)==count);
        CHECK(!memcmp(data,want,width*count) && data[n*width]==0x55);
    }
    return 0;
}
typedef int Predicate(int);
extern Predicate Card_MatchesBlueEyesWhiteDragon, Card_MatchesDarkMagician, Card_MatchesHarpieLady, Card_MatchesUmi;
extern Predicate Card_MatchesPolymerization, Card_IsCyberDragonOrProto, Card_IsBubblemanOrNeoBubbleman, Card_HasToonName;
extern Predicate Card_IsArchfiend, Card_IsGravekeeper, Card_IsGuardian, Card_IsDarkScorpion;
extern Predicate Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero;
extern Predicate Card_IsDestinyHero, Card_IsInNeosGroup, Card_IsOjama, Card_IsBatteryman;
extern Predicate Card_IsInSet1961, Card_IsInSet1837_1913_1962_19BF, Card_IsAncientGear, Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2;
extern Predicate Card_IsThreePartMonsterGroup, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid;
extern Predicate Card_IsNeoSpacian, Card_IsChrysalis, Card_IsInSet1A90, Card_IsPhantomBeast;
extern Predicate Card_IsElementalOrDestinyHero, Card_IsInSet1AD6_1AD7_1AD8, Card_IsGadget;

static Predicate *const predicates[35] = {
    Card_MatchesBlueEyesWhiteDragon, Card_MatchesDarkMagician, Card_MatchesHarpieLady, Card_MatchesUmi,
    Card_MatchesPolymerization, Card_IsCyberDragonOrProto, Card_IsBubblemanOrNeoBubbleman, Card_HasToonName,
    Card_IsArchfiend, Card_IsGravekeeper, Card_IsGuardian, Card_IsDarkScorpion,
    Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero,
    Card_IsDestinyHero, Card_IsInNeosGroup, Card_IsOjama, Card_IsBatteryman,
    Card_IsInSet1961, Card_IsInSet1837_1913_1962_19BF, Card_IsAncientGear, Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2,
    Card_IsThreePartMonsterGroup, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid,
    Card_IsNeoSpacian, Card_IsChrysalis, Card_IsInSet1A90, Card_IsPhantomBeast,
    Card_IsElementalOrDestinyHero, Card_IsInSet1AD6_1AD7_1AD8, Card_IsGadget,
};
_Static_assert(offsetof(Save,pad008)==8 && LISTS==5 && FILTERS==7,"EUR preferences");
_Static_assert(FILTER_MARK==0 && FILTER_FRAME==1 && FILTER_LEVEL==2 &&
               FILTER_ATTRIBUTE==3 && FILTER_TYPE==4 && FILTER_ICON==5 &&
               FILTER_GENRE==6 && sizeof gOv006_Filters[0]==14,"EUR columns");

_Static_assert(offsetof(CardStore,kindCounts)==0x817e && KINDS==9 &&
               offsetof(CardStore,sections)==0xc676 && MAX_SECTIONS==52 &&
               offsetof(CardStore,copySections)==0xc87e,"EUR row bases");

static int sections(CardStore *s,int spell,int trap){
    CardEntry *shown[]={s->trunkShown,s->deckShown,s->sideShown,s->fusionShown,s->relatedShown};
    /* The missing-card menu starts empty. OpenListMenu rejects amount 0
       outside the edit trunk, where SetPopupCard always enables the mark. */
    for(int j=0;j<2;j++){
        PopupMenu *table=j?gOv006_PopupsJapanese:gOv006_Popups;
        for(int i=0;i<MENUS;i++){
            CHECK(table[i].rows && (table[i].columns==0)==(i==MENU_MISSING_CARD));
            if(i==MENU_MISSING_CARD){
                for(int related=0;related<=1;related++){
                    Popup popup={0};
                    Ov006_SetPopupCard(&popup,spell,1,related,0);
                    CHECK(popup.withMark==1 && popup.hasRelated==related);
                }
            }
        }
    }
    for(int l=0;l<5;l++){
        short prior=gOv006_SortOrders[l];
        gOv006_SortOrders[l]=SORT_FRAME;
        memset(s->kindCounts,0x55,sizeof s->kindCounts);
        memset(s->sections,0x55,sizeof s->sections);
        memset(s->copySections,0x55,sizeof s->copySections);
        s->shownCounts[l]=3;
        for(int i=0;i<3;i++){
            shown[l][i].id=i==1?trap:spell;
            shown[l][i].amount=i==0?2:1;
        }
        CHECK(Ov006_IndexSections(s,l)==1 && s->copyCounts[l]==4);
        for(int r=0;r<5;r++){
            for(int i=0;i<9;i++){
                int n=i==KIND_SPELL?3:i==KIND_TRAP?1:0;
                CHECK(s->kindCounts[r][i]==(r==l?n:0x5555));
            }
            for(int i=0;i<52;i++){
                int first=i==7?0:i==8?1:-1;
                CHECK(s->sections[r][i]==(r==l?first:0x5555));
                CHECK(s->copySections[r][i]==(r==l?(i==8?2:first):0x5555));
            }
        }
        gOv006_SortOrders[l]=prior;
    }
    CHECK(!Ov006_IndexSections(s,5));
    fprintf(stderr,"sections: 58 fixed and 2 dynamic grids, 2825 row checks passed\n");
    return 0;
}

static int views(void){
    static Save original,expected;
    static CardStore test;
    const int modes[]={PAGE_DECK_EDIT,PAGE_LIMIT_LIST,PAGE_CARD_LIST,PAGE_DECK_TUNE,
                       PAGE_RECIPE,PAGE_SIDE_EXCHANGE};
    ListPage *page=&gOv006_ListPage;
    memcpy(&original,&gSave,sizeof original);
    for(int m=0;m<6;m++)for(int t=0;t<2;t++)for(int b=0;b<32;b++){
        unsigned char *prefs=(unsigned char*)&expected+8;
        int band=m<3?m:0;
        memcpy(&expected,&original,sizeof expected);
        for(int i=0;i<3;i++)prefs[i]=(b+11*i)&31;
        memcpy(&gSave,&expected,sizeof expected);
        memset(page,0xa5,sizeof *page);
        CHECK(Ov006_InitListPage(page,modes[m],t)==1 && page->cursorOnList==1);
        CHECK(page->timed==(m==5 && t) && page->secondsLeft==(m==5 && t?180:0));
        CHECK(page->list==(band?LIST_TRUNK:LIST_DECK) && page->buttonPlace==(m==3));
        CHECK(!memcmp(&gSave,&expected,sizeof expected));
        for(int i=0;i<5;i++){
            CHECK(page->views[i].pictures==((prefs[band]>>i)&1));
            page->views[i].pictures^=1;
        }
        prefs[band]^=31;
        CHECK(Ov006_FinishListPage(page)==1 && !memcmp(&gSave,&expected,sizeof expected));
    }
    memcpy(&gSave,&original,sizeof original);
    CardEntry *src[]={test.trunk,test.deckCards,test.sideCards,test.fusionCards,test.relatedCards};
    CardEntry *dst[]={test.trunkFiltered,test.deckFiltered,test.sideFiltered,
                      test.fusionFiltered,test.relatedFiltered};
    int spell=0,trap=0;
    for(int id=4007;id<7000 && (!spell||!trap);id++){
        if(Card_GetFrame(id)==FRAME_SPELL)spell=id;
        if(Card_GetFrame(id)==FRAME_TRAP)trap=id;
    }
    CHECK(spell && trap);
    CHECK(!sections(&test,spell,trap));
    memset(gOv006_Filters,0xff,sizeof gOv006_Filters);
    for(int l=0;l<5;l++){
        int found[4]={0};
        test.counts[l]=3;
        for(int i=0;i<3;i++){
            src[l][i].id=i==1?trap:spell;
            src[l][i].amount=i?2:1;
        }
        CHECK(Ov006_CountSameCards(&test,l,spell,found)==3 && !found[3]);
        for(int j=0;j<3;j++)CHECK(found[j]==spell);
        CHECK(Ov006_CountSameCards(&test,l,trap,NULL)==2);
        for(short frame=7;frame<=8;frame++){
            memcpy((unsigned char*)&gOv006_Filters+l*14+2,&frame,2);
            CHECK(Ov006_FilterList(&test,l)==1 && gOv006_Order.filterMask==2);
            CHECK(test.filteredCounts[l]==(frame==7?2:1));
            CHECK(dst[l][0].id==(frame==7?spell:trap) && dst[l][0].amount==(frame==7?1:2));
            if(frame==7)CHECK(dst[l][1].id==spell && dst[l][1].amount==2);
        }
    }
    CHECK(!Ov006_FilterList(&test,5) && !Ov006_CountSameCards(&test,-1,spell,NULL));
    memset(gOv006_Filters,0xff,sizeof gOv006_Filters);
    fprintf(stderr,"views: 384 preferences, 5 list pairs, 10 frame filters passed\n");
    return 0;
}

int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(!arrays());
    DuelCardTables cards={0};
    gSave.language=1;
    pc_bind_card_tables(&cards);
    CardData_Load(1);
    CardStore *s=&gOv006_CardStore;
    CHECK(pc_deck_load_tables());
    CHECK(!views());
    Ov006_LoadGenres(s);
    CHECK(Ov006_AllocRelatedCards(s));
    Ov006_SetSortOrder(s,LIST_RELATED,SORT_FRAME);
    ClearFilters(s,LIST_RELATED);
    int baseline=duel_live_bytes(0);
    int *codes=File_Load("bin/CARD_Pass.bin",4,0);
    CHECK(codes);
    int saved[1460];
    memcpy(saved,codes,sizeof saved);
    Memory_FreeBlock(codes);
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
